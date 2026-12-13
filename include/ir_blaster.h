#pragma once
#include <IRsend.h>
#include "ir_codes.h"

class IrBlaster {
 public:
  explicit IrBlaster(uint8_t txPin) : _irsend(txPin) {}
  void begin() { _irsend.begin(); }
  bool send(const IrCode& c, uint16_t repeat = 0);

 private:
  IRsend _irsend;
};
