// Fall monitor: Seeed XIAO nRF52840 + Wio-SX1262, with a Seeed MR60FDA2 radar kit on the ceiling.
//
// UNCERTIFIED PROOF OF CONCEPT. It can miss falls and must not be anybody's only way to get help.
//
// The radar and the beeper have a task of their own, so that they go on while the radio is busy.
// Radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
#include "radar_link.h"
#include "fall_watch.h"
#include "sensor_node.h"

constexpr uint8_t PIN_TO_RADAR = D6, PIN_FROM_RADAR = D7;  // Serial1
constexpr uint8_t PIN_BEEPER = D0;                         // a "low level trigger" board: LOW sounds it. 10 k to 3V3 keeps it quiet at start

radar::Reader reader;
fall_watch::Watch watch;
volatile bool chargerOn = false;

// What was last seen. It stands above the first function, because the Arduino IDE declares them all there.
struct News {
  bool fallen, somebody, silent, fault, mainsOn;
};

bool chargerGives5V() { return NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk; }

// ---------- The task for the radar and the beeper ----------

uint32_t holdMs() {
  int32_t holdMin = setting(sensorlink::kHoldMin);
  if (!sensorlink::settingInRange(sensorlink::kHoldMin, holdMin)) holdMin = 5;
  return holdMin * 60000UL;
}

// Three short beeps every half minute, for the first minutes of an alarm.
bool shouldBeep(uint32_t alarmMs) {
  const uint32_t part = alarmMs % BEEP_EVERY_MS;
  return alarmMs < BEEP_FOR_MS && part < 1500 && part % 500 < 250;
}

void listenTick() {
  static uint32_t lookedAt = 0, chargerAt = 0;
  static bool beeperWasOn = true;
  const uint32_t now = millis();
  while (Serial1.available()) {
    if (!reader.take(Serial1.read())) continue;
    taskENTER_CRITICAL();
    watch.take(reader, now);
    taskEXIT_CRITICAL();
  }
  const bool beeperOn = setting(sensorlink::kBuzzer) != 0;
  digitalWrite(PIN_BEEPER, beeperOn && watch.fallen() && shouldBeep(watch.fallenFor(now)) ? LOW : HIGH);
  if (now - lookedAt < 1000) return;
  lookedAt = now;

  uint8_t out[radar::kLongestCommand];
  taskENTER_CRITICAL();
  // Switching the beeper on starts a test alarm, so that nobody has to climb a ladder or lie down for it
  if (beeperOn && !beeperWasOn) watch.startTest(now);
  watch.look(now, {holdMs(), FALL_KEEP_MS, RADAR_SILENT_MS, TEST_MS});
  const size_t size = watch.nextCommand(now, out);
  taskEXIT_CRITICAL();
  beeperWasOn = beeperOn;
  if (size) Serial1.write(out, size);
  // A power cut counts when it lasts for three seconds
  if (chargerGives5V()) chargerAt = now, chargerOn = true;
  else if (now - chargerAt >= 3000) chargerOn = false;
}

// If this task ever stops, the chip starts again after two minutes. Uploading a new program has to
// fit into that time too, because the watchdog goes on through a restart by software.
void startWatchdog() {
  NRF_WDT->CONFIG = WDT_CONFIG_SLEEP_Run << WDT_CONFIG_SLEEP_Pos;
  NRF_WDT->CRV = 120 * 32768 - 1;
  NRF_WDT->RREN = WDT_RREN_RR0_Msk;
  NRF_WDT->TASKS_START = 1;
}

// The serial port keeps only 64 bytes, which fill up in 5.5 ms.
void listenTask() {
  listenTick();
  NRF_WDT->RR[0] = WDT_RR_RR_Reload;
  delay(2);
}

// ---------- What sensor_node.h asks for ----------

News told = {}, measured = {};
uint32_t toldAt = 0;
bool everTold = false;

News latest() {
  taskENTER_CRITICAL();
  const News now = {watch.fallen(), watch.somebody(), watch.silent(), watch.needsChecking(), chargerOn};
  taskEXIT_CRITICAL();
  return now;
}

void prepareSensor() {
  digitalWrite(PIN_BEEPER, HIGH);
  pinMode(PIN_BEEPER, OUTPUT);
  digitalWrite(PIN_CHARGING_CURRENT, LOW);  // charge with 100 mA and not 50
  pinMode(PIN_CHARGING_CURRENT, OUTPUT);
  Serial1.begin(RADAR_BAUD);
  pinMode(PIN_FROM_RADAR, INPUT_PULLUP);  // quiet if the wire is off
  digitalWrite(PIN_BEEPER, LOW);          // one short beep: it has started
  delay(100);
  digitalWrite(PIN_BEEPER, HIGH);
}

// Asked every second while the radio sleeps.
bool reportNow() {
  const News now = latest();
  if (now.fallen && !(everTold && told.fallen)) return true;
  if (!everTold) return false;
  if (now.fault != told.fault) return true;
  // LoRaWAN allows only a few early reports. They are kept for falls and faults.
  if (settings.link == kLorawan) return false;
  if (now.fallen && millis() - toldAt >= FALL_REPEAT_MS) return true;
  return now.fallen != told.fallen || now.somebody != told.somebody || now.mainsOn != told.mainsOn;
}

void measure(sensorlink::Report& report, float) {
  measured = latest();
  report.values.add(sensorlink::kFallen, measured.fallen);
  report.values.add(sensorlink::kSensorFault, measured.fault);
  // Left out rather than guessed: with a silent radar nobody knows whether somebody is there.
  if (!measured.silent) report.values.add(sensorlink::kPresence, measured.somebody);
  report.values.add(sensorlink::kMainsOn, measured.mainsOn);
}

void reported(bool delivered) {
  if (!delivered) return;
  told = measured;
  toldAt = millis();
  everTold = true;
}

void setup() {
  chargerOn = chargerGives5V();
  beginNode();
  watch.begin(millis(), {MOUNT_HEIGHT_M, FALL_BELOW_M, FALL_FRAMES, WATCH_LEFT_M, WATCH_RIGHT_M, WATCH_FRONT_M, WATCH_BACK_M});
  startWatchdog();
  Scheduler.startLoop(listenTask, 1024, TASK_PRIO_NORMAL, "listen");
}

void loop() { runNode(); }
