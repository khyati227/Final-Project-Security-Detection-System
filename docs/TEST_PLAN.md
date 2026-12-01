
# System Test Plan and Results

## 1. Testing Objectives

Verify that the Intelligent Asset Security Detection System meets its functional requirements through hardware testing, individual module testing, system integration testing, and regression testing.

## 2. Test Environment

- ESP32 microcontroller
- ESP-IDF
- Visual Studio Code
- Wokwi Simulator
- GitHub repository

All testing was conducted in simulation.

## 3. Standard Initial Conditions

| Slot | Binary Value | Item |
|------|--------------|------|
| 1 | 01 | Handbag |
| 2 | 10 | Watch |
| 3 | 11 | Jewelry |

Unless otherwise specified, each independent test begins with:

- Initial inventory validated using Apply.
- No active authorization.
- No latched security alerts.
- Green LED ON.
- Red LED and buzzer OFF.

Demonstration credentials:

- Access PIN: 1234
- Owner PIN: 123456

## 4. Hardware and Module Testing

| Module | Tested Functionality | Result |
|--------|---------------------|--------|
| Sensors | GPIO readings, item encoding, Apply button, and debouncing | PASS |
| Keypad | All 16 keys, debouncing, PIN entry, masking, and backspace | PASS |
| Security | PIN verification, authorization, and expiration | PASS |
| Inventory | Item lookup, slot mapping, counting, and duplicate detection | PASS |
| Item Tracking | Item statuses, simultaneous removals, alert management, and replacement | PASS |
| Display | LCD initialization, message rendering, masking, and display stability | PASS |
| Alarm | LED control, buzzer control, and combined outputs | PASS |
| System State | User workflows, authentication, authorization, and administrative operations | PASS |

## 5. Individual Testing Results

| Test Category | Result |
|---------------|--------|
| Hardware component testing | Passed |
| Sensors and keypad testing | Passed |
| Authorization logic | 20/20 |
| Inventory and item tracking | 59/59 |
| LCD display | 19/19 |
| Alarm outputs | 11/11 |
| Central state machine - Round 1 | 33/33 |
| Central state machine - Round 2 | 35/35 |

The central state machine checks were completed before the final individual security incident detection fix.

## 6. End-to-End Integration Testing

| ID | Test Scenario | Expected Behavior | Result |
|----|---------------|-------------------|--------|
| E2E01 | System initialization | Correct inventory activates green LED | PASS |
| E2E02 | Authorized removal | Selected item can be removed without triggering an alarm | PASS |
| E2E03 | Unauthorized removal | Red LED and buzzer activate; missing item is displayed | PASS |
| E2E04 | Alarm acknowledgment and multiple thefts | Buzzer stops after acknowledgment and reactivates for a new theft | PASS |
| E2E05 | Owner authentication and unresolved reset | Incorrect PIN is rejected and unresolved alerts remain latched | PASS |
| E2E06 | Selective and complete alert reset | Only resolved alerts are cleared | PASS |
| E2E07 | Misplaced items | Incorrect item locations are detected and displayed | PASS |
| E2E08 | Duplicate items | Duplicate identities and missing items are detected | PASS |
| E2E09 | Lost item replacement | Valid replacement clears only the selected item's alert | PASS |
| E2E10 | Authorization security | Wrong-item removal and expired authorization trigger alerts | PASS |
| E2E11 | Simultaneous removals | Authorized and unauthorized items are evaluated independently | PASS |
| E2E12 | Security during admin operations | New security incidents interrupt administrative operations | PASS |
| E2E13 | New theft during an existing alarm | A second theft interrupts the admin menu even when an alarm is already active | PASS after fix |

**Final result: 13/13 integration scenarios passed.**

## 7. Issues Identified and Resolved

| Issue | Resolution |
|-------|------------|
| Active authorization could not be canceled using B | Updated keypad event handling |
| Invalid replacement selection retained a previous selection | Cleared pending replacement information |
| LCD formatting could exceed the display buffer | Implemented bounded message formatting |
| New theft during an existing alarm did not interrupt admin mode | Implemented individual security incident detection |

## 8. Final Regression Testing

Regression testing was conducted after the final security incident detection fix.

| ID | Test Scenario | Result |
|----|---------------|--------|
| REG01 | Second theft interrupts administrative operations | PASS |
| REG02 | Unchanged Apply does not interrupt administrative operations | PASS |
| REG03 | Authorized item removal | PASS |
| REG04 | Simultaneous authorized and unauthorized removal | PASS |
| REG05 | Owner replacement workflow | PASS |
| REG06 | Selective and complete alert reset | PASS |

**Final result: 6/6 regression checks passed.**

## 9. Final Acceptance

- [x] Firmware compiles successfully.
- [x] Wokwi simulation operates successfully.
- [x] Individual modules are implemented and tested.
- [x] All team modules are integrated.
- [x] All final end-to-end scenarios pass.
- [x] All final regression checks pass.
- [x] Identified integration bugs are resolved.
- [x] Final main branch is verified.

## 10. Testing Limitations

- All testing was performed in Wokwi.
- Physical ESP32 hardware was not tested.
- LCD and alarm outputs were verified through visual and audible observation.
- Temporary module test harnesses were not all retained in the repository.
- Test counts represent separate testing stages and may include overlapping functionality.
- The completed tests do not constitute exhaustive security or reliability validation.

## 11. Conclusion

The Intelligent Asset Security Detection System successfully completed individual module testing, system integration testing, and final regression testing.

The final firmware builds successfully using ESP-IDF and operates as expected in the Wokwi simulation.
