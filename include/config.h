#pragma once
#include <Arduino.h>

// ESP32-C3 SuperMini pin map.
// Avoid GPIO2, GPIO8, GPIO9 (strapping / boot / onboard LED).
namespace pin {
constexpr uint8_t IR_TX = 4;   // -> 100R -> S8050 base (IR LED on collector)
constexpr uint8_t IR_RX = 5;   // IR receiver OUT (learning codes)
constexpr uint8_t PIR   = 6;   // HC-SR501 OUT (3.3 V logic)
constexpr uint8_t RELAY = 7;   // relay module IN (phase 3)
}  // namespace pin
