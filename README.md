
# Angelet XTS690 USB MIDI Keyboard

Custom USB MIDI firmware for STM32F103C8T6.

## Hardware

- STM32F103C8T6
- USB Type-C
- ST-Link programmer
- Angelet XTS690 keyboard

## Development Stages

1. USB MIDI detection
2. Keyboard matrix identification
3. Keyboard key scanning
4. MIDI Note On and Note Off
5. Control panel buttons
6. Four potentiometers
7. Optional Bluetooth extension

## Build

This project uses PlatformIO and GitHub Actions.

Firmware output:

.pio/build/bluepill_f103c8/firmware.bin
