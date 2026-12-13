// Jarvis - phase 1: IR test bench over serial.
// Commands:  help | learn | tv <power|up|down|mute> | audio <power|up|down|mute>
//            send <PROTOCOL> <hex> <bits>   e.g. send SAMSUNG 0xE0E040BF 32
#include <Arduino.h>
#include <IRutils.h>
#include "config.h"
#include "ir_blaster.h"
#include "ir_device.h"
#include "ir_receiver.h"

IrBlaster blaster(pin::IR_TX);
IrReceiver receiver(pin::IR_RX);
IrDevice tv("TV Samsung", blaster, SAMSUNG_TV);
IrDevice audio("Panasonic SA-CH350", blaster, PANASONIC_AUDIO);

bool learning = false;
String line;

void printHelp() {
  Serial.println(F("learn | tv <power|up|down|mute> | audio <power|up|down|mute>"));
  Serial.println(F("send <PROTOCOL> <hex> <bits> | status"));
}

void runDevice(IrDevice& d, const String& action) {
  bool ok = false;
  if (action == "power") ok = d.power();
  else if (action == "up") ok = d.volUp();
  else if (action == "down") ok = d.volDown();
  else if (action == "mute") ok = d.mute();
  else { Serial.println(F("unknown action")); return; }
  Serial.println(ok ? F("sent") : F("code not set (use learn, fill ir_codes.h)"));
}

void handle(String cmd) {
  cmd.trim();
  if (cmd.isEmpty()) return;
  int sp = cmd.indexOf(' ');
  String head = sp < 0 ? cmd : cmd.substring(0, sp);
  String rest = sp < 0 ? "" : cmd.substring(sp + 1);

  if (head == "help") printHelp();
  else if (head == "learn") {
    learning = !learning;
    Serial.println(learning ? F("learn ON: point a remote at the receiver")
                            : F("learn OFF"));
  } else if (head == "tv") runDevice(tv, rest);
  else if (head == "audio") runDevice(audio, rest);
  else if (head == "status") {
    Serial.println(tv.getEstado());
    Serial.println(audio.getEstado());
  } else if (head == "send") {
    char proto[24];
    char val[20];
    unsigned bits = 0;
    if (sscanf(rest.c_str(), "%23s %19s %u", proto, val, &bits) != 3) {
      Serial.println(F("usage: send <PROTOCOL> <hex> <bits>"));
      return;
    }
    IrCode c = {strToDecodeType(proto), strtoull(val, nullptr, 16),
                (uint16_t)bits};
    Serial.println(blaster.send(c) ? F("sent") : F("invalid protocol/bits"));
  } else Serial.println(F("? try: help"));
}

void setup() {
  Serial.begin(115200);
  blaster.begin();
  receiver.begin();
  Serial.println(F("Jarvis phase 1 - IR test bench. Type 'help'."));
}

void loop() {
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') { handle(line); line = ""; }
    else line += ch;
  }
  if (learning) receiver.poll(Serial);
}
