# Real-Time Sensor Data Acquisition and Monitoring System

Embedded C firmware for the LPC2129 (ARM7) microcontroller. It reads a temperature sensor
and a light sensor, checks them against limits and sends the results over UART.

> **Status:** the calculations are tested on a PC. The firmware is written for Keil uVision
> and has **not been tested on hardware**.

## How it works

```text
Timer interrupt (100 ms) -> read ADC -> average 8 readings -> check limits -> LED and UART
```

- **Timer 0** interrupts every 100 ms and sets a flag. The main loop does the work.
- **ADC** reads both sensors.
- **Averaging** the last 8 readings reduces noise.
- **Alarm LED** turns on at 45 C or higher, or when light is 20 % or lower.
- **UART** sends one line per second at 9600 baud.

Output format (example, not recorded data):

```text
Temp: 25.1 C, Light: 55 %, OK
```

## Connections

| Part | LPC2129 pin |
|---|---|
| LM35 temperature sensor output | P0.28 (AIN1) |
| LDR voltage divider, brighter = higher voltage | P0.29 (AIN2) |
| UART transmit | P0.0 (TXD0) |
| Alarm LED, on when high | P0.10 |

The board needs a 12 MHz crystal. ADC inputs must not go above 3.3 V.

## Files

| File | Purpose |
|---|---|
| `main.c` | Timer, ADC, UART and main loop |
| `sensor.c`, `sensor.h` | Averaging, unit conversion and limit check |
| `test_sensor.c` | PC tests for `sensor.c` |

Register names such as `T0TCR` and `ADCR` come from the `LPC21xx.h` header included with Keil.

## Build in Keil uVision

1. Create a project for the NXP LPC2129 and accept the default `Startup.s`.
2. Add `main.c` and `sensor.c`. Do not add `test_sensor.c`.
3. In **Options for Target > Output**, select **Create HEX File**.
4. Press **F7** to build.

The default `Startup.s` sets a 60 MHz CPU clock and a 15 MHz peripheral clock.

## Run the PC tests

```sh
make test   # needs gcc
```

## License

[MIT](LICENSE)
