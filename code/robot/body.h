#pragma once
#include "walk.h"

enum class State { off, rising, walking, transforming, driving, sitting };

class Body {
public:
  Angles pose[legCount];
  State state = State::off;

  bool isOn() const { return state != State::off; }
  bool isDriving() const { return state == State::driving; }
  bool isActive(int leg) const { return isOn() && (state != State::rising || time >= leg * legDelay); }

  void togglePower() {
    if (state == State::off) {
      for (int leg = 0; leg < legCount; leg++) pose[leg] = sitPose(leg);
      startMove(State::rising);
    } else if (state == State::driving || (state == State::walking && !walk.active)) {
      startMove(State::sitting);
    }
  }

  bool needsMode(bool wheels) const { return isOn() && wheels != onWheels; }

  void setMode(bool wheels) {
    if (!needsMode(wheels)) return;
    if (state != State::driving && (state != State::walking || walk.active)) return;
    toWheels = wheels;
    for (int leg = 0; leg < legCount; leg++) {
      points[leg] = homeOf(leg, onWheels);
      folded[leg] = onWheels;
    }
    shift = 0;
    turn = 0;
    stage = 0;
    startMove(State::transforming);
  }

  void update(Speed speed, float dt) {
    time += dt;
    switch (state) {
      case State::rising: rise(); break;
      case State::sitting: sit(); break;
      case State::transforming: transform(); break;
      case State::walking: step(speed, dt); break;
      default: break;
    }
  }

private:
  static constexpr float legDelay = 0.2;
  static constexpr float moveTime = 1.5;
  const int order[legCount] = {frontLeft, rearRight, frontRight, rearLeft};
  const float stageTime[4] = {0.6, 0.4, 0.6, 0.5};

  Walk walk;
  Angles start[legCount];
  Point points[legCount];
  bool folded[legCount] = {};
  bool onWheels = false;
  bool toWheels = false;
  float time = 0;
  float shift = 0;
  float lastShift = 0;
  int turn = 0;
  int stage = 0;

  void startMove(State next) {
    state = next;
    time = 0;
    lastShift = shift;
    for (int leg = 0; leg < legCount; leg++) start[leg] = pose[leg];
  }

  Angles standPose(int leg) { return solve(leg, homeOf(leg, onWheels), onWheels); }

  Angles sitPose(int leg) {
    if (onWheels) return {0, sitLift, kneeMax};
    Point point = homeOf(leg, false);
    point.height = sitHeight;
    return solve(leg, point, false);
  }

  Angles shifted(int leg, Point point, bool wheel) {
    point.x -= shift;
    return solve(leg, point, wheel);
  }

  void rise() {
    float progress = smooth((time - legCount * legDelay) / moveTime);
    for (int leg = 0; leg < legCount; leg++) pose[leg] = mix(start[leg], standPose(leg), progress);
    if (progress >= 1) settle();
  }

  void sit() {
    float progress = smooth(time / moveTime);
    for (int leg = 0; leg < legCount; leg++) pose[leg] = mix(start[leg], sitPose(leg), progress);
    if (progress >= 1) state = State::off;
  }

  void settle() {
    shift = 0;
    walk.reset();
    state = onWheels ? State::driving : State::walking;
  }

  void step(Speed speed, float dt) {
    walk.update(speed, dt);
    shift = walk.shift;
    for (int leg = 0; leg < legCount; leg++) pose[leg] = shifted(leg, walk.feet[leg], false);
  }

  void transform() {
    float progress = smooth(time / stageTime[stage]);
    bool finished = turn == legCount;
    int moving = finished ? -1 : order[turn];

    if (stage == 0) {
      float target = finished ? 0 : isFront(moving) ? -bodyShift : bodyShift;
      shift = mix(lastShift, target, progress);
      for (int leg = 0; leg < legCount; leg++) pose[leg] = shifted(leg, points[leg], folded[leg]);
    } else {
      Angles goal = shifted(moving, homeOf(moving, toWheels), toWheels);
      if (stage == 1) goal = {start[moving].swing, foldLift, start[moving].knee};
      if (stage == 2) goal.lift = foldLift;
      pose[moving] = mix(start[moving], goal, progress);
    }

    if (progress < 1) return;
    if (finished) {
      onWheels = toWheels;
      settle();
      return;
    }
    if (stage == 3) {
      points[moving] = homeOf(moving, toWheels);
      folded[moving] = toWheels;
      turn++;
    }
    stage = (stage + 1) % 4;
    startMove(State::transforming);
  }
};
