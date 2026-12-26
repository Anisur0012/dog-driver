#pragma once
#include <Arduino.h>
#include <Wire.h>
#include "leg.h"

class Servos {
public:
  void begin() {
    Wire.begin(sdaPin, sclPin, 400000);
    write(0x00, 0x10);
    write(0xFE, 121);
    write(0x00, 0x20);
    delay(5);
    for (int leg = 0; leg < legCount; leg++) release(leg);
  }

  void move(int leg, const Angles &angles) {
    uint16_t ticks[3] = {
      ticksFor(angles.swing * swingDirection + trim[leg][0]),
      ticksFor(angles.lift * liftDirection + trim[leg][1]),
      ticksFor(angles.knee * kneeDirection + trim[leg][2])
    };
    send(leg, ticks);
  }

  void release(int leg) {
    uint16_t ticks[3] = {0x1000, 0x1000, 0x1000};
    send(leg, ticks);
  }

private:
  uint16_t ticksFor(float angle) {
    float pulse = limit(pulseCenter + angle * pulsePerDegree, pulseMin, pulseMax);
    return lroundf(pulse * 4096 / 20000);
  }

  void write(uint8_t place, uint8_t value) {
    Wire.beginTransmission(servoBoard);
    Wire.write(place);
    Wire.write(value);
    Wire.endTransmission();
  }

  void send(int leg, const uint16_t *ticks) {
    Wire.beginTransmission(servoBoard);
    Wire.write(0x06 + leg * 12);
    for (int joint = 0; joint < 3; joint++) {
      Wire.write(0);
      Wire.write(0);
      Wire.write(ticks[joint] & 0xFF);
      Wire.write(ticks[joint] >> 8);
    }
    Wire.endTransmission();
  }
};
