
# Team Responsibilities and Development Tasks

## 1. Team Structure

| Member | Responsibility |
|--------|----------------|
| Khyati (Team Lead) | System state machine and integration |
| Bushra | Sensors, keypad and authentication |
| Reema | Inventory and item tracking |
| Noura | LCD display and alarm outputs |

## 2. Shared Development Resources

All team members must review:

- docs/SYSTEM_REQUIREMENTS.md
- docs/HARDWARE_PINOUT.md
- docs/MODULE_INTERFACES.md
- docs/TEST_PLAN.md
- main/config.h
- main/types.h
- tests/hardware_test.c

The hardware reference contains previously tested
sensor, keypad, LCD, LED and buzzer implementations.

Reuse relevant portions rather than rewriting
hardware drivers from scratch.

---

## 3. Bushra - Input and Security Modules

### Assigned Files

- main/sensors.c
- main/sensors.h
- main/keypad.c
- main/keypad.h
- main/security.c
- main/security.h

### Task 1: Sensor Implementation

- Initialize all six sensor GPIO inputs.
- Initialize the Apply button.
- Implement button debouncing.
- Read and decode the three item slots.
- Generate a SensorSnapshot on a valid Apply event.
- Prevent repeated events while Apply is held.
- Coordinate initial snapshot handling with the team lead.

### Task 2: Keypad Implementation

- Initialize keypad GPIO pins.
- Implement matrix scanning.
- Implement key debouncing.
- Detect all 16 keypad characters.
- Prevent repeated events when a key is held.
- Return key events through keypad_poll().

### Task 3: PIN Entry Implementation

- Support four-digit access PIN entry.
- Support six-digit owner PIN entry.
- Implement digit insertion.
- Implement backspace.
- Implement PIN clearing.
- Implement PIN length validation.
- Generate masked PIN strings.
- Ensure PIN strings are null-terminated.

### Task 4: Authentication and Authorization

- Implement access PIN verification (1234).
- Implement owner PIN verification (123456).
- Implement single-item authorization.
- Implement authorization expiration checking.
- Implement authorization clearing.
- Leave security_update() empty if unnecessary.
- Do not implement automatic PIN rotation.

### Completion Criteria

- [ ] All sensor encodings are decoded correctly.
- [ ] Apply generates exactly one snapshot per press.
- [ ] All 16 keypad keys work.
- [ ] Holding a key does not generate repeated events.
- [ ] PIN masking works correctly.
- [ ] Backspace removes exactly one digit.
- [ ] Incorrect PINs are rejected.
- [ ] Correct PINs are accepted.
- [ ] Authorization applies to only one item.
- [ ] Authorization expires after 30 seconds.
- [ ] Project builds successfully.

---

## 4. Reema - Inventory and Item Tracking

### Assigned Files

- main/inventory.c
- main/inventory.h
- main/item_tracking.c
- main/item_tracking.h

### Task 1: Inventory Management

- Store committed sensor snapshots.
- Implement slot lookup.
- Implement item lookup.
- Implement item counting.
- Implement expected slot mapping.
- Implement duplicate detection.
- Implement correct inventory validation.
- Implement readable item names.

### Task 2: Item Status Tracking

Maintain one ItemRecord for each monitored item.

Support the following statuses:

- ITEM_SECURE
- ITEM_AUTHORIZED_OUT
- ITEM_UNAUTHORIZED_OUT
- ITEM_MISPLACED
- ITEM_DUPLICATE

Evaluate every monitored item after each
committed sensor update.

### Task 3: Authorization Handling

- Check whether a missing item was authorized.
- Consume authorization after successful removal.
- Preserve authorized-out status until return.
- Detect removal of an unauthorized item.
- Prevent retroactive authorization.

### Task 4: Alert Management

- Maintain independent alert flags for each item.
- Detect multiple simultaneous violations.
- Implement alert acknowledgment.
- Preserve unresolved alerts.
- Detect new violations after acknowledgment.
- Reset only resolved alerts.
- Validate replacement items.
- Clear only the selected replacement item's alert.

### Completion Criteria

- [ ] Correct inventory is recognized.
- [ ] Missing items are detected.
- [ ] Misplaced items are detected.
- [ ] Duplicate item IDs are detected.
- [ ] Multiple simultaneous removals are detected.
- [ ] Authorized removals do not trigger alerts.
- [ ] Authorized-out status survives timeout expiration.
- [ ] Wrong-item removals trigger alerts.
- [ ] Acknowledgment preserves alert records.
- [ ] New violations reactivate alert notifications.
- [ ] Unresolved alerts cannot be reset.
- [ ] Valid replacements resolve only the selected alert.
- [ ] Project builds successfully.

---

## 5. Noura - Display and Alarm Modules

### Assigned Files

- main/display.c
- main/display.h
- main/alarm.c
- main/alarm.h

### Task 1: LCD Hardware Implementation

- Initialize I2C communication.
- Initialize the 16x2 LCD.
- Implement LCD clearing.
- Implement text positioning.
- Implement two-line message display.
- Ensure each line fits within 16 characters.
- Prevent unnecessary LCD flickering.

### Task 2: LCD Message Implementation

Support messages for:

- Startup
- Secure system status
- Inventory
- Access PIN entry
- Owner PIN entry
- Incorrect PIN
- Authentication success
- Item selection
- Authorized removal
- Authorization expiration
- Unauthorized removal
- Misplaced items
- Duplicate items
- Alarm acknowledgment
- Administrative menu
- Replacement confirmation
- Alert reset results

Use display_show_message() for general messages
that do not have dedicated display functions.

PIN entry must display masked characters only.

The current access PIN may be displayed only
when requested through authenticated admin mode.

### Task 3: LED Control

- Initialize red LED GPIO.
- Initialize green LED GPIO.
- Implement independent LED control.
- Initialize both LEDs to OFF.

### Task 4: Buzzer Control

- Initialize LEDC PWM.
- Configure the buzzer frequency to 2000 Hz.
- Implement buzzer activation.
- Implement buzzer deactivation.
- Avoid blocking delays.

### Task 5: Combined Alarm Output

- Implement alarm_set_output().
- Apply all requested LED and buzzer states.
- Implement alarm_all_off().
- Do not independently determine security violations.

### Completion Criteria

- [ ] LCD initializes successfully.
- [ ] Both LCD lines display correctly.
- [ ] Inventory messages fit within the display.
- [ ] Masked PIN entry displays correctly.
- [ ] All required status messages can be displayed.
- [ ] LCD does not unnecessarily flicker.
- [ ] Red LED can be controlled independently.
- [ ] Green LED can be controlled independently.
- [ ] Buzzer starts and stops correctly.
- [ ] Alarm outputs match the supplied AlarmOutput.
- [ ] Project builds successfully.

---

## 6. Khyati - System State and Integration

### Assigned Files

- main/main.c
- main/system_state.c
- main/system_state.h
- main/config.h
- main/types.h
- main/CMakeLists.txt
- Shared project documentation

### Task 1: Central System Initialization

- Initialize all modules.
- Establish initial system state.
- Validate the initial inventory.
- Prevent premature secure status.
- Initialize authorization and PIN entry structures.

### Task 2: Main System Loop

- Poll keypad events.
- Poll sensor snapshot events.
- Process committed inventory updates.
- Monitor authorization expiration.
- Update alarm outputs.
- Update LCD messages.
- Maintain non-blocking system operation.

### Task 3: User Interaction State Machine

Implement workflows for:

- Idle mode
- Access PIN entry
- Item selection
- Authorized removal
- Alarm notification
- Alarm acknowledgment
- Owner PIN entry
- Administrative menu
- Item replacement

### Task 4: Authentication Workflow

- Route PIN entry to the keypad module.
- Verify PINs through the security module.
- Handle correct and incorrect PIN submissions.
- Handle cancellation.
- Handle item selection and confirmation.
- Start and cancel authorization windows.

### Task 5: Alarm Coordination

- Obtain alert information from item_tracking.
- Determine red LED state.
- Determine green LED state.
- Determine buzzer state.
- Prioritize security alerts over normal states.
- Process acknowledgment requests.
- Process authenticated reset requests.

### Task 6: Display Coordination

- Determine which LCD message to display.
- Display masked PIN entry.
- Coordinate inventory viewing.
- Coordinate alert message rotation.
- Coordinate administrative menus.
- Avoid blocking sensor monitoring.

### Task 7: Team Integration

- Review module implementations.
- Review proposed interface changes.
- Resolve merge conflicts.
- Integrate individual branches.
- Execute system integration tests.
- Coordinate final demonstration.

### Completion Criteria

- [ ] All modules initialize correctly.
- [ ] Initial inventory is validated.
- [ ] All keypad workflows operate correctly.
- [ ] Sensor monitoring continues during menu interactions.
- [ ] Authorized removal works end-to-end.
- [ ] Unauthorized removal triggers an alarm.
- [ ] Alarm acknowledgment works correctly.
- [ ] Administrative authentication works correctly.
- [ ] Resolved alerts can be reset.
- [ ] Replacement workflow works correctly.
- [ ] Multiple alerts are displayed correctly.
- [ ] All team modules integrate successfully.
- [ ] Final system passes integration testing.

---

## 7. Module Dependencies

| Module | Dependencies |
|--------|--------------|
| Sensors | config.h, types.h |
| Keypad | config.h, types.h |
| Security | config.h, types.h |
| Inventory | config.h, types.h |
| Item Tracking | Inventory, Security |
| Display | config.h, types.h |
| Alarm | config.h, types.h |
| System State | All modules |

Use the shared placeholder implementations
until the corresponding real modules are available.

---

## 8. GitHub Development Workflow

1. Synchronize your assigned branch with main.
2. Work only on your assigned branch.
3. Implement your assigned modules.
4. Compile and test your changes.
5. Commit changes with descriptive messages.
6. Push changes to your assigned branch.
7. Notify the team lead when ready for review.
8. Submit a pull request when requested.

Do not push directly to main.

Do not merge another member's branch without
coordinating with the team lead.

Do not modify shared interfaces or hardware
assignments without team approval.

Do not commit generated build files.

---

## 9. Individual Testing

Team members may use temporary test code to
validate their modules independently.

If a temporary main.c is used:

- Keep the original main.c backed up.
- Do not commit the temporary main.c.
- Restore the shared main.c before pushing.

A successful build alone does not prove that
the assigned module functions correctly.

Provide screenshots, serial output, or other
test evidence where appropriate.

---

## 10. Definition of Done

A module is considered complete when:

- All assigned functions are implemented.
- Existing interfaces are preserved.
- The module compiles successfully.
- Required behavior has been tested.
- Completion criteria are satisfied.
- Code is readable and commented.
- Changes are committed and pushed.
- The team lead has reviewed the implementation.

## 11. Project Deadline

Final submission: December 4, 2026.

Individual development must be completed early
enough to allow integration, debugging,
documentation and final demonstration.
