# STM8 Fan PWM and PCB Files

This repository contains the STM8S003F3P6 fan-control firmware and its PCB manufacturing files. All projects are organized under `projects/`; future projects can be added there as separate folders.

## Firmware

The firmware generates a continuous GPIO waveform on PD2. The current `PWM_HIGH_TICKS = 12` and `PWM_LOW_TICKS = 13` settings produce approximately 40 Hz at 48% duty cycle. For 50 Hz at 50% duty cycle, set both values to `10` in `projects/fan-pwm/src/main.c`.

See the [firmware project README](projects/fan-pwm/README.md) for build, upload, pin, and PWM-setting details. The project includes Intel HEX and raw BIN images; the raw BIN is programmed at Flash address `0x8000`.

## PCB manufacturing files

The Gerber and drill files are in [`projects/gerber-obmanka-pcb/`](projects/gerber-obmanka-pcb/).