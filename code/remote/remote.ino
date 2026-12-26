#include <WiFi.h>
#include <esp_now.h>
#include "packet.h"

// upload code/mac_checker to the ROBOT esp32 and write the address it shows here
uint8_t robotAddress[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

const int powerPin = 25;
const int modePin = 26;
const int lightPin = 2;
const int deadZone = 8;
const uint32_t sendTime = 20;

struct Axis {
  int pin;
  int direction;
  int center;

  void begin() {
    long total = 0;
    for (int i = 0; i < 64; i++) {
      total += analogRead(pin);
      delay(2);
    }
    center = constrain(total / 64, 1000, 3000);
  }

  int read() {
    int value = analogRead(pin) - center;
    int range = value > 0 ? 4095 - center : center;
    int percent = value * 100 / range;
    if (abs(percent) < deadZone) return 0;
    percent = (abs(percent) - deadZone) * 100 / (100 - deadZone) * (percent > 0 ? 1 : -1);
    return constrain(percent * direction, -100, 100);
  }
};

Axis forwardAxis = {34, -1, 0};
Axis turnAxis = {35, -1, 0};
Axis sideAxis = {33, -1, 0};
uint32_t lastSend = 0;

template <typename Receiver>
void onSent(Receiver, esp_now_send_status_t status) {
  digitalWrite(lightPin, status == ESP_NOW_SEND_SUCCESS);
}

void setup() {
  pinMode(powerPin, INPUT_PULLUP);
  pinMode(modePin, INPUT_PULLUP);
  pinMode(lightPin, OUTPUT);
  forwardAxis.begin();
  turnAxis.begin();
  sideAxis.begin();

  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) ESP.restart();
  esp_now_register_send_cb(onSent);

  esp_now_peer_info_t robot = {};
  memcpy(robot.peer_addr, robotAddress, 6);
  esp_now_add_peer(&robot);
}

void loop() {
  if (millis() - lastSend < sendTime) return;
  lastSend = millis();

  Packet packet;
  packet.key = packetKey;
  packet.forward = forwardAxis.read();
  packet.turn = turnAxis.read();
  packet.side = sideAxis.read();
  packet.power = digitalRead(powerPin) == LOW;
  packet.mode = digitalRead(modePin) == LOW ? carMode : dogMode;
  esp_now_send(robotAddress, (uint8_t *)&packet, sizeof(packet));
}
