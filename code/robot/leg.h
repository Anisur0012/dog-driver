#pragma once
#include <math.h>
#include "config.h"

struct Point {
  float x;
  float y;
  float height;
};

struct Angles {
  float swing;
  float lift;
  float knee;
};

inline float limit(float value, float low, float high) {
  return value < low ? low : value > high ? high : value;
}

inline float smooth(float t) {
  t = limit(t, 0, 1);
  return t * t * (3 - 2 * t);
}

inline float mix(float from, float to, float t) {
  return from + (to - from) * t;
}

inline Angles mix(const Angles &from, const Angles &to, float t) {
  return {mix(from.swing, to.swing, t), mix(from.lift, to.lift, t), mix(from.knee, to.knee, t)};
}

inline float degreesOf(float radians) {
  return radians * 180 / float(M_PI);
}

inline bool isFront(int leg) {
  return leg == frontLeft || leg == frontRight;
}

inline float sideOf(int leg) {
  return leg == frontLeft || leg == rearLeft ? 1 : -1;
}

inline Point homeOf(int leg, bool onWheels) {
  float end = isFront(leg) ? 1 : -1;
  float spread = onWheels ? 0 : footSpread;
  float reach = onWheels ? wheelReach : footReach;
  return {end * (hipX + spread), sideOf(leg) * (hipY + reach), onWheels ? driveHeight : standHeight};
}

inline Angles solve(int leg, const Point &point, bool onWheels) {
  float side = sideOf(leg);
  float ahead = point.x - (isFront(leg) ? hipX : -hipX);
  float out = point.y * side - hipY;
  float shin = onWheels ? wheelLength : footLength;
  float reach = hypotf(ahead, out) - hipLength;
  float distance = hypotf(reach, point.height);
  float bend = (thighLength * thighLength + distance * distance - shin * shin) / (2 * thighLength * distance);
  float lift = atan2f(point.height, reach) - acosf(limit(bend, -1, 1));
  float tilt = atan2f(thighLength * cosf(lift) - reach, point.height - thighLength * sinf(lift));

  Angles angles;
  angles.swing = side * degreesOf(atan2f(ahead, out));
  angles.lift = degreesOf(lift);
  angles.knee = degreesOf(tilt - lift) + (onWheels ? wheelAngle : footAngle);
  angles.swing = limit(angles.swing, -swingLimit, swingLimit);
  angles.lift = limit(angles.lift, liftMin, liftMax);
  angles.knee = limit(angles.knee, kneeMin, kneeMax);
  return angles;
}
