# LoRa Smart EPS — Firmware

## Overview

This folder contains ESP32-based transmitter and receiver firmware for the LoRa Smart EPS project.

## Development Environment

| Parameter | Configuration |
|---|---|
| Arduino IDE | 2.3.10 |
| Board | ESP32 Dev Module |
| ESP32 Arduino Core | 3.2.0 |
| LoRa Library | Version 0.8.0 by Sandeep Mistry |
| Language | Embedded C/C++ |

## Firmware Structure

- [Transmitter Firmware](Transmitter/Transmitter.ino)
- [Receiver Firmware](Receiver/Receiver.ino)

## Transmitter Functions

- Read voltage and current using three INA226 monitors.
- Calculate electrical power.
- Monitor board temperature.
- Read electronic fuse fault indicators.
- Report telemetry through the serial interface.
- Support planned LoRa wireless transmission.

## Receiver Functions

- Receive LoRa telemetry packets.
- Display received data through the serial monitor.
- Report RSSI and SNR.

## LoRa Interface Pin Configuration

| LoRa Signal | ESP32 GPIO |
|---|---|
| SCK | GPIO 18 |
| MISO | GPIO 19 |
| MOSI | GPIO 23 |
| NSS | GPIO 5 |
| RESET | GPIO 27 |
| DIO0 | GPIO 26 |
| Power | 3.3 V |
| Ground | GND |

## Compilation Verification

| Parameter | Transmitter | Receiver |
|---|---:|---:|
| Program Storage | 333650 bytes (25%) | 302090 bytes (23%) |
| Global Variable Memory | 22124 bytes (6%) | 20644 bytes (6%) |
| Compilation Errors | 0 | 0 |
| Status | PASSED | PASSED |

### Transmitter Compilation

![Transmitter Compilation](../Screenshots/09_Transmitter_Compilation.png)

### Receiver Compilation

![Receiver Compilation](../Screenshots/10_Receiver_Compilation.png)

## Hardware and RF Limitations

- Both sketches have been successfully compiled.
- Firmware execution and physical hardware testing are pending.
- LoRa wireless communication testing is pending.
- RF is disabled by default.
- The receiver requires a separate ESP32 and compatible RFM95W LoRa module.
- Use a suitable antenna and verify permitted regional RF settings before enabling transmission.
- Telemetry authentication, encryption and remote output switching are not implemented.

## Programming Notes

The transmitter is designed to be programmed through the J5 UART interface using a compatible 3.3 V logic USB-to-UART adapter.

Verify the board power rails and connector pinout before programming. Avoid feeding power from two sources simultaneously.

Refer to the [Design Notes](../Documentation/Design_Notes.md) for additional hardware information.

---

[Return to Main Project README](../README.md)