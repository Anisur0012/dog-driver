#include <Wire.h>

const int sdaPin = 21;
const int sclPin = 22;
const uint8_t servoBoard = 0x40;
const int servoCount = 12;
const float pulseCenter = 1500;

void write(uint8_t place, uint8_t value) {
  Wire.beginTransmission(servoBoard);
  Wire.write(place);
  Wire.write(value);
  Wire.endTransmission();
}

void center(int channel) {
  uint16_t ticks = lroundf(pulseCenter * 4096 / 20000);
  Wire.beginTransmission(servoBoard);
  Wire.write(0x06 + channel * 4);
  Wire.write(0);
  Wire.write(0);
  Wire.write(ticks & 0xFF);
  Wire.write(ticks >> 8);
  Wire.endTransmission();
}

void setup() {
  Wire.begin(sdaPin, sclPin, 400000);
  write(0x00, 0x10);
  write(0xFE, 121);
  write(0x00, 0x20);
  delay(5);
  for (int channel = 0; channel < servoCount; channel++) {
    center(channel);
    delay(300);
  }
}

void loop() {
}
