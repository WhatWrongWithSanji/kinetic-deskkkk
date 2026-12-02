#include <Wire.h>
#include <RTClib.h>

const double   STEPS_PER_REV   = 4075.7728;
const uint32_t STEP_INTERVAL_US = 1500;
const bool     HOLD_COILS       = false;

struct Disc {
  uint8_t  coil[4];
  uint8_t  hall;
  uint16_t divisions;
  int32_t  homeOffset;
  int64_t  posSteps;
  int64_t  ticks;
  uint16_t shown;
  uint8_t  phase;
};

Disc hours   = {{13, 14, 27, 26}, 34,  12, 0, 0, 0, 0, 0};
Disc minutes = {{25, 33, 32, 23}, 35, 60, 0, 0, 0, 0, 0};
Disc seconds = {{16, 17, 18, 19}, 36,  60, 0, 0, 0, 0, 0};
Disc* discs[3] = {&hours, &minutes, &seconds};

const uint8_t SEQ[8][4] = {
  {1,0,0,0},{1,1,0,0},{0,1,0,0},{0,1,1,0},{0,0,1,0},{0,0,1,1},{0,0,0,1},{1,0,0,1}
};

RTC_DS3231 rtc;
uint32_t lastStepUs = 0;
bool rehomedToday = false;

void writeCoils(Disc& d, bool on) {
  for (int i = 0; i < 4; i++) digitalWrite(d.coil[i], on ? SEQ[d.phase][i] : LOW);
}

void stepForward(Disc& d) {
  d.phase = (d.phase + 1) & 7;
  writeCoils(d, true);
  d.posSteps++;
}

int64_t targetSteps(const Disc& d) {
  return llround((double)d.ticks * STEPS_PER_REV / d.divisions);
}

void setValue(Disc& d, uint16_t v) {
  d.ticks += (v + d.divisions - d.shown) % d.divisions;
  d.shown = v;
}

bool anyMoving() {
  for (auto d : discs) if (d->posSteps < targetSteps(*d)) return true;
  return false;
}

void serviceMotors() {
  uint32_t now = micros();
  if (now - lastStepUs < STEP_INTERVAL_US) return;
  lastStepUs = now;
  for (auto d : discs) {
    if (d->posSteps < targetSteps(*d)) stepForward(*d);
    else if (!HOLD_COILS) writeCoils(*d, false);
  }
}

bool homeDisc(Disc& d) {
  const int32_t limit = (int32_t)(STEPS_PER_REV * 1.3);
  int32_t n = 0;
  while (digitalRead(d.hall) == LOW && n++ < limit) { stepForward(d); delayMicroseconds(STEP_INTERVAL_US); }
  n = 0;
  while (digitalRead(d.hall) == HIGH && n++ < limit) { stepForward(d); delayMicroseconds(STEP_INTERVAL_US); }
  if (n >= limit) { writeCoils(d, false); return false; }
  for (int32_t i = 0; i < d.homeOffset; i++) { stepForward(d); delayMicroseconds(STEP_INTERVAL_US); }
  d.posSteps = 0; d.ticks = 0; d.shown = 0;
  return true;
}

void showTime(const DateTime& t) {
  setValue(hours,   t.hour() % 12);
  setValue(minutes, t.minute());
  setValue(seconds, t.second());
}

void homeAllAndShow() {
  for (auto d : discs)
    if (!homeDisc(*d)) Serial.println("WARN: homing failed, check hall sensor and magnet");
  showTime(rtc.now());
  while (anyMoving()) serviceMotors();
  rehomedToday = true;
}

void handleSerial() {
  if (!Serial.available()) return;
  String s = Serial.readStringUntil('\n');
  int h, m, sec;
  if (sscanf(s.c_str(), "T %d %d %d", &h, &m, &sec) == 3) {
    DateTime n = rtc.now();
    rtc.adjust(DateTime(n.year(), n.month(), n.day(), h, m, sec));
    Serial.println("RTC set");
    homeAllAndShow();
  } else if (s.startsWith("H")) homeAllAndShow();
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(20);
  Wire.begin();
  if (!rtc.begin()) Serial.println("ERROR: RTC not found");
  if (rtc.lostPower()) rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  for (auto d : discs) {
    for (int i = 0; i < 4; i++) pinMode(d->coil[i], OUTPUT);
    pinMode(d->hall, INPUT);
  }
  homeAllAndShow();
}

void loop() {
  static uint8_t lastSec = 255;
  handleSerial();
  DateTime t = rtc.now();
  if (t.second() != lastSec) {
    lastSec = t.second();
    showTime(t);
    if (t.hour() == 3 && t.minute() == 0 && t.second() == 0 && !rehomedToday) { homeAllAndShow(); return; }
    if (t.hour() == 3 && t.minute() == 1) rehomedToday = false;
  }
  serviceMotors();
}
