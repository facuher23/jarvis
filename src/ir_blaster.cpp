#include "ir_blaster.h"

bool IrBlaster::send(const IrCode& c, uint16_t repeat) {
  if (!c.valid()) return false;
  return _irsend.send(c.protocol, c.value, c.bits, repeat);
}
