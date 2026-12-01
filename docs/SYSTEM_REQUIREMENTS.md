
# System Requirements

## 1. Project Overview

The Intelligent Asset Security Detection System monitors valuable items using an ESP32 microcontroller programmed in C and simulated in Wokwi.

## 2. Inventory Requirements

| Item ID | Item | Expected Slot |
|---------|------|---------------|
| 1 | Handbag | 1 |
| 2 | Watch | 2 |
| 3 | Jewelry | 3 |

| Encoding | Meaning |
|----------|---------|
| 00 | Empty |
| 01 | Handbag |
| 10 | Watch |
| 11 | Jewelry |

- Each slot uses two switches to represent an item.
- Apply commits all six sensor readings together.
- Intermediate switch changes must not update the inventory.
- All monitored items must be evaluated independently.
- Initial inventory must be validated before indicating secure status.

## 3. Authentication Requirements

- Access PIN: 1234.
- Owner PIN: 123456.
- PIN entry must support masking, backspace, cancellation, and length validation.
- Incorrect or incomplete PINs must be rejected.
- Entered PINs must not be printed to the serial monitor.
- Keypad inputs must be debounced.

## 4. Authorized Removal

- Users must authenticate before selecting an item for removal.
- Authorization applies to one selected item.
- The authorization window lasts 30 seconds.
- Authorization is consumed after successful removal.
- Unused authorization expires automatically.
- Active authorization may be canceled.
- Authorized items remain authorized while outside the system.
- Late authentication must not retroactively authorize a removal.

## 5. Security Monitoring

The system must detect:

- Unauthorized removals.
- Misplaced items.
- Duplicate item identities.
- Multiple simultaneous removals.
- New violations during existing security alerts.

Each item must maintain an independent status and alert record.

Security monitoring must continue during authentication, inventory viewing, and administrative operations.

New security incidents must interrupt pending operations, revoke owner authentication, and cancel remaining authorization.

Unchanged sensor readings must not generate repeated security incidents.

## 6. Alarm Requirements

| Condition | Red LED | Green LED | Buzzer |
|-----------|---------|-----------|--------|
| Waiting for initial inventory | OFF | OFF | OFF |
| All items secure | OFF | ON | OFF |
| Authorized item outside, no alerts | OFF | OFF | OFF |
| Security violation | ON | OFF | ON |
| All alerts acknowledged | ON | OFF | OFF |
| New security violation | ON | OFF | ON |
| All items restored and alerts cleared | OFF | ON | OFF |

Pressing C acknowledges existing alerts without clearing them.

Returning an unauthorized missing item must not automatically clear its latched alert.

## 7. Administrative Requirements

Administrative operations require successful owner authentication.

| Option | Function |
|--------|----------|
| 1 | Reset resolved alerts |
| 2 | Replace a missing item |
| 3 | View access PIN |
| B | Exit |

### Alert Reset

- Only resolved alerts may be cleared.
- Missing, misplaced, and duplicated items must remain flagged.
- Selective resetting of resolved alerts must be supported.

### Item Replacement

- Only unauthorized missing items with latched alerts are eligible.
- The replacement must be placed in its expected slot.
- The replacement identity must not be duplicated.
- A new sensor snapshot and explicit confirmation are required.
- Invalid selections must clear previous pending selections.
- Only the selected item's alert may be cleared.

## 8. LCD Requirements

The LCD must display:

- Startup and secure status.
- Current inventory.
- Masked PIN entry.
- Authentication results.
- Authorization status and expiration.
- Missing, misplaced, and duplicated items.
- Alarm acknowledgment.
- Administrative menus.
- Reset and replacement results.

Messages must fit within 16 characters per line.

Multiple alerts must rotate without blocking security monitoring.

## 9. Software Requirements

- Use modular C source and header files.
- Use shared configuration constants and data structures.
- Maintain separation between hardware and security logic.
- Use a central state machine to coordinate modules.
- Debounce keypad and Apply inputs.
- Use non-blocking application-level timing.
- Track security alerts independently for each item.

## 10. Limitations

- Hardware is simulated using Wokwi.
- Slide switches represent item identification sensors.
- Apply is a simulation-specific control.
- Fixed PINs are intended for demonstration purposes.
- Security records are stored in volatile memory.
- The system is not intended for production deployment.
