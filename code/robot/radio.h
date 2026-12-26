#pragma once
#include <WiFi.h>
#include <esp_now.h>
#include "config.h"
#include "packet.h"

portMUX_TYPE radioLock = portMUX_INITIALIZER_UNLOCKED;
Packet latest = {};
uint32_t latestTime = 0;
bool received = false;

template <typename Sender>
void onReceive(Sender, const uint8_t *data, int length) {
  if (length != sizeof(Packet)) return;
  Packet packet;
  memcpy(&packet, data, sizeof(packet));
  if (packet.key != packetKey) return;
  portENTER_CRITICAL(&radioLock);
  latest = packet;
  latestTime = millis();
  received = true;
  portEXIT_CRITICAL(&radioLock);
}

inline void startRadio() {
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) ESP.restart();
  esp_now_register_recv_cb(onReceive);
}

inline Packet readRadio() {
  portENTER_CRITICAL(&radioLock);
  Packet packet = latest;
  bool fresh = received && millis() - latestTime < signalTimeout;
  portEXIT_CRITICAL(&radioLock);
  return fresh ? packet : Packet{};
}
