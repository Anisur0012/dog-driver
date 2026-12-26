#pragma once
#include <Arduino.h>
#include "config.h"

class Wheels {
public:
  void begin() {
    for (int pin : {standbyPin, leftIn1, leftIn2, rightIn1, rightIn2, leftPwm, rightPwm}) {
      pinMode(pin, OUTPUT);
      digitalWrite(pin, LOW);
    }
  }

  void drive(int forward, int turn) {
    int leftGoal = constrain(forward + turn, -100, 100) * maxPower / 100;
    int rightGoal = constrain(forward - turn, -100, 100) * maxPower / 100;
    left += constrain(leftGoal - left, -powerStep, powerStep);
    right += constrain(rightGoal - right, -powerStep, powerStep);
    digitalWrite(standbyPin, HIGH);
    spin(leftPwm, leftIn1, leftIn2, left * leftDirection);
    spin(rightPwm, rightIn1, rightIn2, right * rightDirection);
  }

  void stop() {
    left = 0;
    right = 0;
    spin(leftPwm, leftIn1, leftIn2, 0);
    spin(rightPwm, rightIn1, rightIn2, 0);
    digitalWrite(standbyPin, LOW);
  }

private:
  int left = 0;
  int right = 0;

  void spin(int pwm, int in1, int in2, int power) {
    digitalWrite(in1, power > 0);
    digitalWrite(in2, power < 0);
    analogWrite(pwm, abs(power));
  }
};
