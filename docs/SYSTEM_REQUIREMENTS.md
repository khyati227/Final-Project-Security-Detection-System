
# Intelligent Asset Security Detection System

## 1. Project Overview

The Intelligent Asset Security Detection System is an ESP32-based embedded system designed to monitor valuable items, detect unauthorized removals, identify misplaced items, and notify users of security violations.

The system is developed in C using ESP-IDF and simulated using Wokwi.

## 2. Monitored Items

| Item ID | Item | Expected Slot |
|---------|------|---------------|
| 1 | Handbag | Slot 1 |
| 2 | Watch | Slot 2 |
| 3 | Jewelry | Slot 3 |

Each slot uses two switches to simulate item identification.

| Binary Value | Meaning |
|--------------|---------|
| 00 | Empty |
| 01 | Handbag |
| 10 | Watch |
| 11 | Jewelry |

## 3. Sensor Update Mechanism

- The Apply button is a simulation-only control.
- Changing individual switches must not immediately trigger an alarm.
- Pressing Apply commits the readings of all six switches together.
- The system evaluates the complete inventory after each committed update.
- Multiple simultaneous removals must be detected.
- Duplicate item IDs must be detected and flagged.
- The Apply button must be debounced.
- The initial inventory must be validated before the system indicates that all items are secure.

## 4. Keypad Controls

| Key | Function |
|-----|----------|
| A | Request authorized removal |
| B | View inventory or cancel current operation |
| C | Acknowledge security alerts |
| D | Enter owner/admin mode |
| 0-9 | PIN entry and menu selection |
| * | Delete the last entered digit |
| # | Confirm entry or selection |

## 5. Authentication

### Access PIN

- Fixed PIN: 1234
- Length: 4 digits
- Used to authorize item removal.

### Owner PIN

- Fixed PIN: 123456
- Length: 6 digits
- Used to access administrative functions.

### PIN Entry Requirements

- Display an asterisk for every entered digit.
- Pressing * removes the last entered digit.
- Pressing # submits the entered PIN.
- Pressing B cancels the current operation.
- Incorrect PINs must not grant authorization.
- PINs must not be printed to the serial monitor.
- Automatic PIN rotation is not required.

These credentials are intended for demonstration purposes only.

## 6. Authorized Removal

1. User presses A.
2. User enters the access PIN.
3. User presses # to confirm.
4. User selects an item:
   - 1: Handbag
   - 2: Watch
   - 3: Jewelry
5. User presses # to confirm the selection.
6. A 30-second authorization window begins.
7. User removes the selected item.
8. Sensor changes are committed using Apply.

### Authorization Rules

- Authorization applies to only one selected item.
- Authorization is consumed after successful removal.
- Removing a different item triggers an alert.
- Authorization expires after 30 seconds if unused.
- An item removed with valid authorization remains authorized
  while it is outside the system.
- Entering a PIN after an unauthorized removal does not
  retroactively authorize that removal.
- Returned items must be placed in their expected slots.

## 7. Security Violations

The system must detect:

- Unauthorized item removal.
- Items placed in incorrect slots.
- Duplicate item IDs.
- Multiple simultaneous unauthorized removals.

Each item must be tracked independently.

Security monitoring must continue during PIN entry,
inventory viewing, and administrative operations.

## 8. Alarm Behavior

| Condition | Red LED | Green LED | Buzzer |
|-----------|---------|-----------|--------|
| All items secure | OFF | ON | OFF |
| Authorized item outside | OFF | OFF | OFF |
| Unauthorized removal | ON | OFF | ON |
| Misplaced item | ON | OFF | ON |
| Duplicate item | ON | OFF | ON |
| Alert acknowledged | ON | OFF | OFF |
| New security violation | ON | OFF | ON |
| All items restored and alerts reset | OFF | ON | OFF |

When multiple conditions exist, active security alerts
take priority over authorized removal and secure states.

## 9. Alarm Acknowledgment

Pressing C acknowledges existing security alerts.

- The buzzer is silenced.
- The red LED remains active.
- Existing alerts remain recorded.
- Missing and misplaced items remain flagged.
- A new security violation reactivates the buzzer.

Acknowledgment must not clear unresolved alerts.

## 10. Administrative Mode

The owner enters administrative mode by pressing D
and providing the correct owner PIN.

| Option | Function |
|--------|----------|
| 1 | Reset resolved alerts |
| 2 | Replace a lost item |
| 3 | View the current access PIN |
| B | Exit administrative mode |

### Reset Resolved Alerts

- Only resolved alerts may be cleared.
- Missing, misplaced, or duplicated items must remain flagged.
- Other unresolved alerts must not be affected.
- The green LED activates only when all items are secure
  and no alerts remain.

### Replace Lost Item

1. Authenticate using the owner PIN.
2. Select the replacement option.
3. Select the missing item.
4. Place the replacement in its expected slot.
5. Press Apply to commit the sensor readings.
6. Press # to confirm the replacement.

The system must verify that the replacement is in the
correct slot and that its item ID is not duplicated.

Only the selected item's resolved alert may be cleared.

Other items must remain monitored throughout the process.

## 11. LCD Requirements

The 16x2 LCD must provide feedback for:

- System startup.
- Secure system status.
- Inventory status.
- Masked PIN entry.
- Incorrect PIN.
- Successful authentication.
- Item selection.
- Authorized removal.
- Authorization expiration.
- Unauthorized removal.
- Misplaced items.
- Duplicate items.
- Alarm acknowledgment.
- Administrative menu.
- Replacement confirmation.
- Alert reset results.

When multiple alerts exist, the LCD should rotate
between messages without blocking system operation.

## 12. Software Requirements

- Use modular C source and header files.
- Use shared definitions from config.h and types.h.
- Follow the agreed module interfaces.
- Avoid conflicting GPIO assignments.
- Use non-blocking timing wherever possible.
- Debounce keypad and Apply button inputs.
- Track each item's security status independently.
- Continue monitoring sensors during user interactions.
- Maintain separation between hardware control,
  inventory tracking, authentication, and system logic.

## 13. Simulation Limitations

- Switches simulate item identification sensors.
- The Apply button simulates an atomic inventory update.
- Item IDs represent categories rather than unique
  physical objects.
- Replacement identity relies on owner confirmation.
- Fixed PINs are used for demonstration purposes.
- The system is designed for Wokwi simulation and is
  not a production-ready security product.
