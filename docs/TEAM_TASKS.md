
# Team Responsibilities and Development Tasks

**Project:** Intelligent Asset Security Detection System  
**Final Submission Deadline:** December 4, 2026

## 1. Team Structure

| Team Member | Responsibility |
|-------------|----------------|
| Khyati (Team Lead) | System architecture, hardware design, central state machine, and integration |
| Bushra | Sensors, keypad, authentication, and authorization |
| Reema | Inventory management and item tracking |
| Noura | LCD display and alarm outputs |

## 2. Bushra - Input and Security Modules

### Assigned Files

- main/sensors.c
- main/sensors.h
- main/keypad.c
- main/keypad.h
- main/security.c
- main/security.h

### Responsibilities

**Sensor Implementation**

- Initialize sensor GPIO inputs and the Apply button.
- Implement button debouncing.
- Read and decode the three inventory slots.
- Generate committed sensor snapshots.

**Keypad Implementation**

- Initialize keypad GPIO pins.
- Implement matrix scanning and debouncing.
- Detect all 16 keypad characters.
- Prevent repeated events when a key is held.

**Authentication and Authorization**

- Implement access and owner PIN entry.
- Implement PIN masking, backspace, and length validation.
- Verify authentication credentials.
- Implement single-item authorization.
- Implement authorization expiration and clearing.

## 3. Reema - Inventory and Item Tracking

### Assigned Files

- main/inventory.c
- main/inventory.h
- main/item_tracking.c
- main/item_tracking.h

### Responsibilities

**Inventory Management**

- Store committed sensor snapshots.
- Implement item and slot lookup.
- Implement item counting.
- Maintain expected item locations.
- Detect duplicate item IDs.
- Validate inventory configurations.

**Item Tracking**

- Maintain individual item records.
- Detect authorized and unauthorized removals.
- Detect missing, misplaced, and duplicated items.
- Evaluate simultaneous inventory changes.
- Consume valid item authorization.

**Alert Management**

- Maintain independent security alerts.
- Implement alarm acknowledgment.
- Preserve unresolved alerts.
- Detect new and repeated security violations.
- Reset resolved alerts.
- Validate replacement items and clear their corresponding alerts.

## 4. Noura - Display and Alarm Modules

### Assigned Files

- main/display.c
- main/display.h
- main/alarm.c
- main/alarm.h

### Responsibilities

**LCD Implementation**

- Initialize I2C communication and the 16x2 LCD.
- Implement LCD clearing and message rendering.
- Display inventory and security information.
- Support masked PIN entry.
- Display authorization and security alert messages.
- Ensure messages fit within the LCD dimensions.
- Minimize unnecessary display updates and flickering.

**LED and Buzzer Control**

- Initialize red and green LED outputs.
- Implement independent LED control.
- Configure the buzzer using LEDC PWM.
- Implement buzzer activation and deactivation.
- Apply combined alarm output states.
- Maintain separation between hardware control and security decisions.

## 5. Khyati - Team Leadership, System State and Integration

### Assigned Files and Resources

- main/main.c
- main/system_state.c
- main/system_state.h
- main/config.h
- main/types.h
- main/CMakeLists.txt
- CMakeLists.txt
- diagram.json
- wokwi.toml
- tests/hardware_test.c
- Shared project documentation

### Responsibilities

**Project Architecture and Hardware Design**

- Establish the modular software architecture.
- Define shared module interfaces and data structures.
- Design and configure the Wokwi hardware circuit.
- Assign GPIO pins and hardware configuration constants.
- Implement and verify the initial hardware reference code.
- Troubleshoot hardware and simulation issues.

**Central System State Machine**

- Initialize and coordinate all software modules.
- Manage the main system execution loop.
- Process keypad events and sensor snapshots.
- Coordinate authentication and item authorization.
- Manage authorization expiration and cancellation.
- Coordinate inventory viewing and LCD messages.
- Determine LED and buzzer output states.
- Detect individual security incidents.
- Interrupt user operations when new security incidents occur.

**Administrative Operations**

- Implement owner authentication.
- Implement administrative menu navigation.
- Coordinate selective alert resetting.
- Implement the lost item replacement workflow.
- Validate replacement selections and confirmations.
- Implement authenticated access PIN retrieval.

**Team Leadership and Integration**

- Establish and manage the shared GitHub repository.
- Define individual development responsibilities.
- Coordinate feature branch development.
- Review individual module implementations.
- Integrate all software modules.
- Coordinate system testing and debugging.
- Resolve integration issues.
- Maintain shared project documentation.
- Coordinate final demonstration and submission.

## 6. Module Dependencies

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
| Main Application | System State, FreeRTOS |

## 7. Shared Development Resources

The following resources were established to maintain consistency across the project:

- SYSTEM_REQUIREMENTS.md
- HARDWARE_PINOUT.md
- MODULE_INTERFACES.md
- TEST_PLAN.md
- config.h
- types.h
- hardware_test.c

All team members used shared hardware assignments, configuration constants, data structures, and module interfaces.

## 8. Collaborative Development Workflow

The team used Git and GitHub for collaborative development.

- Each member developed their assigned modules on a separate feature branch.
- Individual modules were compiled and tested before integration.
- Changes were reviewed before integration into the main branch.
- Shared interfaces and hardware assignments were maintained throughout development.
- Temporary testing code was removed from the main firmware before integration.

## 9. Development Status

All assigned firmware modules have been implemented and integrated into the main branch.

The completed system combines the individual contributions of all four team members into a functional ESP32-based security monitoring system simulated in Wokwi.
