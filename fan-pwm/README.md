# STM8 fan controller

PlatformIO project for the STM8S003F3P6 using the STM8 Standard Peripheral
Library.

## PlatformIO setup

1. Install the PlatformIO IDE extension in VS Code.
2. Open this project folder (the folder containing `platformio.ini`).
3. Wait for PlatformIO to install the STM8 platform and toolchain.
4. Build the `stm8s003f3` environment.
5. Connect an ST-LINK to the target using SWIM and GND, then run Upload.

CLI commands:

```text
pio run -e stm8s003f3
pio run -e stm8s003f3 -t upload
```

## Pin connections

- PD2: direct 40 Hz GPIO waveform at 50% duty cycle.
- PC3: not used.
- PA1: LED output, toggled every 500 ms using TIM4 update events.

For a 3-pin 12 V DC fan, connect its red wire to 12 V and its black wire to
the drain of an N-channel MOSFET. Connect the MOSFET source to ground and PD2
to the gate through a suitable resistor. Use a gate pulldown resistor and a
flyback protection element if recommended for the fan. The yellow wire is only
the tachometer output. Ensure the fan supply, ST-LINK, and target share GND.
