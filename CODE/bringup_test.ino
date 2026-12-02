#include <Wire.h>
#include <RTClib.h>

const uint8_t COIL[3][4] = {{13, 14, 27, 26}, {25, 33, 32, 23}, {16, 17, 18, 19}};
const uint8_t HALL[3]    = {34, 35, 36};
const uint8_t SEQ[8][4]  = {{1,0,0,0},{1,1,0,0},{0,1,0,0},{0,1,1,0},{0,0,1,0},{0,0,1,1},{0,0,0,1},{1,0,0,1}};
const int  STEPS_PER_REV = 4076;
const uint32_t STEP_US   = 1500;
uint8_t phase[3] = {0, 0, 0};
RTC_DS3231 rtc;

void coils(int m, bool on) { for (int i = 0; i < 4; i++) digitalWrite(COIL[m][i], on ? SEQ[phase[m]][i] : LOW); }
void stepOnce(int m) { phase[m] = (phase[m] + 1) & 7; coils(m, true); delayMicroseconds(STEP_US); }

void spin(int m, int steps) {
  Serial.printf("Motor %d: %d steps forward...\n", m + 1, steps);
  for (int i = 0; i < steps; i++) stepOnce(m);
  coils(m, false);
  Serial.println("done. Did the disc turn counter clockwise as seen from the front? If not, reverse the coil order.");
}

void measure(int m) {
  bool last = digitalRead(HALL[m]); int onStep = -1, offStep = -1;
  int total = (int)(STEPS_PER_REV * 1.2);
  for (int i = 0; i < total; i++) {
    stepOnce(m);
    bool now = digitalRead(HALL[m]);
    if (last && !now && onStep < 0) onStep = i;
    if (!last && now && onStep >= 0 && offStep < 0) offStep = i;
    last = now;
  }
  coils(m, false);
  if (onStep < 0) { Serial.println("No hall trigger seen: check magnet, sensor orientation, 5V supply and pull up."); return; }
  Serial.printf("Disc %d: sensor ON at step %d, OFF at step %d (width %d steps, centre %d)\n", m + 1, onStep, offStep, offStep - onStep, (onStep + offStep) / 2);
  Serial.println("Start with homeOffset = 0; if the zero mark stops off centre, adjust it by the difference.");
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  for (int m = 0; m < 3; m++) { for (int i = 0; i < 4; i++) pinMode(COIL[m][i], OUTPUT); pinMode(HALL[m], INPUT); coils(m, false); }
  Serial.println("Bring up ready. Commands: i, h, 1, 2, 3, p1, p2, p3");
}

void loop() {
  if (!Serial.available()) return;
  String c = Serial.readStringUntil('\n'); c.trim();
  if (c == "i") {
    for (uint8_t a = 1; a < 127; a++) { Wire.beginTransmission(a); if (Wire.endTransmission() == 0) Serial.printf("I2C device at 0x%02X\n", a); }
    if (rtc.begin()) { DateTime t = rtc.now(); Serial.printf("RTC time %04d/%02d/%02d %02d:%02d:%02d\n", t.year(), t.month(), t.day(), t.hour(), t.minute(), t.second()); }
    else Serial.println("RTC not found");
  } else if (c == "h") {
    uint32_t end = millis() + 5000;
    while (millis() < end) { Serial.printf("H=%d M=%d S=%d  (0 = magnet detected)\n", digitalRead(HALL[0]), digitalRead(HALL[1]), digitalRead(HALL[2])); delay(250); }
  } else if (c == "1" || c == "2" || c == "3") spin(c[0] - '1', STEPS_PER_REV);
  else if (c.length() == 2 && c[0] == 'p' && c[1] >= '1' && c[1] <= '3') measure(c[1] - '1');
  else Serial.println("Unknown command");
}
