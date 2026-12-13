#pragma once
#include "device.h"
#include "ir_blaster.h"

// A device controlled over IR (TV, audio system...).
// IR is one-way: power is a toggle, so the state is ASSUMED, not measured.
class IrDevice : public Device {
 public:
  IrDevice(const char* name, IrBlaster& blaster, const RemoteCodes& codes)
      : _name(name), _blaster(blaster), _codes(codes) {}

  bool power();
  bool volUp();
  bool volDown();
  bool mute();

  const char* name() const override { return _name; }
  String getEstado() const override;

 private:
  const char* _name;
  IrBlaster& _blaster;
  const RemoteCodes& _codes;
  bool _assumedOn = false;
};
