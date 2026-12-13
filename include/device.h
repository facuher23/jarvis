#pragma once
#include <Arduino.h>

// Every controllable thing in the room implements this.
class Device {
 public:
  virtual ~Device() = default;
  virtual const char* name() const = 0;
  virtual String getEstado() const = 0;
};
