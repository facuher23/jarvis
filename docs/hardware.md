# Hardware

## Components (on hand)
| Part | Qty | Use |
|---|---|---|
| ESP32-C3 SuperMini | 2 | central node, wall (relay) node |
| IR emitter LED | 2 | transmit to TV / audio |
| IR receiver (38 kHz) | 2 | learn remote codes |
| S8050 NPN transistor | 2 | drive the IR LED |
| PIR HC-SR501 | 1 | presence |
| Relay module (3.3 V compatible) | 1+ | light, ceiling fan |
| I2S microphone | 1 | Mark II wake word |
| KY-037 sound sensor | 1 | Mark I claps |
| 0.96" I2C display | 1 | face / status |
| Resistors (100R, 220R...), dupont cables | - | |

Missing: ESP32-S3 N16R8 (needed for Mark II).

## Pin map (ESP32-C3 SuperMini)
| Signal | GPIO |
|---|---|
| IR TX | 4 |
| IR RX | 5 |
| PIR | 6 |
| Relay | 7 |

Avoid GPIO2, GPIO8 and GPIO9 (strapping and boot pins).

## IR transmitter (transistor driver)
```
GPIO4 --[100R]-- B (S8050)
5V ----[ 100R ]-- IR LED anode ; cathode -- C (S8050) ; E -- GND
```
A GPIO alone can drive an IR LED with 100R for short range. The transistor gives more current and range.
Check the datasheet: S8050 max Ic is 500 mA, keep the LED current around 50-100 mA.

## IR receiver
VCC to 3.3 V, GND to GND, OUT to GPIO5. Pin order depends on the part (VS1838B vs TSOP): check yours.

## PIR
HC-SR501 powered from 5 V, OUT is 3.3 V logic and can go straight to GPIO6.

## Relay and mains
Use a 3.3 V compatible module. Mains wiring must be enclosed and fused. If unsure, have an adult electrician check it.
