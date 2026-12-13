# Roadmap

## Phase 1: IR control (current)
- [ ] Wire IR LED + S8050 on the C3 SuperMini, IR receiver on a second pin
- [ ] Capture SA-CH350 codes: power, volume up, volume down (mute optional)
- [ ] Verify Samsung TV codes with the same method
- [ ] Send each code from serial and confirm the device reacts
- [ ] Tune range (transistor, resistor, aim)

## Phase 2: presence
- [ ] Read HC-SR501 (adjust sensitivity and delay pots)
- [ ] `PresenceSensor` module with debounce and "last seen" timer

## Phase 3: relay node
- [ ] Wall node firmware (C3 + 3.3 V relay), light and ceiling fan
- [ ] ESP-NOW link central to wall node
- [ ] Safety: enclosure, fuse, no exposed mains

## Phase 4: integrate (Mark I)
- [ ] Single `main` with all modules behind `Device`
- [ ] Clap detection with the sound sensor
- [ ] Auto-off when nobody is present

## Phase 5: voice (Mark II)
- [ ] ESP32-S3 + I2S microphone
- [ ] Local wake word "Jarvis" (ESP-SR) with fixed commands
- [ ] I2C display face, LED confirmation
