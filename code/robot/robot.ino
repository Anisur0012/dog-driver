#include "body.h"
#include "radio.h"
#include "servos.h"
#include "wheels.h"

struct Button {
  uint32_t since = 0;
  bool used = false;

  bool held(bool pressed) {
    if (!pressed) {
      since = millis();
      used = false;
      return false;
    }
    if (used || millis() - since < holdTime) return false;
    used = true;
    return true;
  }
};

struct ModeSwitch {
  uint32_t since = 0;
  uint8_t last = noMode;

  uint8_t read(uint8_t mode) {
    if (mode != last) {
      since = millis();
      last = mode;
    }
    return millis() - since < holdTime ? uint8_t(noMode) : mode;
  }
};

Body body;
Servos servos;
Wheels wheels;
Button powerButton;
ModeSwitch modeSwitch;
uint32_t lastLoop = 0;

void setup() {
  wheels.begin();
  servos.begin();
  startRadio();
  lastLoop = millis();
}

void loop() {
  if (millis() - lastLoop < loopTime) return;
  lastLoop += loopTime;

  Packet packet = readRadio();
  if (powerButton.held(packet.power)) body.togglePower();
  uint8_t mode = modeSwitch.read(packet.mode);
  bool changing = mode != noMode && body.needsMode(mode == carMode);
  if (changing) body.setMode(mode == carMode);

  Speed speed = {
    packet.forward * walkSpeed / 100,
    -packet.side * sideSpeed / 100,
    -packet.turn * turnSpeed / 100
  };
  if (changing) speed = {0, 0, 0};
  body.update(speed, loopTime / 1000.0f);

  for (int leg = 0; leg < legCount; leg++) {
    if (body.isActive(leg)) servos.move(leg, body.pose[leg]);
    else servos.release(leg);
  }

  if (body.isDriving()) wheels.drive(packet.forward, packet.turn);
  else wheels.stop();
}
