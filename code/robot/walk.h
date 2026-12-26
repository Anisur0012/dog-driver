#pragma once
#include "leg.h"

struct Speed {
  float x;
  float y;
  float turn;
};

class Walk {
public:
  Point feet[legCount];
  float shift = 0;
  bool active = false;

  void reset() {
    for (int leg = 0; leg < legCount; leg++) {
      feet[leg] = homeOf(leg, false);
      stepping[leg] = false;
    }
    active = false;
    phase = 0;
    shift = 0;
    speed = {0, 0, 0};
  }

  void update(Speed wanted, float dt) {
    bool moving = wanted.x != 0 || wanted.y != 0 || wanted.turn != 0;
    if (!active) {
      if (!moving) return;
      active = true;
      idleCycle = false;
      phase = 0;
    }

    float total = fabsf(wanted.x) / walkSpeed + fabsf(wanted.y) / sideSpeed + fabsf(wanted.turn) / turnSpeed;
    if (total > 1) wanted = {wanted.x / total, wanted.y / total, wanted.turn / total};

    float rate = dt / rampTime;
    speed.x += limit(wanted.x - speed.x, -walkSpeed * rate, walkSpeed * rate);
    speed.y += limit(wanted.y - speed.y, -sideSpeed * rate, sideSpeed * rate);
    speed.turn += limit(wanted.turn - speed.turn, -turnSpeed * rate, turnSpeed * rate);
    if (speed.x != 0 || speed.y != 0 || speed.turn != 0) idleCycle = false;

    phase += dt / walkPeriod;
    if (phase >= 1) {
      finishSteps();
      if (idleCycle && !moving) {
        reset();
        return;
      }
      phase -= 1;
      idleCycle = true;
    }

    shift = bodyShift * shiftAt(phase);
    for (int leg = 0; leg < legCount; leg++) moveFoot(leg, dt);
  }

private:
  const float stepLength = 0.16;
  const float stepStart[legCount] = {0.59, 0.09, 0.75, 0.25};
  Point from[legCount];
  bool stepping[legCount] = {};
  bool idleCycle = false;
  float phase = 0;
  Speed speed = {0, 0, 0};

  float shiftAt(float p) {
    if (p < 0.09f) return smooth(p / 0.09f);
    if (p < 0.41f) return 1;
    if (p < 0.59f) return 1 - 2 * smooth((p - 0.41f) / 0.18f);
    if (p < 0.91f) return -1;
    return smooth((p - 0.91f) / 0.09f) - 1;
  }

  Point landing(int leg) {
    Point home = homeOf(leg, false);
    float time = walkPeriod * (1 - stepLength) / 2;
    home.x += (speed.x - speed.turn * home.y) * time;
    home.y += (speed.y + speed.turn * homeOf(leg, false).x) * time;
    return home;
  }

  void finishSteps() {
    for (int leg = 0; leg < legCount; leg++) {
      if (stepping[leg]) feet[leg] = landing(leg);
      stepping[leg] = false;
    }
  }

  void moveFoot(int leg, float dt) {
    float progress = (phase - stepStart[leg]) / stepLength;
    if (progress >= 0 && progress < 1) {
      if (!stepping[leg]) from[leg] = feet[leg];
      stepping[leg] = true;
      Point target = landing(leg);
      feet[leg].x = mix(from[leg].x, target.x, smooth(progress));
      feet[leg].y = mix(from[leg].y, target.y, smooth(progress));
      feet[leg].height = standHeight - stepHeight * sinf(float(M_PI) * progress);
      return;
    }
    if (stepping[leg]) feet[leg] = landing(leg);
    stepping[leg] = false;
    float x = feet[leg].x;
    float y = feet[leg].y;
    feet[leg].x -= (speed.x - speed.turn * y) * dt;
    feet[leg].y -= (speed.y + speed.turn * x) * dt;
  }
};
