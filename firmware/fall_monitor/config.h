// Settings built into the fall monitor. The parts marked SAME must match the receiver's config.h.
// The same program goes on every sensor: what differs from unit to unit (the link, the LoRaWAN
// keys and so on) is set over USB or by radio, and kept on the sensor.
#pragma once
#include <Arduino.h>
#include <stdint.h>

#include "sensor_link.h"

// SAME: the key that every sensor starts with. It is public, so anybody could pose as your sensor with it.
// You need not change it here: give each sensor the key of your home over USB, which the receiver shows
// under "Add a sensor" on its page. For many units it can be quicker to put your own 16 numbers here.
constexpr uint8_t LINK_KEY[16] = {0x31, 0x9C, 0x47, 0xE0, 0x5B, 0x12, 0xAA, 0x6D,
                                  0x84, 0x3F, 0xC1, 0x70, 0x2E, 0xD9, 0x56, 0x0B};
// SAME: radio settings for the home receiver, inside India's licence-exempt 865-868 MHz band.
constexpr uint32_t LORA_HZ = 865402500;
constexpr uint32_t LORA_BANDWIDTH_HZ = 125000;
constexpr uint8_t LORA_SPREADING = 9;
constexpr uint8_t LORA_CODING = 7;
constexpr uint8_t LORA_SYNC = 0x12;
constexpr uint16_t LORA_PREAMBLE = 12;

constexpr uint32_t ANSWER_WAIT_MS = 1200;  // how long to listen for the receiver's answer

constexpr int8_t POWER_START_DBM = 14;
constexpr int8_t POWER_MIN_DBM = 2;
constexpr int8_t POWER_MAX_DBM = 20;

// LoRaWAN region: IN865, EU868, US915, AU915, AS923, AS923_2, AS923_3, AS923_4, KR920 or CN470.
// US915 and AU915 usually need sub-band 2, CN470 sub-band 1, the others 0.
#define LORAWAN_REGION IN865
constexpr uint8_t LORAWAN_SUB_BAND = 0;
constexpr uint8_t LORAWAN_PORT = 1;
// The Things Network allows 30 s of sending a day, which is 1250 ms an hour.
constexpr uint32_t LORAWAN_AIRTIME_MS_PER_HOUR = 1250;

// What this product is, and its settings with their first values. They can be changed on the
// receiver's web page, from the LoRaWAN gateway and over USB. Codes are in sensor_link.h.
constexpr sensorlink::ProductCode PRODUCT = sensorlink::kFallProduct;
constexpr const char* PRODUCT_NAME = "Fall";
static const sensorlink::Item PRODUCT_SETTINGS[] = {
    {sensorlink::kPeriodS, 300},  // a report every 5 minutes, and at once when something happens
    {sensorlink::kHoldMin, 5},    // "presence" ends when the radar has seen nobody for this long
    {sensorlink::kBuzzer, 1},     // beep when somebody may have fallen. Changing it from 0 to 1 starts a test
};
#define SLEEP_STEP_MS 1000  // look for news to report every second

// ---------- Change these to fit your room ----------

// From the floor to the radar's front, in metres. MEASURE IT. A wrong height makes it miss falls.
constexpr float MOUNT_HEIGHT_M = 2.7f;
// Somebody whose body stays below this height, in metres, counts as fallen. 0.6 is the radar's usual value.
constexpr float FALL_BELOW_M = 0.6f;
// How far it looks for falls, in metres from the point below the radar: left, right, front, back.
constexpr float WATCH_LEFT_M = 1.5f, WATCH_RIGHT_M = 1.5f, WATCH_FRONT_M = 1.5f, WATCH_BACK_M = 1.5f;
// The radar averages this many of its frames. 3 is its usual value. More is slower.
constexpr uint32_t FALL_FRAMES = 3;

// The limits that the radar's maker gives
static_assert(MOUNT_HEIGHT_M >= 2.2f && MOUNT_HEIGHT_M <= 3.0f, "The radar has to hang 2.2 to 3.0 m above the floor");
static_assert(FALL_BELOW_M >= 0.3f && FALL_BELOW_M <= 1.0f, "Choose 0.3 to 1.0 m");
static_assert(WATCH_LEFT_M >= 0.3f && WATCH_LEFT_M <= 1.5f && WATCH_RIGHT_M >= 0.3f && WATCH_RIGHT_M <= 1.5f, "The radar takes 0.3 to 1.5 m");
static_assert(WATCH_FRONT_M >= 0.3f && WATCH_FRONT_M <= 1.5f && WATCH_BACK_M >= 0.3f && WATCH_BACK_M <= 1.5f, "The radar takes 0.3 to 1.5 m");
static_assert(FALL_FRAMES >= 3 && FALL_FRAMES <= 30, "The radar takes 3 to 30");

// ---------- Rarely changed ----------

constexpr uint32_t RADAR_BAUD = 115200;
constexpr uint32_t RADAR_SILENT_MS = 60000;    // no good message for this long: the radar needs checking
constexpr uint32_t FALL_KEEP_MS = 600000;      // "fallen" ends when the radar has said "no fall" for this long
constexpr uint32_t FALL_REPEAT_MS = 120000;    // tell the receiver again this often while somebody may be lying there
constexpr uint32_t TEST_MS = 60000;            // how long a test alarm lasts
constexpr uint32_t BEEP_FOR_MS = 300000;       // beep for the first 5 minutes
constexpr uint32_t BEEP_EVERY_MS = 30000;

// Battery limits for a 3.7 V lithium cell
constexpr uint16_t BATTERY_SAVE_MV = 3550;    // below this, report hourly
constexpr uint16_t BATTERY_STOP_MV = 3300;    // below this, stop measuring until it is charged
constexpr uint16_t BATTERY_SAVE_PERIOD_S = 3600;
