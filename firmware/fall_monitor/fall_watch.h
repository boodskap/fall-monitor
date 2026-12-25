// Makes "somebody may have fallen" and "somebody is there" out of the radar's messages, and sees to it
// that the radar works with the right height.
//
// UNCERTIFIED PROOF OF CONCEPT. The radar can miss a fall, and it can take somebody who sits or lies on
// the floor for one. This never says that somebody is fine: "no fall" only means that none was noticed.
#pragma once
#include <math.h>
#include <stdint.h>

#include "radar_link.h"

namespace fall_watch {

struct Times {
  uint32_t holdMs, keepMs, silentMs, testMs;
};

class Watch {
 public:
  void begin(uint32_t now, const radar::Settings& wanted) {
    wanted_ = wanted;
    heardAt_ = wrongSince_ = now;
    askAt_ = now + kStartMs;
  }

  // Takes a message that the radar has sent.
  void take(const radar::Reader& r, uint32_t now) {
    heardAt_ = now;
    silent_ = false;
    switch (r.type()) {
      case radar::kFall:
        if (!r.has(1)) break;
        fallSeen_ = r.byteAt(0) != 0;
        if (!fallSeen_) break;
        // A new alarm, or another fall after a minute without one
        if (!fallen_ || now - lastFallAt_ >= kAnotherMs) fallenAt_ = now;
        fallen_ = true;
        lastFallAt_ = now;
        break;
      case radar::kSomebody:
        if (!r.has(1)) break;
        somebodySeen_ = r.byteAt(0) != 0;
        if (somebodySeen_) somebody_ = true, seenAt_ = now;
        break;
      case radar::kParameters:
        if (!r.has(sizeof(radar::Settings))) break;
        rightSettings_ = same(r.settings(), wanted_);
        step_ = rightSettings_ ? kAsk : kHeight;  // wrong: set all of them, then ask again
        askAt_ = now + (rightSettings_ ? kAskAgainMs : 0);
        break;
      default: break;
    }
  }

  // Once a second.
  void look(uint32_t now, const Times& t) {
    if (now - heardAt_ >= t.silentMs) {
      silent_ = true;
      // It may come back with its settings lost
      rightSettings_ = false;
      somebody_ = somebodySeen_ = fallSeen_ = false;
      lastFallAt_ = now;  // a silent radar can't take an alarm back
    }
    if (rightSettings_) wrongSince_ = now;
    wrong_ = now - wrongSince_ >= kWrongMs;

    if (fallSeen_) lastFallAt_ = now;
    if (fallen_ && now - lastFallAt_ >= t.keepMs) fallen_ = false;
    if (testing_ && now - testAt_ >= t.testMs) testing_ = false;

    if (somebodySeen_) seenAt_ = now;
    if (somebody_ && now - seenAt_ >= t.holdMs) somebody_ = false;
  }

  // The next message for the radar, if one is due. Returns its size, or 0. Call it once a second.
  size_t nextCommand(uint32_t now, uint8_t* out) {
    // Nothing heard for a while: ask, so that a radar that is only quiet does not count as broken
    if (step_ == kAsk && now - heardAt_ >= kQuietMs && static_cast<int32_t>(askAt_ - now) > static_cast<int32_t>(kRetryMs)) askAt_ = now;
    if (static_cast<int32_t>(now - askAt_) < 0) return 0;
    const float area[4] = {wanted_.left, wanted_.right, wanted_.front, wanted_.back};
    askAt_ = now + 1000;
    switch (step_) {
      case kHeight: step_ = kFallBelow; return radar::command(radar::kSetHeight, &wanted_.height, 4, out);
      case kFallBelow: step_ = kFrames; return radar::command(radar::kSetFallBelow, &wanted_.fallBelow, 4, out);
      case kFrames: step_ = kArea; return radar::command(radar::kSetFrames, &wanted_.frames, 4, out);
      case kArea: step_ = kAsk; return radar::command(radar::kSetArea, area, 16, out);
      default: break;
    }
    askAt_ = now + kRetryMs;
    return radar::command(radar::kParameters, nullptr, 0, out);
  }

  void startTest(uint32_t now) {
    testing_ = true;
    testAt_ = now;
  }

  bool fallen() const { return fallen_ || testing_; }
  // How long the alarm has been on. Only means something while fallen()
  uint32_t fallenFor(uint32_t now) const { return now - (fallen_ ? fallenAt_ : testAt_); }
  bool somebody() const { return somebody_; }
  bool silent() const { return silent_; }
  bool needsChecking() const { return silent_ || wrong_; }  // silent, or it does not take our settings

 private:
  static constexpr uint32_t kStartMs = 5000;       // give the radar time to start
  static constexpr uint32_t kRetryMs = 10000;      // no answer: ask again
  static constexpr uint32_t kAskAgainMs = 300000;  // look every 5 minutes whether it still has the right settings
  static constexpr uint32_t kQuietMs = 20000;
  static constexpr uint32_t kWrongMs = 60000;
  static constexpr uint32_t kAnotherMs = 60000;
  enum Step : uint8_t { kAsk, kHeight, kFallBelow, kFrames, kArea };

  static bool near(float a, float b) { return fabsf(a - b) < 0.011f; }  // false for what is not a number
  static bool same(const radar::Settings& a, const radar::Settings& b) {
    return near(a.height, b.height) && near(a.fallBelow, b.fallBelow) && a.frames == b.frames && near(a.left, b.left) &&
           near(a.right, b.right) && near(a.front, b.front) && near(a.back, b.back);
  }

  radar::Settings wanted_ = {};
  uint32_t heardAt_ = 0, askAt_ = 0, wrongSince_ = 0, fallenAt_ = 0, lastFallAt_ = 0, testAt_ = 0, seenAt_ = 0;
  Step step_ = kAsk;
  bool fallSeen_ = false, somebodySeen_ = false, fallen_ = false, somebody_ = false, testing_ = false;
  bool silent_ = false, rightSettings_ = false, wrong_ = false;
};

}  // namespace fall_watch
