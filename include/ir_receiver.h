#pragma once
#include <IRrecv.h>
#include <IRutils.h>

// Prints every received IR signal so we can learn remote codes.
class IrReceiver {
 public:
  explicit IrReceiver(uint8_t rxPin) : _irrecv(rxPin, 1024, 50, true) {}
  void begin() { _irrecv.enableIRIn(); }
  void poll(Stream& out);

 private:
  IRrecv _irrecv;
  decode_results _results;
};
