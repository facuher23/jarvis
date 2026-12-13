# Jarvis

Offline smart-room assistant built on ESP32. Controls lights, a ceiling fan, a TV and a music system over IR and relays, first with claps and later with a local wake word ("Jarvis"). No cloud.

> Status: **Phase 1, IR test bench** (work in progress).

## Goals

- Turn on/off and change volume on a **Panasonic SA-CH350** and a **Samsung TV** over IR.
- Detect presence with a PIR sensor.
- Switch the room light and ceiling fan with a relay node.
- Mark I: claps. Mark II: offline wake word and voice commands.
- Clean, modular C++ (one class per device and per module).

## Architecture

```
 [Central node: ESP32-C3]  --ESP-NOW-->  [Wall node: ESP32-C3 + relay]
   IR TX / IR RX / PIR / mic / display      light + ceiling fan
```

Every controllable thing implements `Device` (`getEstado()`), so the core can list and command them uniformly.

## Quick start

```bash
pio run -t upload
pio device monitor
```

Serial commands: `help`, `learn`, `tv power|up|down|mute`, `audio power|up|down|mute`, `send <PROTOCOL> <hex> <bits>`, `status`.

First step: run `learn`, press each button of the SA-CH350 remote, and copy protocol / value / bits into `include/ir_codes.h`. See [docs/ir-codes.md](docs/ir-codes.md).

## Docs

- [Hardware and wiring](docs/hardware.md)
- [Roadmap](ROADMAP.md)
- [IR codes](docs/ir-codes.md)

## Limitations

- IR is one-way: power is a toggle, so on/off state is assumed, not measured.
- Samsung codes are the common ones and must be verified against the real remote.
