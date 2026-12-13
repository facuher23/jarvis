#include "ir_device.h"

bool IrDevice::power() {
  bool ok = _blaster.send(_codes.power);
  if (ok) _assumedOn = !_assumedOn;
  return ok;
}
bool IrDevice::volUp()   { return _blaster.send(_codes.volUp); }
bool IrDevice::volDown() { return _blaster.send(_codes.volDown); }
bool IrDevice::mute()    { return _blaster.send(_codes.mute); }

String IrDevice::getEstado() const {
  return String(_name) + ": " + (_assumedOn ? "ON" : "OFF") + " (assumed)";
}
