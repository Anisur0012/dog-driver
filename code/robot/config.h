#pragma once
#include <stdint.h>

const int sdaPin = 21;
const int sclPin = 22;
const uint8_t servoBoard = 0x40;

const int leftPwm = 25;
const int leftIn1 = 26;
const int leftIn2 = 27;
const int rightPwm = 32;
const int rightIn1 = 33;
const int rightIn2 = 14;
const int standbyPin = 13;

const int leftDirection = 1;
const int rightDirection = -1;
const int maxPower = 200;
const int powerStep = 10;

enum Leg { frontLeft, rearLeft, frontRight, rearRight, legCount };

const int swingDirection = 1;
const int liftDirection = 1;
const int kneeDirection = 1;

const float trim[legCount][3] = {
  {0, 0, 0},
  {0, 0, 0},
  {0, 0, 0},
  {0, 0, 0}
};

const float pulseCenter = 1500;
const float pulsePerDegree = 11.1;
const float pulseMin = 600;
const float pulseMax = 2400;

const float hipX = 62;
const float hipY = 61.5;
const float hipLength = 30;
const float thighLength = 70;
const float footLength = 96.2;
const float footAngle = 0;
const float wheelLength = 100.9;
const float wheelAngle = 79;

const float swingLimit = 45;
const float liftMin = -40;
const float liftMax = 30;
const float kneeMin = -38;
const float kneeMax = 62;

const float standHeight = 96.2;
const float driveHeight = 96.5;
const float sitHeight = 60;
const float footReach = 100;
const float wheelReach = 129.5;
const float footSpread = 25;

const float walkSpeed = 16;
const float sideSpeed = 12;
const float turnSpeed = 0.088;
const float walkPeriod = 2.4;
const float rampTime = 2;
const float stepHeight = 25;
const float bodyShift = 30;

const float foldLift = -30;
const float sitLift = -35;

const uint32_t loopTime = 20;
const uint32_t holdTime = 700;
const uint32_t signalTimeout = 500;
