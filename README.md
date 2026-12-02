
<h1 align="center">RFID-Based Access Control System</h1>

<p align="center">
  Embedded Systems, RFID Authentication and Automatic Barrier Control
</p>

<p align="center">
  <img src="https://img.shields.io/badge/ATmega16A-AVR-E7352C?style=flat-square">
  <img src="https://img.shields.io/badge/RFID-MFRC522-007ACC?style=flat-square">
  <img src="https://img.shields.io/badge/C%2B%2B-Programming-00599C?style=flat-square">
  <img src="https://img.shields.io/badge/Altium_Designer-PCB-A5915F?style=flat-square">
  <img src="https://img.shields.io/badge/HCMUT-Academic_Project-0055A4?style=flat-square">
</p>

## Overview

An RFID-based access control prototype designed using an ATmega16A microcontroller for automatic barrier operation.

The system integrates RFID card identification, servo motor control, LCD visualization, buzzer notification, and UART communication.

The project covers embedded programming, peripheral communication, circuit schematic design, PCB development, and hardware prototyping.

## Key Features

- RFID card identification using MFRC522
- SPI-based RFID communication
- Automatic barrier opening and closing
- PWM-based servo motor control
- I2C LCD status display
- Buzzer notification
- UART-based card UID transmission
- Custom schematic and PCB design
- Compact and low-cost hardware prototype

## System Architecture

![System Architecture](assets/images/system-architecture.jpg)

## Hardware Design

### Schematic

![Schematic](assets/images/schematic.jpg)

### PCB Layout

![PCB Layout](assets/images/pcb-layout.jpg)

## Implementation Results

<p align="center">
  <img src="assets/images/result.jpg" width="650">
</p>

## Hardware Components

| Component | Purpose |
| :--- | :--- |
| ATmega16A | Embedded processing and system control |
| MFRC522 | RFID card identification |
| Servo Motor | Automatic barrier operation |
| I2C LCD | User interface and status messages |
| Buzzer | Audible notification |
| Custom PCB | Hardware integration |

## Communication Interfaces

| Interface | Application |
| :--- | :--- |
| SPI | RFID reader communication |
| I2C | LCD communication |
| UART | Card UID transmission |
| PWM | Servo motor control |
| GPIO | Buzzer control |

## System Operation

1. Wait for an RFID card.
2. Read the card UID through the MFRC522 module.
3. Process the card identification.
4. Activate the buzzer and display the corresponding status.
5. Open the barrier for an accepted card.
6. Close the barrier automatically after the configured interval.
7. Return to the card scanning state.

## Design Requirements

| Parameter | Design Target |
| :--- | :--- |
| Card reading time | ≤ 1 second |
| LCD response time | ≤ 1 second |
| Power input | 9–12 V |
| Barrier opening angle | 90° |
| Barrier opening duration | 10 seconds |
| Card scanning endurance | More than 10,000 scans |
| Hardware cost | Below 400,000 VND |
| System weight | Below 500 g |

These specifications represent the original project requirements and intended operating parameters.

## Results and Evaluation

The original prototype documentation reports successful RFID card reading and automatic barrier operation during testing.

Servo control instability associated with PWM signal noise was identified as a hardware limitation.

Proposed improvements:

- Optimize PCB routing and grounding.
- Improve power supply stability.
- Add decoupling capacitors.
- Improve servo control signal integrity.
- Validate long-term operating reliability.

## Security Limitations

This project is an academic access control prototype.

UID-based identification alone does not provide cryptographic authentication or reliable protection against card cloning.

Further security improvements are required before real-world deployment.

## Tools

| Technology | Purpose |
| :--- | :--- |
| AVR ATmega16A | Embedded control |
| C / C++ | Firmware development |
| Altium Designer | Schematic and PCB design |
| SPI / I2C / UART | Peripheral communication |
| PWM | Servo motor control |

## Project Files

- `src/` — Source code
- `hardware/` — Schematic and PCB design
- `hardware/templates/` — Altium schematic templates
- `docs/` — System requirements
- `assets/images/` — Hardware design and implementation results

## Contributors

- Nguyễn Minh Thành
- Nguyễn Duy Đông
- Lê Thanh Sơn

---

<p align="center">
  Ho Chi Minh City University of Technology (HCMUT)
</p>
