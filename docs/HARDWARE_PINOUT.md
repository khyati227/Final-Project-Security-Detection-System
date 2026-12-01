
# Hardware Pinout and Wiring

## 1. Hardware Components

| Component | Quantity |
|-----------|----------|
| ESP32 Development Board | 1 |
| SPDT Slide Switch | 6 |
| Apply Push Button | 1 |
| 4x4 Matrix Keypad | 1 |
| 16x2 I2C LCD | 1 |
| Red LED | 1 |
| Green LED | 1 |
| Buzzer | 1 |
| 220 Ohm Resistor | 2 |
| 10k Ohm Resistor | 4 |

## 2. GPIO Assignments

### Inventory Sensors

| Slot | Bit | GPIO |
|------|-----|------|
| Slot 1 | MSB | 12 |
| Slot 1 | LSB | 15 |
| Slot 2 | MSB | 18 |
| Slot 2 | LSB | 19 |
| Slot 3 | MSB | 32 |
| Slot 3 | LSB | 33 |

### Apply Button

| Component | GPIO |
|-----------|------|
| Apply Button | 5 |

### Keypad

| Connection | GPIO |
|------------|------|
| Row 1 | 13 |
| Row 2 | 14 |
| Row 3 | 25 |
| Row 4 | 26 |
| Column 1 | 34 |
| Column 2 | 35 |
| Column 3 | 36 (VP) |
| Column 4 | 39 (VN) |

### LCD

| Connection | ESP32 |
|------------|-------|
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| VCC | VIN |
| GND | GND |

### Alarm Outputs

| Component | GPIO |
|-----------|------|
| Red LED | 23 |
| Green LED | 27 |
| Buzzer | 4 |

## 3. Sensor Wiring and Encoding

Each SPDT slide switch is connected as follows:

| Terminal | Connection |
|----------|------------|
| Pin 1 | GND |
| Pin 2 | Assigned GPIO |
| Pin 3 | 3.3V |

Each inventory slot uses two switches.

| Bit 1 | Bit 0 | Item |
|-------|-------|------|
| 0 | 0 | Empty |
| 0 | 1 | Handbag |
| 1 | 0 | Watch |
| 1 | 1 | Jewelry |

Item ID calculation:

    item_id = (bit1 << 1) | bit0;

Expected secure inventory:

| Slot | Encoding | Item |
|------|----------|------|
| 1 | 01 | Handbag |
| 2 | 10 | Watch |
| 3 | 11 | Jewelry |

## 4. Apply Button

- GPIO 5.
- Internal pull-up resistor.
- Active LOW.
- Debounce interval: 50 ms.

The button commits all six sensor readings together.

Intermediate switch changes are ignored until Apply is pressed.

## 5. Keypad Configuration

- Four open-drain row outputs.
- Four column inputs.
- Active-low matrix scanning.
- External 10k Ohm pull-up resistors connected to 3.3V.
- Debounce interval: 50 ms.

GPIO 34, 35, 36, and 39 are input-only pins without internal pull-up resistors.

Keypad layout:

    1   2   3   A
    4   5   6   B
    7   8   9   C
    *   0   #   D

## 6. LCD Configuration

| Parameter | Value |
|-----------|-------|
| Display size | 16x2 |
| Protocol | I2C |
| Address | 0x27 |
| Frequency | 100 kHz |
| Message interval | 2000 ms |

The display module controls LCD hardware.

The central state machine determines the displayed messages.

## 7. LED and Buzzer Configuration

### LEDs

- Active HIGH.
- 220 Ohm series resistor for each LED.
- Red LED indicates latched security alerts.
- Green LED indicates secure inventory with no remaining alerts.

### Buzzer

- GPIO 4.
- LEDC PWM control.
- Frequency: 2000 Hz.
- PWM resolution: 10 bits.
- Active duty: 512.
- Inactive duty: 0.

The buzzer activates when an unacknowledged security alert exists.

## 8. Hardware Ownership

| Hardware | Responsible Module |
|----------|--------------------|
| Slide switches | sensors.c |
| Apply button | sensors.c |
| Keypad | keypad.c |
| LCD | display.c |
| LEDs and buzzer | alarm.c |

All GPIO assignments and hardware constants are defined in main/config.h.

## 9. Simulation Files

- diagram.json: Virtual circuit and wiring.
- wokwi.toml: Firmware and simulation configuration.
- tests/hardware_test.c: Initial hardware reference implementation.

The hardware reference file is not included in the final firmware compilation.

## 10. Hardware Limitations

- The circuit has been tested in Wokwi only.
- GPIO 5, 12, and 15 are ESP32 strapping pins and require reassessment before physical implementation.
- Physical LCD voltage compatibility and I2C pull-up levels must be verified.
- Slide switches simulate item categories rather than unique physical objects.
- Apply is a simulation-specific control.
