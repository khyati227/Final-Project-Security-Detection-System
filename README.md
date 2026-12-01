
# Intelligent Asset Security Detection System

**Team Members:** Reema, Khyati, Noura, Boshra

## Project Overview

The Intelligent Asset Security Detection System is an ESP32-based inventory monitoring system designed to protect valuable items such as handbags, watches, and jewelry.

The system is programmed in C using ESP-IDF in Visual Studio Code and simulated in Wokwi. It detects unauthorized removals, misplaced items, and duplicate item identities, notifying users through an LCD, LEDs, and a buzzer.

## Key Features

- PIN-based authentication
- Inventory monitoring
- Single-item removal authorization
- 30-second authorization window
- Unauthorized removal detection
- Misplaced and duplicate item detection
- Multiple simultaneous security alerts
- LCD inventory and security feedback
- LED and buzzer notifications
- Alarm acknowledgment
- Administrative alert reset
- Lost item replacement

## Technologies Used

- C
- ESP32
- ESP-IDF
- Visual Studio Code
- Wokwi
- Git and GitHub

## Hardware Components

- ESP32 development board
- Six SPDT slide switches
- Apply push button
- 4x4 matrix keypad
- 16x2 I2C LCD
- Red and green LEDs
- Buzzer
- Resistors

## Inventory Configuration

| Binary Value | Item |
|--------------|------|
| 00 | Empty |
| 01 | Handbag |
| 10 | Watch |
| 11 | Jewelry |

The expected inventory is:

| Slot | Item | Encoding |
|------|------|----------|
| 1 | Handbag | 01 |
| 2 | Watch | 10 |
| 3 | Jewelry | 11 |

Press Apply to commit all sensor changes together.

## Keypad Controls

| Key | Function |
|-----|----------|
| A | Request authorized removal |
| B | View inventory, cancel, or exit |
| C | Acknowledge alarms |
| D | Enter owner mode |
| 0-9 | PIN entry and selection |
| * | Backspace or clear selection |
| # | Confirm |

## Demonstration Credentials

- Access PIN: 1234
- Owner PIN: 123456

## System Operation

### Authorized Removal

1. Press A.
2. Enter 1234 and press #.
3. Select an item: 1 for handbag, 2 for watch, or 3 for jewelry.
4. Press #.
5. Remove the selected item and press Apply within 30 seconds.

### Unauthorized Removal

Removing an item without valid authorization activates the red LED and buzzer.

Press C to silence the buzzer. The security alert remains active until resolved and cleared by the owner.

### Administrative Mode

Press D, enter 123456, and press #.

| Option | Function |
|--------|----------|
| 1 | Reset resolved alerts |
| 2 | Replace a missing item |
| 3 | View access PIN |
| B | Exit |

## Project Structure

    main/                 Firmware source and header files
    docs/                 Project documentation
    tests/                Hardware reference implementation
    diagram.json          Wokwi circuit
    wokwi.toml            Simulation configuration
    CMakeLists.txt        ESP-IDF build configuration
    README.md             Project overview

## Setup and Simulation

Install Visual Studio Code, ESP-IDF, Git, and the Wokwi extension.

Clone the repository:

    git clone https://github.com/khyati227/Final-Project-Security-Detection-System.git

Build the firmware:

    idf.py set-target esp32
    idf.py build

Open the VS Code Command Palette and select Wokwi: Start Simulator.

Set the inventory switches to 01, 10, and 11, then press Apply.

## Documentation

- [System Requirements](docs/SYSTEM_REQUIREMENTS.md)
- [Hardware Pinout](docs/HARDWARE_PINOUT.md)
- [Module Interfaces](docs/MODULE_INTERFACES.md)
- [Team Responsibilities](docs/TEAM_TASKS.md)
- [Test Plan and Results](docs/TEST_PLAN.md)

## Limitations

- The system uses simulated sensors and fixed demonstration PINs.
- Item identities represent categories rather than unique physical objects.
- Inventory and security records are not retained across power cycles.
- Physical hardware has not been tested.

## Project Status

All firmware modules have been implemented, integrated, and tested successfully in Wokwi.
