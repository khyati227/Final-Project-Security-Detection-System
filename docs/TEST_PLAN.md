
# System Test Plan

## 1. Testing Objectives

Verify that the Intelligent Asset Security Detection
System meets all agreed functional requirements.

Testing is divided into:

- Hardware testing
- Individual module testing
- System integration testing
- Edge case testing
- Final acceptance testing

## 2. Test Environment

- ESP32
- ESP-IDF
- Visual Studio Code
- Wokwi Simulator
- Shared GitHub repository

## 3. Standard Initial Conditions

Unless otherwise specified, begin each test with:

| Slot | Binary Value | Item |
|------|--------------|------|
| 1 | 01 | Handbag |
| 2 | 10 | Watch |
| 3 | 11 | Jewelry |

- Initial inventory validated.
- No active authorization.
- No latched alerts.
- Green LED ON.
- Red LED OFF.
- Buzzer OFF.
- Access PIN: 1234.
- Owner PIN: 123456.

Restore these conditions between independent tests.

## 4. Hardware Tests

| ID | Test | Expected Result |
|----|------|-----------------|
| H01 | Read all six switches | Correct GPIO readings |
| H02 | Test all four sensor encodings | Correct item IDs |
| H03 | Press Apply | One snapshot generated |
| H04 | Hold Apply | No repeated snapshot events |
| H05 | Press all 16 keypad keys | Correct characters detected |
| H06 | Hold keypad key | No repeated key events |
| H07 | Display two LCD lines | Both lines displayed correctly |
| H08 | Activate red LED | Red LED turns on |
| H09 | Activate green LED | Green LED turns on |
| H10 | Activate buzzer | Audible 2000 Hz tone |
| H11 | Deactivate buzzer | Sound stops |

## 5. Sensor and Inventory Tests

| ID | Test | Expected Result |
|----|------|-----------------|
| I01 | Apply correct inventory | All items recognized |
| I02 | Change switches without Apply | Committed inventory unchanged |
| I03 | Remove handbag | Handbag identified as missing |
| I04 | Remove watch | Watch identified as missing |
| I05 | Remove jewelry | Jewelry identified as missing |
| I06 | Swap handbag and watch | Both items flagged as misplaced |
| I07 | Duplicate an item ID | Duplicate detected |
| I08 | Remove two items simultaneously | Both missing items detected |
| I09 | Remove all three items | All missing items detected |
| I10 | Restore correct inventory | All item locations recognized |
| I11 | Multiple empty slots | Empty slots not treated as duplicates |

## 6. PIN and Authentication Tests

| ID | Test | Expected Result |
|----|------|-----------------|
| P01 | Enter correct access PIN | Authentication accepted |
| P02 | Enter incorrect access PIN | Authentication rejected |
| P03 | Enter correct owner PIN | Admin access granted |
| P04 | Enter incorrect owner PIN | Admin access denied |
| P05 | Enter PIN digits | Asterisks displayed |
| P06 | Press * during PIN entry | Last digit removed |
| P07 | Press * with empty PIN | No error or crash |
| P08 | Enter excess digits | Additional digits rejected |
| P09 | Submit incomplete PIN | Authentication rejected |
| P10 | Press B during PIN entry | Entry canceled |
| P11 | Inspect serial output | No actual PINs printed |
| P12 | View access PIN in admin mode | PIN displayed to authenticated owner |

## 7. Authorization Tests

### A01 - Correct Authorized Removal

Steps:

1. Press A.
2. Enter 1234 and press #.
3. Select handbag and press #.
4. Set Slot 1 to 00.
5. Press Apply within 30 seconds.

Expected:

- Handbag status is ITEM_AUTHORIZED_OUT.
- No security alert is generated.
- Red LED OFF.
- Green LED OFF.
- Buzzer OFF.
- Authorization is consumed.

### A02 - Wrong Item Removal

Steps:

1. Authorize handbag removal.
2. Remove the watch instead.
3. Press Apply.

Expected:

- Watch is flagged as unauthorized.
- Red LED ON.
- Buzzer ON.
- Green LED OFF.

### A03 - Expired Authorization

Steps:

1. Authorize handbag removal.
2. Wait at least 30 seconds.
3. Remove handbag.
4. Press Apply.

Expected:

- Authorization has expired.
- Handbag removal triggers a security alert.

### A04 - Authorized Item Remains Outside

Steps:

1. Authorize and remove handbag correctly.
2. Wait longer than 30 seconds.

Expected:

- Handbag remains ITEM_AUTHORIZED_OUT.
- No unauthorized removal alert is generated.

### A05 - Multiple Removals

Steps:

1. Authorize handbag removal.
2. Remove handbag and watch.
3. Press Apply.

Expected:

- Handbag is authorized out.
- Watch is unauthorized out.
- Security alarm activates.

### A06 - Authorization Cannot Be Reused

Steps:

1. Authorize and remove handbag.
2. Return handbag and press Apply.
3. Remove handbag again without authentication.
4. Press Apply.

Expected:

- Second removal triggers an unauthorized alert.

### A07 - Retroactive Authorization

Steps:

1. Remove handbag without authorization.
2. Press Apply.
3. Enter the correct access PIN.

Expected:

- Existing unauthorized removal remains flagged.
- Authentication does not clear the alert.

### A08 - Authorized Item Returned

Steps:

1. Authorize and remove handbag.
2. Return handbag to Slot 1.
3. Press Apply.

Expected:

- Handbag returns to ITEM_SECURE.
- Green LED ON if no other alerts exist.

## 8. Alarm and Recovery Tests

### S01 - Unauthorized Removal

Remove any item without authorization and press Apply.

Expected:

- Red LED ON.
- Green LED OFF.
- Buzzer ON.
- LCD identifies the missing item.

### S02 - Misplaced Items

Swap handbag and watch and press Apply.

Expected:

- Both items flagged as misplaced.
- Security alarm activates.
- LCD rotates between relevant alerts.

### S03 - Acknowledge Alarm

Trigger an unauthorized removal and press C.

Expected:

- Buzzer OFF.
- Red LED remains ON.
- Missing item remains flagged.
- Alert remains latched.

### S04 - New Violation After Acknowledgment

1. Remove handbag and press Apply.
2. Press C.
3. Remove watch and press Apply.

Expected:

- Both alerts remain recorded.
- Buzzer reactivates.
- Red LED remains ON.

### S05 - Unchanged Acknowledged Violation

1. Trigger and acknowledge an alert.
2. Press Apply without changing the inventory.

Expected:

- Existing alert remains acknowledged.
- Buzzer remains OFF.

### S06 - Reset Unresolved Alert

1. Remove handbag without authorization.
2. Authenticate using the owner PIN.
3. Select reset alerts without returning handbag.

Expected:

- Handbag alert remains latched.
- Red LED remains ON.
- Green LED remains OFF.

### S07 - Reset Resolved Alert

1. Trigger an unauthorized removal.
2. Return the missing item and press Apply.
3. Authenticate using the owner PIN.
4. Select reset alerts.

Expected:

- Resolved alert is cleared.
- Red LED OFF.
- Buzzer OFF.
- Green LED ON if all items are secure.

### S08 - Partial Alert Reset

1. Remove handbag and watch without authorization.
2. Return only handbag and press Apply.
3. Authenticate and reset alerts.

Expected:

- Handbag alert is cleared.
- Watch alert remains active.
- Green LED remains OFF.

## 9. Replacement Tests

### R01 - Valid Replacement

1. Remove handbag without authorization.
2. Press Apply.
3. Authenticate using the owner PIN.
4. Select replacement option.
5. Select handbag.
6. Set Slot 1 to 01 and press Apply.
7. Press # to confirm.

Expected:

- Replacement accepted.
- Handbag alert cleared.
- Other item records unchanged.

### R02 - Replacement in Wrong Slot

Place the selected replacement in an incorrect slot.

Expected:

- Replacement rejected.
- Existing alert remains.

### R03 - Duplicate Replacement ID

Place a replacement ID in more than one slot.

Expected:

- Replacement rejected.
- Duplicate violation remains flagged.

### R04 - Replacement While Another Item Is Missing

1. Remove handbag and watch.
2. Replace handbag through authenticated admin mode.

Expected:

- Only handbag alert is cleared.
- Watch remains flagged.
- Red LED remains ON.

### R05 - Cancel Replacement

Begin replacement and press B before confirmation.

Expected:

- Replacement workflow canceled.
- No alert cleared by cancellation.

## 10. LCD Tests

| ID | Test | Expected Result |
|----|------|-----------------|
| D01 | Secure inventory | Secure status displayed |
| D02 | Press B in idle mode | Inventory displayed |
| D03 | Enter access PIN | Masked PIN displayed |
| D04 | Enter owner PIN | Masked owner PIN displayed |
| D05 | Incorrect PIN | Error message displayed |
| D06 | Successful authorization | Authorized item displayed |
| D07 | Authorization expires | Expiration feedback displayed |
| D08 | Unauthorized removal | Missing item displayed |
| D09 | Misplaced item | Incorrect location displayed |
| D10 | Multiple alerts | Messages rotate |
| D11 | Acknowledge alarm | Acknowledgment feedback displayed |
| D12 | Enter admin mode | Admin options displayed |
| D13 | Complete replacement | Confirmation displayed |
| D14 | Repeated unchanged updates | No unnecessary flickering |

All displayed lines must fit within 16 characters.

## 11. Edge Case Tests

| ID | Test | Expected Result |
|----|------|-----------------|
| E01 | Startup before inventory validation | Green LED remains OFF |
| E02 | Startup with missing item | Missing item detected on initial validation |
| E03 | Rapid keypad presses | No buffer overflow or crash |
| E04 | Rapid Apply presses | Debounced snapshot events |
| E05 | Sensor update during PIN entry | Security monitoring continues |
| E06 | Sensor update during admin mode | Security monitoring continues |
| E07 | Invalid item selection | Selection rejected |
| E08 | Authorization timeout during menu interaction | Authorization expires correctly |
| E09 | Multiple simultaneous violations | Every affected item evaluated |
| E10 | Repeated alarm acknowledgment | Alerts remain latched |
| E11 | Intermediate switch changes without Apply | No false inventory updates |
| E12 | Return item to incorrect slot | Misplacement detected |
| E13 | Attempt reset without owner authentication | Reset denied |

## 12. Test Result Recording

Record test results using the following format:

| Test ID | Result | Tester | Notes |
|---------|--------|--------|-------|
| H01 | Not Tested | | |
| H02 | Not Tested | | |
| A01 | Not Tested | | |
| S01 | Not Tested | | |

Valid results:

- PASS
- FAIL
- NOT TESTED
- BLOCKED

Failed tests must include:

- Steps to reproduce.
- Expected behavior.
- Actual behavior.
- Relevant screenshots or serial output.

## 13. Final Acceptance Criteria

- [ ] Project compiles successfully.
- [ ] Wokwi simulation starts successfully.
- [ ] All hardware tests pass.
- [ ] All inventory tests pass.
- [ ] All authentication tests pass.
- [ ] All authorization tests pass.
- [ ] All alarm and recovery tests pass.
- [ ] All replacement tests pass.
- [ ] All LCD tests pass.
- [ ] All edge case tests pass.
- [ ] No unresolved critical bugs.
- [ ] All team modules are integrated.
- [ ] Final documentation is complete.
- [ ] Final demonstration is ready.
