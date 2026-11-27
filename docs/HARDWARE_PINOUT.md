
# Hardware Pinout and Wiring

## 1. Hardware Components

| Component | Quantity |
|-----------|----------|
| ESP32 Development Board | 1 |
| SPDT Slide Switch | 6 |
| Push Button (Apply) | 1 |
| 4x4 Matrix Keypad | 1 |
| 16x2 I2C LCD | 1 |
| Red LED | 1 |
| Green LED | 1 |
| Buzzer | 1 |
| 220 Ohm Resistor | 2 |
| 10k Ohm Resistor | 4 |

## 2. GPIO Assignments

### Item Identification Sensors

| Slot | Sensor | GPIO |
|------|--------|------|
| Slot 1 | Bit 1 (MSB) | 12 |
| Slot 1 | Bit 0 (LSB) | 15 |
| Slot 2 | Bit 1 (MSB) | 18 |
| Slot 2 | Bit 0 (LSB) | 19 |
| Slot 3 | Bit 1 (MSB) | 32 |
| Slot 3 | Bit 0 (LSB) | 33 |

### Apply Button

| Component | GPIO |
|-----------|------|
| Apply Button | 5 |

### Keypad

| Keypad Connection | GPIO |
|-------------------|------|
| Row 1 | 13 |
| Row 2 | 14 |
| Row 3 | 25 |
| Row 4 | 26 |
| Column 1 | 34 |
| Column 2 | 35 |
| Column 3 | 36 (VP) |
| Column 4 | 39 (VN) |

### LCD

| LCD Connection | ESP32 Connection |
|----------------|------------------|
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| VCC | VIN |
| GND | GND |

- LCD size: 16 columns x 2 rows
- I2C address: 0x27
- I2C frequency: 100 kHz

### Alarm Outputs

| Component | GPIO |
|-----------|------|
| Red LED | 23 |
| Green LED | 27 |
| Buzzer | 4 |

- LED series resistors: 220 Ohms
- Buzzer PWM frequency: 2000 Hz

## 3. Sensor Wiring

Each slot contains two SPDT slide switches.

Each switch is connected as follows:

| Switch Terminal | Connection |
|-----------------|------------|
| Pin 1 | GND |
| Pin 2 | Assigned GPIO |
| Pin 3 | 3.3V |

The GPIO reads either a logic LOW or a logic HIGH
depending on the switch position.

## 4. Sensor Encoding

Each slot represents a two-bit item ID.

| Bit 1 | Bit 0 | Decimal ID | Item |
|-------|-------|------------|------|
| 0 | 0 | 0 | Empty |
| 0 | 1 | 1 | Handbag |
| 1 | 0 | 2 | Watch |
| 1 | 1 | 3 | Jewelry |

The item ID can be calculated using:

    item_id = (bit1 << 1) | bit0;

### Expected Secure Inventory

| Slot | Bit 1 | Bit 0 | Expected Item |
|------|-------|-------|---------------|
| 1 | 0 | 1 | Handbag |
| 2 | 1 | 0 | Watch |
| 3 | 1 | 1 | Jewelry |

Physical slots are numbered 1 through 3.

Software array indices are numbered 0 through 2.

## 5. Apply Button

The Apply button is a simulation-only input used
to commit sensor changes.

- GPIO: 5
- Input mode: Internal pull-up
- Released state: HIGH
- Pressed state: LOW
- Debounce interval: 50 ms

All six sensor inputs must be read together when
a valid button press is detected.

Holding the button must not repeatedly generate
new snapshot events.

Changing switches without pressing Apply must not
change the committed inventory.

## 6. Keypad Configuration

The keypad uses matrix scanning.

- Four row outputs.
- Four column inputs.
- Open-drain row outputs.
- Active-low scanning.
- External 10k Ohm pull-up resistors on all columns.
- Debounce interval: 50 ms.

GPIO 34, 35, 36 and 39 are input-only pins and
do not provide internal pull-up resistors.

The external pull-up resistors must remain connected.

### Keypad Layout

    1   2   3   A
    4   5   6   B
    7   8   9   C
    *   0   #   D

A held key must not repeatedly generate key events.

## 7. LCD Configuration

The LCD communicates with the ESP32 using I2C.

- SDA: GPIO 21
- SCL: GPIO 22
- Address: 0x27
- Frequency: 100000 Hz
- Rows: 2
- Columns: 16

Only the display module should directly control
the LCD hardware.

## 8. LED and Buzzer Configuration

### Red LED

- GPIO 23
- Active HIGH
- Indicates latched security alerts.

### Green LED

- GPIO 27
- Active HIGH
- Indicates that all items are secure and
  no unresolved alerts remain.

### Buzzer

- GPIO 4
- Controlled using LEDC PWM.
- Frequency: 2000 Hz.
- Must support turning the sound on and off
  without blocking system execution.

Only the alarm module should directly control
the LEDs and buzzer.

## 9. Hardware Ownership

| Hardware | Responsible Module |
|----------|--------------------|
| Slide Switches | sensors.c |
| Apply Button | sensors.c |
| Matrix Keypad | keypad.c |
| LCD | display.c |
| Red LED | alarm.c |
| Green LED | alarm.c |
| Buzzer | alarm.c |

Other modules must interact with these components
through the agreed module interfaces.

## 10. Shared Configuration

All GPIO assignments and hardware constants
must be obtained from main/config.h.

Do not independently redefine GPIO assignments
inside individual source files.

Any proposed hardware changes must be discussed
with the team lead before implementation.

## 11. Hardware Reference Code

The previously tested hardware implementation
is available at:

    tests/hardware_test.c

Team members may reuse relevant portions of this
code when implementing their assigned modules.

This reference file is not part of the main
firmware compilation.

## 12. Wokwi Simulation

The shared simulation files are:

    diagram.json
    wokwi.toml

All team members must use the same circuit
configuration when developing and testing.

## 13. Hardware Limitations

The current circuit is designed and tested
for Wokwi simulation.

GPIO 5, 12 and 15 are ESP32 strapping pins.
Their suitability must be reassessed before
implementing the circuit on physical hardware.

Physical LCD voltage levels and I2C pull-ups
must also be verified before physical deployment.

The simulated switches represent item categories,
not actual physical identification sensors.
