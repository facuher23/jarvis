# IR codes

Capture with `learn`, then fill `include/ir_codes.h`.

## Panasonic SA-CH350
| Button | Protocol | Value | Bits |
|---|---|---|---|
| Power | ? | ? | ? |
| Volume up | ? | ? | ? |
| Volume down | ? | ? | ? |
| Mute | ? | ? | ? |

## Samsung TV
| Button | Protocol | Value | Bits |
|---|---|---|---|
| Power | SAMSUNG | 0xE0E040BF | 32 |
| Volume up | SAMSUNG | 0xE0E0E01F | 32 |
| Volume down | SAMSUNG | 0xE0E0D02F | 32 |
| Mute | SAMSUNG | 0xE0E0F00F | 32 |

(Common values, not yet verified on this TV.)

## Finding Panasonic codes without the remote (`scan`)
Format: `0x4004 | device | sub | function | checksum` (checksum = XOR of the three).
Known guess: power = `0x40040500BCB9` (device 05, sub 00, function BC).

Try these device/sub pairs, one at a time, watching the unit:
```
scan 05 00
scan 0D 00
scan 02 20
scan 02 A0
```
Each run sends function 0x00..0xFF, one every 1.5 s. When the volume moves, write down the `fn=` value shown, then `stop`.
Note the volume up and down codes, then add them to `include/ir_codes.h`.
