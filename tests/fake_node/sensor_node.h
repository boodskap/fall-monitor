// Stands in for the shared sensor_node.h: settings, and no radio.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);

enum Link : uint8_t { kHomeReceiver = 0, kLorawan = 1 };
struct Settings { uint8_t link; };
extern Settings settings;
extern int32_t fakeHold, fakeBuzzer;
inline int32_t setting(uint8_t code) { return code == sensorlink::kHoldMin ? fakeHold : code == sensorlink::kBuzzer ? fakeBuzzer : 0; }
inline void beginNode() { prepareSensor(); }
inline void runNode() {}
