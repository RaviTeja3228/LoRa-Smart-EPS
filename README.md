# LoRa Smart EPS — Electrical Power Distribution and Monitoring PCB

**Rev A | 4-Layer PCB | KiCad 10 | ESP32 | LoRa**

![LoRa Smart EPS 3D View](Preview/Smart_EPS_3D_Front.png)

*Illustrative KiCad 3D render with simplified local component models. This is not a photograph of manufactured hardware.*

## Project Overview

LoRa Smart EPS is a low-voltage electrical power distribution and monitoring PCB designed to provide three nominal DC output rails with hardware protection, voltage and current sensing, and ESP32-based LoRa telemetry.

This educational portfolio project combines PCB design, power electronics, embedded systems, and wireless communication.

**Portfolio project by Vara Naga Raviteja**, B.Tech Electrical and Electronics Engineering.

The original CAD design was created with AI assistance. Ravi Teja inspected the project in KiCad, verified the manufacturing files, compiled the firmware, and documented the development workflow.

## Project Status

| Development Stage | Status |
|---|---|
| Schematic Design | Completed |
| Footprint Assignment | Completed |
| Four-Layer PCB Layout | Completed |
| Archived Rev A ERC Verification | Passed |
| Archived Rev A DRC Verification | Passed |
| 3D Visualization | Completed |
| Gerber and Drill Generation | Completed |
| Firmware Compilation | Passed |
| Physical PCB Fabrication | Pending |
| Hardware Testing | Pending |
| LoRa Wireless Testing | Pending |

## Project Objectives

- Distribute power across three nominal DC output rails.
- Provide electronic fuse protection for each output.
- Monitor voltage, current, and calculated power.
- Monitor PCB temperature using an NTC thermistor.
- Collect electrical measurements using an ESP32.
- Support planned remote monitoring through LoRa communication.
- Develop a four-layer PCB as an educational engineering prototype.

## System Architecture

```text
Regulated Isolated 12 V DC Input
              |
    Fuse / Reverse-Polarity Protection
              |
              +-- Protected Pass-Through
              |       +-- eFuse + INA226 --> Nominal 12 V
              |
              +-- 5 V Buck Converter
              |       +-- eFuse + INA226 --> Nominal 5 V
              |
              +-- 3.3 V Buck Converter
              |       +-- eFuse + INA226 --> Nominal 3.3 V
              |
              +-- Always-On 3.3 V Supply
                      |
                    ESP32
                      |
             +--------+--------+
             |        |        |
           INA226    NTC      LoRa
           Sensors   Sensor   Module
                                |
                        Remote Receiver
```

## Technical Specifications

The following values are design targets and have not been experimentally validated.

| Parameter | Specification |
|---|---|
| J1 Input | Regulated isolated 12 V DC, 3 A supply rating |
| J2 Output | Nominal 12 V, 1 A target |
| J3 Output | Nominal 5 V, 1.5 A target |
| J4 Output | Nominal 3.3 V, 0.8 A target |
| Microcontroller | ESP32-WROOM-32E |
| LoRa Module | RFM95W-868S2 |
| Current and Voltage Monitoring | 3 × INA226 |
| Electronic Fuse Protection | 3 × TPS259620 |
| Temperature Monitoring | NTC Thermistor |
| Communication Interfaces | SPI, I2C, UART |
| Antenna Interface | U.FL |
| PCB Layers | 4 Copper Layers |
| PCB Dimensions | Approximately 131 × 97 mm bounding rectangle |
| Electrical Components | 70 |
| Mounting Holes | 4 |
| Design Software | KiCad 10 |

**Note:** The nominal 12 V channel is a protected pass-through and not a regulated 12 V output. Voltage drops occur across the protection and sensing components. All output rails share a common ground.

See [Detailed Design Notes](Documentation/Design_Notes.md) for connector pinouts, design assumptions, safety limitations, and reference datasheets.

## PCB Layer Configuration

| Layer | Function |
|---|---|
| F.Cu | Front copper routing and power distribution |
| In1.Cu | Ground reference plane |
| In2.Cu | Additional internal routing |
| B.Cu | Bottom copper routing and ground |

## Schematic Design

![Schematic Design](Screenshots/01_Schematic.png)

## PCB Layout

![PCB Layout](Screenshots/02_PCB_Layout_Filled_Zones.png)

## Ground Plane Inspection

![Ground Plane Inspection](Screenshots/03_Ground_Zone_Inspection.png)

## 3D Visualization

### Front View

![PCB Front View](Screenshots/04_3D_Front.png)

### Back View

![PCB Back View](Screenshots/05_3D_Back.png)

### Angled View

![PCB Angled View](Screenshots/06_3D_Angled.png)

## Electrical and Design Rule Verification

The archived Rev A design was checked using KiCad 10.0.8.

| Verification Test | Result |
|---|---:|
| ERC Errors | 0 |
| ERC Warnings | 0 |
| DRC Violations | 0 |
| Unconnected Items After Zone Refill | 0 |
| Schematic-to-PCB Parity Issues | 0 |

These automated checks verify compliance with the configured design rules. They do not establish functional performance, electrical safety, RF performance, or manufacturing qualification.

Standard ignored checks are documented in the verification reports.

### Verification Reports and Documentation

- [Electrical Rules Check Report](Documentation/ERC_Report.txt)
- [Design Rules Check Report](Documentation/DRC_Report.txt)
- [Schematic PDF](Documentation/Schematic.pdf)
- [PCB Layers PDF](Documentation/PCB_Layers.pdf)
- [Bill of Materials](Documentation/BOM.csv)
- [Schematic Netlist](Documentation/Schematic.net)
- [Detailed Design Notes](Documentation/Design_Notes.md)

## Fabrication Files

The Fabrication folder includes:

- Front and bottom copper Gerber files
- Two internal copper layer Gerber files
- Front and back solder mask files
- Front and back silkscreen files
- Front and back solder paste files
- PCB outline file
- Plated through-hole drill file
- Non-plated through-hole drill file
- Gerber job file
- Drill report

[View Fabrication Files](Fabrication/)

![Gerber Viewer Inspection](Screenshots/07_Gerber_Viewer.png)

The screenshot records an earlier inspection session. Fabrication outputs must be regenerated and verified whenever the editable PCB is modified.

## Firmware

The firmware folder contains separate transmitter and receiver sketches.

### Transmitter

The transmitter sketch supports collection and reporting of:

- Output rail voltage
- Output rail current
- Calculated electrical power
- Board temperature
- Electronic fuse fault status

The telemetry is available through the serial interface. LoRa transmission is disabled by default until appropriate RF settings and hardware have been verified.

[View Transmitter Firmware](Firmware/Transmitter/Transmitter.ino)

### Receiver

The receiver sketch is designed to receive LoRa telemetry and display received data, RSSI, and SNR through the serial monitor.

A separate compatible ESP32 and LoRa receiver assembly is required.

[View Receiver Firmware](Firmware/Receiver/Receiver.ino)

## Firmware Compilation Verification

Both transmitter and receiver sketches have been successfully compiled using Arduino IDE.

### Development Environment

| Parameter | Configuration |
|---|---|
| Arduino IDE | 2.3.10 |
| Board | ESP32 Dev Module |
| ESP32 Arduino Core | 3.2.0 |
| LoRa Library | Version 0.8.0 by Sandeep Mistry |
| Programming Language | Embedded C/C++ |

### Compilation Results

| Parameter | Transmitter | Receiver |
|---|---:|---:|
| Program Storage | 333650 bytes (25%) | 302090 bytes (23%) |
| Global Variable Memory | 22124 bytes (6%) | 20644 bytes (6%) |
| Compilation Errors | 0 | 0 |
| Compilation Status | PASSED | PASSED |

### Transmitter Compilation

![Transmitter Compilation](Screenshots/09_Transmitter_Compilation.png)

### Receiver Compilation

![Receiver Compilation](Screenshots/10_Receiver_Compilation.png)

**Validation Status:** Both sketches are compilation-verified. Firmware execution, physical hardware operation, and wireless communication testing are pending.

## Repository Structure

```text
LoRa-Smart-EPS/
├── 06_LoRa_Smart_EPS.kicad_pro
├── 06_LoRa_Smart_EPS.kicad_sch
├── 06_LoRa_Smart_EPS.kicad_pcb
├── SmartEPS.kicad_sym
├── SmartEPS.pretty/
├── sym-lib-table
├── fp-lib-table
├── Documentation/
├── Fabrication/
├── Firmware/
│   ├── Transmitter/
│   ├── Receiver/
│   └── README.md
├── Preview/
├── Screenshots/
├── .gitignore
└── README.md
```

## How to Open the Project

1. Download or clone the entire repository.
2. Keep the KiCad project files and custom libraries together.
3. Open `06_LoRa_Smart_EPS.kicad_pro` using KiCad 10.
4. Open the schematic editor and run ERC.
5. Open the PCB editor and press `B` to refill copper zones.
6. Run DRC with schematic parity verification enabled.
7. Press `Alt+3` to open the 3D Viewer.

If standard KiCad 3D models are unavailable, the Preview folder provides a separate visualization PCB with simplified component models. Do not use this preview PCB for fabrication.

## Development Screenshots

The repository contains ten development and verification screenshots.

[View All Screenshots](Screenshots/)

[Read Screenshot Documentation](Screenshots/README.md)

Some screenshots show earlier working revisions and do not necessarily represent the final editable PCB.

## Applications

Potential applications of a validated version include:

- Embedded system power distribution
- Remote DC power monitoring
- Laboratory power monitoring
- Industrial IoT research prototypes
- Wireless electrical telemetry
- Educational power electronics experiments

## Future Improvements

- Physical prototype fabrication and assembly
- Voltage and current sensor calibration
- LoRa communication and range testing
- Python-based monitoring dashboard
- OLED display integration
- Improved firmware error handling
- Telemetry data logging
- Authenticated wireless telemetry
- Thermal and load performance testing
- Dedicated receiver PCB development

## Revision and Hardware Limitations

- Verification reports and fabrication outputs may refer to the archived Rev A design. Regenerate and verify them against the latest editable PCB before manufacturing.
- Physical output ratings, thermal performance, RF impedance, and LoRa range have not been experimentally validated.
- Transmitter and receiver firmware compilation has been verified, but hardware execution and wireless communication testing are pending.
- RF transmission is disabled by default.
- Remote output switching and authenticated communication are not currently implemented.
- Use only an appropriate regulated and isolated low-voltage DC supply. Do not connect this PCB directly to AC mains or electrical distribution lines.
- This project is an educational engineering prototype, not a certified or production-ready product.

## Author

**Vara Naga Raviteja**

B.Tech — Electrical and Electronics Engineering

Areas of interest:

- Embedded Systems
- PCB Design
- Power Electronics
- IoT and Wireless Communication
- Electrical Power Monitoring

GitHub: [RaviTeja3228](https://github.com/RaviTeja3228)

## Additional Documentation

- [Detailed Design Notes](Documentation/Design_Notes.md)
- [Firmware Instructions](Firmware/README.md)
- [Fabrication Files](Fabrication/)
- [3D Preview Files](Preview/)
- [Project Screenshots](Screenshots/)

---

**LoRa Smart EPS — An educational project integrating power electronics, embedded systems, PCB design, and wireless telemetry.**