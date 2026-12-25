// Runs the sketch itself against a pretend radar, charger and radio link: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "fall_monitor.ino"

uint32_t fakeMs = 0;
int fakePins[32] = {};
FakePower fakePower = {1};
FakeWatchdog fakeWatchdog = {};
FakeScheduler Scheduler;
FakeSerial Serial1;
Settings settings = {kHomeReceiver};
int32_t fakeHold = 5, fakeBuzzer = 1;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

typedef std::vector<uint8_t> Bytes;

// ---------- The pretend radar. It keeps its settings, and answers ----------

static const radar::Settings kFromFactory = {2.2f, 0.5f, 3, 0.5f, 0.5f, 0.5f, 0.5f};
static radar::Settings inRadar = kFromFactory;
static bool radarOn = true, noisy = false, someone = false, fall = false, stubborn = false, onlyChanges = false;
static int commands = 0, sets = 0;

static Bytes message(uint16_t type, const Bytes& data) {
  static uint16_t number = 0;
  number++;
  Bytes m = {0x01, uint8_t(number >> 8), uint8_t(number), uint8_t(data.size() >> 8), uint8_t(data.size()), uint8_t(type >> 8), uint8_t(type)};
  uint8_t check = 0;
  for (uint8_t b : m) check ^= b;
  m.push_back(~check);
  check = 0;
  for (uint8_t b : data) check ^= b;
  m.insert(m.end(), data.begin(), data.end());
  m.push_back(~check);
  return m;
}
static void send(const Bytes& m) { Serial1.bytes.insert(Serial1.bytes.end(), m.begin(), m.end()); }

// Reads what the sketch has written, as the radar would: heads and checks must be right.
static void radarObeys() {
  Bytes in(Serial1.sent.begin(), Serial1.sent.end());
  Serial1.sent.clear();
  if (!radarOn) return;
  size_t at = 0;
  while (at < in.size()) {
    CHECK(in.size() - at >= 8 && in[at] == 0x01);
    if (in.size() - at < 8) return;
    uint8_t check = 0xFF;
    for (int i = 0; i < 7; i++) check ^= in[at + i];
    CHECK(check == in[at + 7]);
    const size_t size = in[at + 3] << 8 | in[at + 4];
    const uint16_t type = in[at + 5] << 8 | in[at + 6];
    const uint8_t* data = &in[at] + 8;
    if (size) {
      CHECK(in.size() - at >= 9 + size);
      check = 0xFF;
      for (size_t i = 0; i < size; i++) check ^= data[i];
      CHECK(check == data[size]);
    }
    commands++;
    if (type == radar::kParameters) {
      CHECK(size == 0);
      const uint8_t* p = reinterpret_cast<const uint8_t*>(&inRadar);
      send(message(type, Bytes(p, p + sizeof(inRadar))));
    } else {
      sets++;
      if (!stubborn) {
        if (type == radar::kSetHeight) { CHECK(size == 4); memcpy(&inRadar.height, data, 4); }
        else if (type == radar::kSetFallBelow) { CHECK(size == 4); memcpy(&inRadar.fallBelow, data, 4); }
        else if (type == radar::kSetFrames) { CHECK(size == 4); memcpy(&inRadar.frames, data, 4); }
        else if (type == radar::kSetArea) { CHECK(size == 16); memcpy(&inRadar.left, data, 16); }
        else CHECK(false);
      }
      send(message(type, {uint8_t(!stubborn)}));
    }
    at += size ? size + 9 : 8;
  }
}

static void radarSecond() {
  static bool saidFall = false, saidSomeone = false;
  if (!radarOn) return;
  if (noisy) for (int i = rand() % 40; i > 0; i--) Serial1.bytes.push_back(rand() % 3 ? rand() : 0x01);
  if (!onlyChanges || fall != saidFall) send(message(radar::kFall, {uint8_t(fall)}));
  if (!onlyChanges || someone != saidSomeone) send(message(radar::kSomebody, {uint8_t(someone)}));
  saidFall = fall, saidSomeone = someone;
  if (!onlyChanges) send(message(0x0A04, Bytes(4 + 16 * 3, 0x01)));  // a long list that is full of 01, the first byte of a message
}

// ---------- The pretend radio link ----------

struct Told { int fallen, presence, fault, mains; uint32_t at; };
static std::vector<Told> heard;
static bool listening = true;
static uint32_t roundAt = 0;
static int beepTicks = 0;  // tenths of a second with the beeper on

static void round() {
  sensorlink::Report r;
  measure(r, 25);
  using namespace sensorlink;
  CHECK(r.values.list[0].code == kFallen);
  if (listening) heard.push_back({r.values.get(kFallen, -1), r.values.get(kPresence, -1), r.values.get(kSensorFault, -1), r.values.get(kMainsOn, -1), millis()});
  reported(listening);
  roundAt = millis();
}
static void run(uint32_t seconds) {
  for (uint32_t s = 0; s < seconds; s++) {
    radarObeys();
    radarSecond();
    for (int i = 0; i < 10; i++) {
      listenTick();
      if (fakePins[PIN_BEEPER] == LOW) beepTicks++;
      delay(100);
    }
    // As sensor_node.h does: asks every second, waits 5 s between reports, and reports every five minutes
    if ((reportNow() && millis() - roundAt >= 5000) || millis() - roundAt >= 300000) round();
  }
}
static void untilJustReported() { run(300 - (millis() - roundAt) / 1000 + 1); heard.clear(); beepTicks = 0; }

int main() {
  constexpr uint32_t kMin = 60;

  // The examples in the maker's protocol sheet
  uint8_t out[radar::kLongestCommand];
  const float h = 2.5f, below = 0.6f;
  const uint8_t height[] = {0x01, 0, 0, 0, 0x04, 0x0E, 0x04, 0xF0, 0, 0, 0x20, 0x40, 0x9F};
  const uint8_t belowExample[] = {0x01, 0, 0, 0, 0x04, 0x0E, 0x08, 0xFC, 0x9A, 0x99, 0x19, 0x3F, 0xDA};
  const uint8_t ask[] = {0x01, 0, 0, 0, 0, 0x0E, 0x06, 0xF6};
  CHECK(radar::command(radar::kSetHeight, &h, 4, out) == 13 && !memcmp(out, height, 13));
  CHECK(radar::command(radar::kSetFallBelow, &below, 4, out) == 13 && !memcmp(out, belowExample, 13));
  CHECK(radar::command(radar::kParameters, nullptr, 0, out) == 8 && !memcmp(out, ask, 8));
  radar::Reader r;
  const uint8_t fallExample[] = {0x01, 0, 0, 0, 0x01, 0x0E, 0x02, 0xF3, 0x01, 0xFE};
  int complete = 0;
  for (uint8_t b : fallExample) complete += r.take(b);
  CHECK(complete == 1 && r.type() == radar::kFall && r.has(1) && r.byteAt(0) == 1);

  // Start: one beep's worth of sound is over, and the radar learns its height within half a minute
  setup();
  CHECK(fakePins[PIN_BEEPER] == HIGH && fakeWatchdog.TASKS_START == 1);
  round();
  CHECK(heard.size() == 1 && heard[0].fallen == 0 && heard[0].presence == 0 && heard[0].fault == 0 && heard[0].mains == 1);
  run(30);
  CHECK(inRadar.height == MOUNT_HEIGHT_M && inRadar.fallBelow == FALL_BELOW_M && inRadar.frames == FALL_FRAMES);
  CHECK(inRadar.left == WATCH_LEFT_M && inRadar.right == WATCH_RIGHT_M && inRadar.front == WATCH_FRONT_M && inRadar.back == WATCH_BACK_M);
  CHECK(sets == 4 && !watch.needsChecking());

  // An empty room: only the regular report. The settings are not written again
  untilJustReported();
  run(20 * kMin);
  CHECK(heard.size() == 4 && sets == 4 && beepTicks == 0);
  for (const Told& t : heard) CHECK(t.fallen == 0 && t.presence == 0 && t.fault == 0);

  // Somebody comes in, and leaves: told at once, and five minutes after
  untilJustReported();
  run(10);
  someone = true; run(3);
  CHECK(heard.size() == 1 && heard[0].presence == 1 && heard[0].fallen == 0);
  run(10 * kMin); someone = false; run(4 * kMin);
  CHECK(watch.somebody());
  run(70);
  CHECK(!watch.somebody() && heard.back().presence == 0);

  // A fall: told within two seconds, and again every two minutes. It beeps for five minutes
  someone = true; run(10); untilJustReported();
  run(10);
  fall = true;
  const uint32_t fellAt = millis();
  run(2);
  CHECK(heard.size() == 1 && heard[0].fallen == 1 && heard[0].at - fellAt <= 2000);
  run(10 * kMin);
  CHECK(heard.size() >= 5 && heard.size() <= 7);
  for (const Told& t : heard) CHECK(t.fallen == 1);
  CHECK(beepTicks >= 80 && beepTicks <= 100);  // ten times three beeps of a quarter second
  // Helped up: it ends ten minutes later, and only then
  fall = false; run(9 * kMin);
  CHECK(watch.fallen());
  run(70);
  CHECK(!watch.fallen() && heard.back().fallen == 0);

  // The radar sees a fall for a second only: it still counts
  untilJustReported(); run(10);
  fall = true; run(1); fall = false; run(5);
  CHECK(heard.size() == 1 && heard[0].fallen == 1);
  // Another one some minutes later beeps again
  run(6 * kMin); beepTicks = 0; run(kMin); CHECK(beepTicks == 0);
  fall = true; run(1); fall = false; run(kMin);
  CHECK(beepTicks > 0);
  run(11 * kMin);
  CHECK(!watch.fallen());

  // The beeper is off: the fall is told, without a sound. Switching it on gives a test
  fakeBuzzer = 0; untilJustReported(); run(10);
  fall = true; run(10); fall = false; run(11 * kMin);
  CHECK(beepTicks == 0 && heard[0].fallen == 1 && heard.back().fallen == 0);
  untilJustReported(); run(10);
  fakeBuzzer = 1; run(3);
  CHECK(heard.size() == 1 && heard[0].fallen == 1 && beepTicks > 0);
  run(70);
  CHECK(!watch.fallen() && heard.back().fallen == 0);

  // The radar goes silent while somebody lies there: a fault, and the alarm stays
  untilJustReported(); run(10);
  fall = true; run(10);
  radarOn = false; run(75);
  CHECK(watch.silent() && heard.back().fault == 1 && heard.back().fallen == 1 && heard.back().presence == -1);
  run(30 * kMin);
  CHECK(heard.back().fallen == 1);
  // It comes back with its factory settings: it is taught again, and the alarm ends ten minutes later
  inRadar = kFromFactory; fall = false; radarOn = true; run(30);
  CHECK(inRadar.height == MOUNT_HEIGHT_M && heard.back().fault == 0 && heard.back().fallen == 1);
  run(10 * kMin);
  CHECK(heard.back().fallen == 0);

  // It loses its settings without going silent: noticed within five minutes or so
  inRadar = kFromFactory; run(6 * kMin);
  CHECK(inRadar.height == MOUNT_HEIGHT_M && inRadar.left == WATCH_LEFT_M);
  // It does not take our settings: a fault, but falls are still told
  inRadar = kFromFactory; stubborn = true; run(8 * kMin);
  CHECK(watch.needsChecking() && !watch.silent() && heard.back().fault == 1 && heard.back().presence == 1);
  heard.clear(); fall = true; run(10); fall = false;
  CHECK(heard.back().fallen == 1);
  stubborn = false; run(12 * kMin);
  CHECK(!watch.needsChecking() && heard.back().fault == 0 && heard.back().fallen == 0);

  // A radar that speaks only when something changes does not count as broken
  onlyChanges = true; someone = false; run(20 * kMin);
  CHECK(!watch.needsChecking() && !watch.somebody());
  someone = true; run(20 * kMin);
  CHECK(watch.somebody());
  heard.clear(); fall = true; run(20 * kMin);
  CHECK(watch.fallen() && heard[0].fallen == 1);
  fall = false; run(11 * kMin);
  CHECK(!watch.fallen());
  onlyChanges = false;

  // Noise on the wire: no false falls, and real ones get through
  noisy = true; untilJustReported(); run(60 * kMin);
  for (const Told& t : heard) CHECK(t.fallen == 0 && t.fault == 0);
  fall = true; run(10); fall = false;
  CHECK(heard.back().fallen == 1);
  run(12 * kMin); noisy = false;

  // Power cut: a blink is no news, a real one is
  untilJustReported(); run(10);
  fakePower.USBREGSTATUS = 0; run(2); fakePower.USBREGSTATUS = 1; run(5);
  CHECK(heard.empty());
  fakePower.USBREGSTATUS = 0; run(12);
  CHECK(heard.size() == 1 && heard[0].mains == 0 && heard[0].fallen == 0);
  fakePower.USBREGSTATUS = 1; run(12);
  CHECK(heard.back().mains == 1);

  // Nobody listens: told as soon as somebody does
  listening = false; heard.clear();
  fall = true; run(20); fall = false; run(5 * kMin);
  CHECK(heard.empty());
  listening = true; run(2);
  CHECK(!heard.empty() && heard[0].fallen == 1);
  run(12 * kMin);

  // Over LoRaWAN only falls and faults are early
  settings.link = kLorawan; someone = false; run(10 * kMin); untilJustReported(); run(10);
  someone = true; fakePower.USBREGSTATUS = 0; run(kMin);
  CHECK(heard.empty());
  fall = true; run(3);
  CHECK(heard.size() == 1 && heard[0].fallen == 1 && heard[0].presence == 1);
  run(3 * kMin);
  CHECK(heard.size() == 1);
  fall = false; fakePower.USBREGSTATUS = 1; settings.link = kHomeReceiver; run(15 * kMin);

  // A nonsense setting falls back to 5 minutes
  fakeHold = 0; someone = false; run(4 * kMin);
  CHECK(watch.somebody());
  run(2 * kMin);
  CHECK(!watch.somebody());
  fakeHold = 5; someone = true;

  // The chip's clock starts again at 0 after 49.7 days
  untilJustReported();
  const uint32_t jump = 0xFFFFFFFFu - 200000 - fakeMs;
  fakeMs += jump; roundAt += jump; toldAt += jump;
  heard.clear(); run(10 * kMin);
  CHECK(millis() < 0x7FFFFFFFu && watch.somebody() && !watch.needsChecking() && !watch.fallen() && heard.back().fallen == 0);
  fall = true; run(5);
  CHECK(heard.back().fallen == 1);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
