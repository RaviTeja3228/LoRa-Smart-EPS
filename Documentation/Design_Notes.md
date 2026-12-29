# Smart EPS — LoRa-enabled Electrical Power Distribution and Telemetry

**Rev A | KiCad 10.0.8 | Four-Layer PCB | Educational Portfolio Project**

**Author: Vara Naga Raviteja**

## 1. Project Overview

LoRa Smart EPS is an original, editable four-layer low-voltage DC PCB design created with AI assistance as an educational engineering portfolio project.

The board is designed to distribute power from a regulated 12 V DC bench supply to three nominal output rails, protect each output with a hardware electronic fuse, and support voltage, current, power, fault, and temperature monitoring using an ESP32 and a LoRa transceiver.

The project combines power electronics, PCB design, embedded systems, electrical monitoring, and wireless communication.

It is a CAD-verified and firmware compilation-verified prototype design, not a physically tested or production-ready product.

## 2. Open the Project in KiCad on Windows

1. Download or clone the entire repository. Do not separate its project files or rename the project base name.

2. Open `06_LoRa_Smart_EPS.kicad_pro` in KiCad 10.

3. The project symbol and footprint libraries are included and use relative KIPRJMOD paths. Other footprints use standard KiCad libraries.

4. Open the schematic editor, inspect each named circuit block, and run Inspect → Electrical Rules Checker.

5. Open the PCB Editor and run Inspect → Design Rules Checker, with zone refill and schematic parity verification enabled.

6. Press `Alt+3` to open the 3D Viewer.

7. The primary project uses standard KiCad 3D model paths. If the required standard models are unavailable, install the KiCad 3D model package or open:

   `Preview/Smart_EPS_3D_Preview.kicad_pcb`

8. The separate visualization PCB includes simplified component models, not manufacturer-certified mechanical models. Do not edit or fabricate from the preview PCB.

9. Review the schematic PDF, PCB layer PDF, bill of materials, verification reports, Gerber files, and drill files.

10. Fabrication files are provided for educational review and must be regenerated and verified against the latest editable PCB before manufacturing.

## 3. System Architecture

### 3.1 Input Power Supply

- Regulated, isolated 12 V DC supply.
- Maximum input supply rating: 3 A.
- J1 input connector.
- F1: 3 A fuse.
- B560C series diode for reverse-polarity protection.
- Input filter capacitors.

### 3.2 Output Power Distribution

- J2: Protected nominal 12 V pass-through output.
- J3: Nominal 5 V buck converter output.
- J4: Nominal 3.3 V buck converter output.
- Independent TSR 2-2433 converter for the always-on microcontroller and radio supply.

The nominal 12 V channel is not a regulated 12 V output.

All output rails share a common ground and are not electrically isolated from one another.

### 3.3 Electronic Fuse Protection

Three TPS259620DDA electronic fuses provide the intended output protection functions:

- Programmable overcurrent limiting.
- Soft-start control.
- Overvoltage clamping.
- Thermal latch-off protection.

The input fuse and reverse-polarity diode provide separate protection functions.

The output rails are enabled by their respective source supplies. Firmware-controlled remote output switching is not implemented.

### 3.4 Electrical Power Monitoring

The board contains three INA226AIDGS monitoring ICs.

| Parameter | Specification |
|---|---|
| Monitoring IC | INA226AIDGS |
| Quantity | 3 |
| Shunt Resistance | 20 mΩ |
| Shunt Power Rating | 1 W |
| I2C Address 1 | 0x40 |
| I2C Address 2 | 0x41 |
| I2C Address 3 | 0x44 |

The monitor VBUS connections are located on the load side.

The shunt layout uses separate sensing traces from the resistor pad nets. Production Kelvin-sensing accuracy must be reviewed and calibrated.

### 3.5 Embedded System and Communication

The embedded system includes:

- ESP32-WROOM-32E microcontroller module.
- RFM95W-868S2 LoRa module.
- SPI communication interface.
- UART programming interface.
- RESET and BOOT push buttons.
- OLED I2C display header.
- NTC temperature-sensing voltage divider.
- Status LED.
- U.FL antenna connector.

The RFM95W module belongs to the SX127x family and was selected instead of the originally considered SX1262 to support the selected library and footprint workflow.

## 4. PCB Layer Configuration

| Copper Layer | Function |
|---|---|
| F.Cu | Signal routing and power distribution |
| In1.Cu | Ground reference plane |
| In2.Cu | Additional internal routing |
| B.Cu | Routing and ground distribution |

Front and bottom ground zones are also included.

### Mechanical Specifications

| Parameter | Specification |
|---|---|
| PCB Layers | 4 |
| Approximate Dimensions | 131 × 97 mm bounding rectangle |
| Electrical Components | 70 |
| Mounting Holes | 4 |
| Total Board Footprints | 74 |
| RF Antenna Area | PCB cutback provided |
| PCB Identification | Rear silkscreen identification |

These statistics refer to the archived Rev A design.

## 5. Electrical Design Targets

The following values are design targets and are not experimentally measured ratings.

| Channel | Load Target | R_ILM | Typical Programmed Limit | OVCSEL |
|---|---:|---:|---:|---|
| J2 Nominal 12 V | 1.0 A | 750 Ω | 1.215 A | Open, approximately 13.7 V |
| J3 Nominal 5 V | 1.5 A | 499 Ω | 1.821 A | 400 kΩ to GND, approximately 5.7 V |
| J4 Nominal 3.3 V | 0.8 A | 976 Ω | 0.936 A | GND, approximately 3.8 V |

## 6. Electronic Fuse Current Limit Calculation

The nominal TPS2596 current limit formula used in the design is:

```text
I_LIM = (903 / R_ILM) + 0.0112 A
```

Where:

- I_LIM is the typical programmed current limit.
- R_ILM is the current limit programming resistance in ohms.

### J2 — Nominal 12 V Output

```text
R_ILM = 750 Ω

I_LIM = (903 / 750) + 0.0112

I_LIM = approximately 1.215 A
```

### J3 — Nominal 5 V Output

```text
R_ILM = 499 Ω

I_LIM = (903 / 499) + 0.0112

I_LIM = approximately 1.821 A
```

### J4 — Nominal 3.3 V Output

```text
R_ILM = 976 Ω

I_LIM = (903 / 976) + 0.0112

I_LIM = approximately 0.936 A
```

These programmed limits are typical calculated values.

Actual operating limits must be verified against manufacturer datasheets, component tolerances, and thermal behavior.

### Output Voltage Limitations

- J2 is an unregulated protected pass-through.
- The diode, electronic fuse, and current-sensing shunt introduce voltage drops.
- The 5 V and 3.3 V load connectors also experience protection and shunt voltage drops.
- The 5 V load target was reduced from 2 A to 1.5 A to provide design margin below the selected electronic fuse and converter limits.
- The 3.3 V load target was reduced to 0.8 A.
- Simultaneous full-load operation has not been verified.
- Voltage regulation, track temperature, and thermal performance have not been measured.

Do not assume that all output channels can operate simultaneously at their maximum design targets.

## 7. PCB Track Width Configuration

| Track Category | Width |
|---|---:|
| Planned Main Power Runs | 0.65 mm |
| Electronic Fuse Pad Neckdowns | 0.45 mm |
| Signal and Sense Tracks | 0.20 mm |

Current-carrying capability must be evaluated using the actual PCB stackup, copper thickness, track geometry, ambient temperature, and allowable temperature rise.

## 8. Connector Pin Configuration

Square pad indicates Pin 1.

| Connector | Pin Configuration |
|---|---|
| J1 | Pin 1: +12 V Input, Pin 2: GND |
| J2 | Pin 1: Nominal 12 V Output, Pin 2: GND |
| J3 | Pin 1: Nominal 5 V Output, Pin 2: GND |
| J4 | Pin 1: Nominal 3.3 V Output, Pin 2: GND |
| J5 | Pin 1: GND, Pin 2: ESP_TX, Pin 3: ESP_RX, Pin 4: 3V3_AON |
| J6 | Pin 1: GND, Pin 2: 3V3_AON, Pin 3: SCL, Pin 4: SDA |
| J7 | U.FL RF Signal and GND |

### J5 — UART Programming Interface

- Use a compatible 3.3 V logic USB-to-UART adapter.
- Cross the transmitter and receiver signals.
- Connect the common ground.
- Normally leave the adapter VCC disconnected and power the EPS board through J1.
- Avoid powering the board from two sources simultaneously.
- Hold BOOT, pulse RESET, and release BOOT to enter the programming workflow.

Verify the connector orientation and supply voltages before connecting hardware.

### J6 — OLED Display Interface

- The display must support 3.3 V operation.
- Do not connect 5 V I2C signals directly.
- OLED firmware is not currently included.

### J7 — RF Antenna Interface

- Use an appropriate matched-band antenna.
- RF impedance and antenna performance require verification.
- Confirm regional RF requirements before enabling transmission.

## 9. ESP32 GPIO Pin Configuration

| Function | ESP32 GPIO |
|---|---|
| I2C SDA | GPIO 21 |
| I2C SCL | GPIO 22 |
| LoRa SCK | GPIO 18 |
| LoRa MISO | GPIO 19 |
| LoRa MOSI | GPIO 23 |
| LoRa NSS | GPIO 5 |
| LoRa RESET | GPIO 27 |
| LoRa DIO0 | GPIO 26 |
| LoRa DIO1 | GPIO 25 |
| 12 V Electronic Fuse Fault | GPIO 36 |
| 5 V Electronic Fuse Fault | GPIO 35 |
| 3.3 V Electronic Fuse Fault | GPIO 39 |
| NTC ADC Input | GPIO 34 |
| Status LED | GPIO 32 |
| UART0 TX | GPIO 1 |
| UART0 RX | GPIO 3 |

Electronic fuse fault signals are active low.

## 10. CAD Verification

The archived Rev A design was verified using KiCad 10.0.8.

| Verification Parameter | Result |
|---|---:|
| ERC Errors | 0 |
| ERC Warnings | 0 |
| DRC Violations | 0 |
| Missing Connections After Zone Refill | 0 |
| Schematic-to-PCB Parity Issues | 0 |
| Total Board Footprints | 74 |
| Through Vias | 134 |
| Track Segments | 957 |

Standard KiCad ignored-test settings are documented in the verification reports.

No custom DRC exclusions or suppression markers were added during organization.

Zone-fill and schematic parity checks were performed on the archived editable board.

Gerber files, plated and non-plated drill files, and 3D visualizations were generated and reviewed.

### Verification Reports

- [ERC Report](ERC_Report.txt)
- [DRC Report](DRC_Report.txt)
- [Schematic PDF](Schematic.pdf)
- [PCB Layers PDF](PCB_Layers.pdf)
- [Bill of Materials](BOM.csv)

CAD verification does not establish electrical behavior, thermal capacity, RF impedance, production tolerances, or functional hardware performance.

## 11. Firmware Development

Separate transmitter and receiver sketches are included in the Firmware folder.

### Development Environment

| Parameter | Configuration |
|---|---|
| Arduino IDE | 2.3.10 |
| Board | ESP32 Dev Module |
| ESP32 Arduino Core | 3.2.0 |
| LoRa Library | Version 0.8.0 by Sandeep Mistry |
| Programming Language | Embedded C/C++ |

### Firmware Compilation Verification

| Parameter | Transmitter | Receiver |
|---|---:|---:|
| Program Storage | 333650 bytes (25%) | 302090 bytes (23%) |
| Global Variable Memory | 22124 bytes (6%) | 20644 bytes (6%) |
| Compilation Errors | 0 | 0 |
| Compilation Status | PASSED | PASSED |

### Transmitter Compilation

![Transmitter Compilation](../Screenshots/09_Transmitter_Compilation.png)

### Receiver Compilation

![Receiver Compilation](../Screenshots/10_Receiver_Compilation.png)

### Current Firmware Validation Status

Both transmitter and receiver Arduino sketches have been successfully compiled.

Firmware execution, physical hardware operation, and LoRa wireless communication testing are pending.

RF transmission is disabled by default.

- [Transmitter Firmware](../Firmware/Transmitter/Transmitter.ino)
- [Receiver Firmware](../Firmware/Receiver/Receiver.ino)
- [Firmware Documentation](../Firmware/README.md)

## 12. Critical Prototype Review Before Ordering or Powering

### Input Supply Safety

Use a regulated, isolated 12 V DC supply only.

Do not connect this prototype directly to:

- AC mains.
- Automotive batteries.
- Solar arrays.
- High-energy battery storage systems.
- Electrical distribution lines.

### Component Selection Review

Check purchasing part numbers, lead forms, footprints, pinouts, component ratings, and tolerances against the latest manufacturer datasheets.

The passive component BOM is a starting specification, not an approved vendor list.

Verify input and output capacitors against TSR converter requirements, including ESR, voltage bias, and allowable capacitance.

Select a suitable fuse time-current characteristic and evaluate diode thermal performance.

### PCB Manufacturing Review

Confirm that the PCB manufacturer supports:

- 0.15 mm minimum clearance.
- 0.20 mm minimum thermal via drill.
- Fine-pitch solder mask features.
- The selected four-layer stackup.
- Appropriate solder paste and thermal via processing.

Review copper weight, trace currents, connector ratings, shunt placement, total load, and electronic fuse temperature rise.

### RF Verification

RF trace impedance must be evaluated using the actual manufacturing stackup and antenna manufacturer guidance.

The intended 50 Ω RF impedance has not been verified.

LoRa range and regulatory compliance have not been validated.

Enable RF transmission only after confirming a suitable antenna and compliant regional channel, power, and airtime settings.

### Hardware Testing

Before functional testing, review:

- ESP32 boot strap configuration.
- Reset timing.
- I2C pull-up resistors.
- Power rail voltages.
- Controller and sensor pinouts.
- Current monitoring accuracy.
- Electronic fuse response.
- Overload behavior.
- Thermal response.
- Latch-off recovery.

Initial testing should use a current-limited isolated bench supply with no output loads connected.

Follow a reviewed prototype bring-up procedure and confirm the always-on 3.3 V rail, converter outputs, output rails, and absence of short circuits before applying loads.

Increase loads cautiously while monitoring voltage, current, and temperature.

Discontinue testing if any component overheats or the supply behaves unexpectedly.

The electronic fuse circuits are not safety-certified protection devices.

### Compatible Remote Receiver

A separate ESP32 development board and RFM95W LoRa module are required for the receiver.

The receiver must use the documented SPI connections, 3.3 V supply, common ground, and suitable antenna.

Both transmitter and receiver sketches have been successfully compiled using the ESP32 Dev Module configuration.

Firmware execution, physical hardware operation, and LoRa wireless communication testing remain pending.

RF transmission is disabled by default.

The following functions have not been implemented:

- Remote output switching.
- Telemetry authentication.
- Telemetry encryption.
- Cloud or mobile dashboard.
- Dedicated receiver PCB.
- OLED display firmware.

## 13. Fabrication and Revision Limitations

The included Gerber files and verification reports may correspond to an earlier archived Rev A board revision.

If the editable PCB has been modified, including silkscreen changes, regenerate the Gerber and drill files and rerun ERC and DRC before manufacturing.

Verify that the fabrication outputs match the exact PCB revision intended for manufacture.

The separate visualization PCB and simplified 3D models must not be used as manufacturing references.

No physical fabrication, certification, hardware performance, or experimentally measured output ratings are claimed.

## 14. Future Improvements

- Physical PCB fabrication and component assembly.
- Voltage and current sensor calibration.
- Electronic fuse protection testing.
- Output regulation and thermal testing.
- LoRa wireless communication verification.
- Signal strength and communication range measurement.
- OLED display integration.
- Python-based laptop monitoring dashboard.
- Telemetry data logging.
- Improved firmware error handling.
- Authenticated wireless telemetry.
- Dedicated receiver PCB development.

## 15. Reference Datasheets

- Texas Instruments TPS2596 Electronic Fuse:
  https://www.ti.com/lit/ds/symlink/tps2596.pdf

- Texas Instruments INA226 Power Monitor:
  https://www.ti.com/lit/ds/symlink/ina226.pdf

- TRACO Power TSR 2 DC/DC Converter:
  https://www.tracopower.com/sites/default/files/products/datasheets/tsr2_datasheet.pdf

- HopeRF RFM95W/96W/98W LoRa Module:
  https://www.hoperf.com/uploads/RFM96W-V2.0_1695351477.pdf

- Espressif ESP32-WROOM-32E:
  https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32e_esp32-wroom-32ue_datasheet_en.pdf

## 16. Design Acknowledgment

The original CAD design was created with AI assistance.

Vara Naga Raviteja inspected the schematic and PCB layout, reviewed the manufacturing files, compiled the firmware, and documented the project development workflow.

KiCad stock footprint derivatives, including the edge-specific ESP32 footprint with relocated silkscreen pin-one marker, are included for use in this project.

Project-specific 3D preview models are simplified representations and are not manufacturer-certified mechanical models.

## 17. Project Status

**CAD Verified | Firmware Compilation Verified | Physical Prototype Pending**

This project is intended for educational engineering and portfolio development. It is not a certified or production-qualified electrical product.

---

[Return to Main Project README](../README.md)

**LoRa Smart EPS — Vara Naga Raviteja**
