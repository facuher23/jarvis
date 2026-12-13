#pragma once
#include <IRremoteESP8266.h>

struct IrCode {
  decode_type_t protocol;
  uint64_t value;
  uint16_t bits;
  bool valid() const { return protocol != decode_type_t::UNKNOWN && bits > 0; }
};

struct RemoteCodes {
  IrCode power;
  IrCode volUp;
  IrCode volDown;
  IrCode mute;
};

// Samsung TV: common Samsung32 codes. VERIFY by capturing your own remote
// with `learn` (some models differ).
constexpr RemoteCodes SAMSUNG_TV = {
    {SAMSUNG, 0xE0E040BF, 32},  // power (toggle)
    {SAMSUNG, 0xE0E0E01F, 32},  // volume up
    {SAMSUNG, 0xE0E0D02F, 32},  // volume down
    {SAMSUNG, 0xE0E0F00F, 32},  // mute
};

// Panasonic SA-CH350: codes unknown yet. Capture each button with `learn`,
// then paste protocol / value / bits here.
constexpr RemoteCodes PANASONIC_AUDIO = {
    {decode_type_t::UNKNOWN, 0, 0},  // power
    {decode_type_t::UNKNOWN, 0, 0},  // volume up
    {decode_type_t::UNKNOWN, 0, 0},  // volume down
    {decode_type_t::UNKNOWN, 0, 0},  // mute
};

// Panasonic/Kaseikyo 48-bit: 0x4004 | device | subdevice | function | checksum
// checksum = device ^ subdevice ^ function
inline IrCode panasonicCode(uint8_t dev, uint8_t sub, uint8_t fn) {
  uint8_t chk = dev ^ sub ^ fn;
  uint64_t v = (0x4004ULL << 32) | ((uint64_t)dev << 24) |
               ((uint64_t)sub << 16) | ((uint64_t)fn << 8) | chk;
  return {PANASONIC, v, 48};
}
