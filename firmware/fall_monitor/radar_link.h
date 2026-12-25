// Speaks with Seeed's MR60FDA2 radar module: reads its messages one byte at a time, and builds ours.
//
// A message is: 01, number (2 bytes), length of the data (2), type (2), check of these 7, data, check of the data.
// Numbers in the head have their high byte first. Numbers in the data have their low byte first.
// A message without data ends after the first check.
// Format: Seeed's "TinyFrame Interface, Fall detection" and its library (MIT license):
// https://github.com/Love4yzp/Seeed-mmWave-library
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace radar {

enum Type : uint16_t {
  kFall = 0x0E02,         // 1 or 0
  kSetHeight = 0x0E04,    // float, m. The radar answers each "set" with 1 or 0
  kParameters = 0x0E06,   // asked for without data. The answer is seven numbers, see Settings
  kSetFallBelow = 0x0E08, // float, m
  kSetFrames = 0x0E0A,    // whole number
  kSetArea = 0x0E0C,      // four floats, m
  kSomebody = 0x0F09,     // 1 or 0
};

// What the radar has to know about its place, in the order in which it tells it.
struct Settings {
  float height, fallBelow;
  uint32_t frames;
  float left, right, front, back;
};
static_assert(sizeof(Settings) == 28, "The radar sends 28 bytes");

constexpr size_t kLongestCommand = 9 + 16;

// Builds a message for the radar and returns its size.
inline size_t command(uint16_t type, const void* data, size_t size, uint8_t* out) {
  const uint8_t head[7] = {0x01, 0, 0, 0, static_cast<uint8_t>(size), static_cast<uint8_t>(type >> 8), static_cast<uint8_t>(type)};
  uint8_t check = 0xFF;
  for (const uint8_t b : head) check ^= b;
  memcpy(out, head, 7);
  out[7] = check;
  if (size == 0) return 8;
  memcpy(out + 8, data, size);  // both chips keep the low byte first
  check = 0xFF;
  for (size_t i = 0; i < size; i++) check ^= out[8 + i];
  out[8 + size] = check;
  return size + 9;
}

class Reader {
 public:
  // Takes the next byte. True when it completes a message whose checks are right.
  bool take(uint8_t b) {
    if (count_ < kHead) {
      head_[count_++] = b;
      while (count_ > 0 && !couldBeHead()) dropFirst();
      if (count_ == kHead) left_ = head_[3] << 8 | head_[4], kept_ = 0, check_ = 0xFF;
      return false;
    }
    if (left_ > 0) {
      left_--;
      check_ ^= b;
      if (kept_ < sizeof(data_)) data_[kept_++] = b;
      return false;
    }
    count_ = 0;
    return b == check_;
  }

  // These are about the last complete message, until the next byte is taken.
  uint16_t type() const { return head_[5] << 8 | head_[6]; }
  bool has(size_t bytes) const { return kept_ >= bytes; }
  uint8_t byteAt(size_t at) const { return data_[at]; }
  Settings settings() const {
    Settings s;
    memcpy(&s, data_, sizeof(s));
    return s;
  }

 private:
  static constexpr size_t kHead = 8;
  static constexpr uint16_t kLongest = 2048;  // the lists of moving points are long, and nothing else is

  bool couldBeHead() const {
    if (head_[0] != 0x01) return false;
    if (count_ >= 5 && (head_[3] << 8 | head_[4]) > kLongest) return false;
    if (count_ < kHead) return true;
    uint8_t check = 0xFF;
    for (size_t i = 0; i < kHead - 1; i++) check ^= head_[i];
    return check == head_[kHead - 1];
  }
  void dropFirst() { memmove(head_, head_ + 1, --count_); }

  uint8_t head_[kHead] = {}, data_[32] = {};  // longer data is checked but not kept
  size_t count_ = 0, kept_ = 0;
  uint16_t left_ = 0;
  uint8_t check_ = 0;
};

}  // namespace radar
