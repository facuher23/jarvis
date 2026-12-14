// Jarvis - phase 1: IR test bench over serial.
// Commands:  help | learn | tv <power|up|down|mute> | audio <power|up|down|mute>
//            scan <dev> <sub> | stop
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

// Brute-force scan of Panasonic function codes (no original remote needed).
bool scanning = false;
uint8_t scanDev = 0, scanSub = 0;
int scanFn = 0, scanEnd = 255;
uint32_t scanLast = 0;
const uint32_t SCAN_INTERVAL_MS = 1500;
String line;

void printHelp() {
  Serial.println(F("learn | tv <power|up|down|mute> | audio <power|up|down|mute>"));
  Serial.println(F("blink <gpio> | send <PROTOCOL> <hex> <bits> | scan <dev> <sub> [start] [end] | stop | status"));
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
  else if (head == "blink") {
    // blink <gpio> : toggles a pin 10 s to check wiring with a visible LED
    int g = rest.toInt();
    if (g < 0 || g > 21 || rest.isEmpty()) {
      Serial.println(F("usage: blink <gpio 0-21>"));
      return;
    }
    Serial.printf("blinking GPIO%d for 10 s...\n", g);
    pinMode(g, OUTPUT);
    for (int i = 0; i < 20; i++) {
      digitalWrite(g, i % 2);
      delay(500);
    }
    digitalWrite(g, LOW);
    Serial.println(F("done"));
  } else if (head == "stop") {
    scanning = false;
    Serial.println(F("scan stopped"));
  } else if (head == "scan") {
    // scan <devHex> <subHex> [startHex] [endHex]   e.g. scan 05 00
    char d[8], sb[8], a[8] = "0", b[8] = "FF";
    if (sscanf(rest.c_str(), "%7s %7s %7s %7s", d, sb, a, b) < 2) {
      Serial.println(F("usage: scan <dev> <sub> [start] [end]  (hex)"));
      return;
    }
    scanDev = strtoul(d, nullptr, 16);
    scanSub = strtoul(sb, nullptr, 16);
    scanFn = strtoul(a, nullptr, 16);
    scanEnd = strtoul(b, nullptr, 16);
    scanning = true;
    scanLast = 0;
    Serial.printf("scan dev=0x%02X sub=0x%02X fn=0x%02X..0x%02X ('stop' to end)\n",
                  scanDev, scanSub, scanFn, scanEnd);
  } else if (head == "status") {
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
  if (scanning && millis() - scanLast >= SCAN_INTERVAL_MS) {
    scanLast = millis();
    if (scanFn > scanEnd) {
      scanning = false;
      Serial.println(F("scan done"));
    } else {
      IrCode c = panasonicCode(scanDev, scanSub, (uint8_t)scanFn);
      blaster.send(c);
      Serial.printf("fn=0x%02X  value=0x%012llX\n", scanFn,
                    (unsigned long long)c.value);
      scanFn++;
    }
  }
}
