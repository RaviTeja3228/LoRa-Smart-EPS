# LoRa Smart EPS Firmware

## Overview

This folder contains ESP32 transmitter and receiver firmware
for the LoRa Smart Electrical Power System project.

## Development Environment

- Arduino IDE: 2.3.10
- Board: ESP32 Dev Module
- ESP32 Arduino Core: 3.2.0
- LoRa Library: 0.8.0 by Sandeep Mistry
- Programming Language: Embedded C/C++

## Firmware Files

- Transmitter/Transmitter.ino
- Receiver/Receiver.ino

## Compilation Results

| Parameter | Transmitter | Receiver |
|---|---:|---:|
| Program Storage | 333650 bytes | 302090 bytes |
| Global Variable Memory | 22124 bytes | 20644 bytes |
| Compilation Errors | 0 | 0 |
| Compilation Status | Passed | Passed |

## Hardware Requirements

- ESP32-WROOM-32E
- RFM95W-868S2 LoRa module
- Three INA226 monitoring ICs
- NTC temperature sensor
- External ESP32 and LoRa receiver
- Suitable RF antenna

## Compilation Screenshots

![Transmitter](../Screenshots/09_Transmitter_Compilation.png)

![Receiver](../Screenshots/10_Receiver_Compilation.png)

## Validation Status

Both firmware programs have been successfully compiled.

Physical hardware testing, sensor validation and wireless
communication testing are pending.

RF transmission is disabled by default. Frequency, transmit
power, airtime and antenna suitability must be verified
before enabling RF communication.

The transmitter uses UART connector J5 for programming.
The receiver displays telemetry, RSSI and SNR through the
Serial Monitor at 115200 baud.

The current firmware does not implement encryption,
authentication or remote output switching.
