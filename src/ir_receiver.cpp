#include "ir_receiver.h"

void IrReceiver::poll(Stream& out) {
  if (!_irrecv.decode(&_results)) return;
  out.println(resultToHumanReadableBasic(&_results));
  if (_results.decode_type == decode_type_t::UNKNOWN) {
    out.println(resultToSourceCode(&_results));  // raw timings
  }
  out.println();
  yield();
}
