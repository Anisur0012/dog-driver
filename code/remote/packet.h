#pragma once
#include <stdint.h>

const uint32_t packetKey = 0xD06D2138;

enum Mode : uint8_t { noMode, dogMode, carMode };

struct __attribute__((packed)) Packet {
  uint32_t key;
  int8_t forward;
  int8_t turn;
  int8_t side;
  uint8_t power;
  uint8_t mode;
};
