// For the small XIAO ESP32-C6 board inside the radar kit. Load it once, over the kit's own USB socket.
//
// It takes the place of the program that the kit is sold with, and keeps that board's Wi-Fi and
// Bluetooth off. It lets go of both wires to the radar, because our own board uses them.
void setup() {
  setCpuFrequencyMhz(80);
  pinMode(D6, INPUT_PULLUP);  // our own board speaks to the radar on this one. At rest it is HIGH
  pinMode(D7, INPUT);         // and listens to the radar on this one
}

void loop() { delay(1000); }
