# Project Analysis: catracas-esp32

## Overview
This is an ESP32-based RFID turnstile (catraca) access control system built using PlatformIO and the Arduino framework. The project aims to control physical access through RFID card validation, with visual and auditory feedback via LCD display, LEDs, and buzzer.

## Current Implementation Status
The current codebase has been refactored for modularity. Each FreeRTOS task is in its own file pair (.h/.cpp) in dedicated folders:
- **BlinkTask**: Blinks the built-in LED on GPIO 2
- **InfoTask**: Periodically prints system information (heap, tasks, uptime, CPU frequency)

Tasks are organized in `src/tasks/` and `include/tasks/` directories for better code organization.

## Intended Functionality (from tiago.txt)
The project is designed to implement a complete turnstile system with:
- **RFID Card Reading**: Using MFRC522 module for MIFARE card detection
- **Access Control**: Validates card UIDs against a hardcoded whitelist
- **Physical Control**: Controls a solenoid lock via TIP122 optocoupler on GPIO 32
- **User Feedback**:
  - LCD I2C display (16x2) showing status messages
  - Green LED: Access granted
  - Red LED: Access denied
  - Yellow LED: Standby blinking
  - Buzzer: Success/failure tones
- **Fail-safe Design**: Lock remains engaged (HIGH) by default

## Hardware Configuration
- **ESP32 Board**: NodeMCU-32S
- **RFID Module**: MFRC522 (SPI interface)
  - SS: GPIO 5
  - RST: GPIO 27
  - SCK: GPIO 18
  - MISO: GPIO 19
  - MOSI: GPIO 23
- **LCD Display**: I2C LCD (address 0x27)
  - SDA: GPIO 21
  - SCL: GPIO 22
- **Outputs**:
  - Buzzer: GPIO 26
  - Solenoid Lock: GPIO 32 (via TIP122)
  - Green LED: GPIO 4
  - Red LED: GPIO 15
  - Yellow LED: GPIO 13

## Software Architecture
- **WiFiManager Class**: Handles WiFi connection with retry logic and status reporting
- **Modular Tasks**: Each FreeRTOS task is implemented in separate files for better organization
- **Main Loop**: Currently minimal, intended to integrate RFID processing

## Missing Components
1. **Integration**: The turnstile logic from `tiago.txt` needs to be integrated into `main.cpp`
2. **Libraries**: Required dependencies not declared in `platformio.ini`:
   - `LiquidCrystal_I2C` for LCD control
   - `MFRC522` for RFID reading
   - `Wire` and `SPI` (included with Arduino framework)
3. **Task Integration**: RFID processing should run as a FreeRTOS task
4. **Configuration**: WiFi credentials are hardcoded; consider making configurable
5. **Security**: UID whitelist is hardcoded; consider external storage or network-based validation

## Build Configuration
- **Platform**: espressif32
- **Framework**: Arduino
- **Monitor Speed**: 115200 baud
- **Upload Speed**: 921600 baud

## Recommendations
1. Merge the RFID logic from `tiago.txt` into the main codebase
2. Add required library dependencies to `platformio.ini`
3. Implement RFID reading as a dedicated FreeRTOS task
4. Add error handling and recovery mechanisms
5. Consider adding network-based UID validation for dynamic access control
6. Implement logging or data persistence for access events

## File Structure
```
catracas-esp32/
├── platformio.ini
├── include/
│   ├── tasks/
│   │   ├── BlinkTask.h
│   │   └── InfoTask.h
│   └── WiFiManager.h
├── lib/
│   └── README
├── src/
│   ├── main.cpp          # Main application
│   ├── tasks/
│   │   ├── BlinkTask.cpp
│   │   └── InfoTask.cpp
│   ├── WiFiManager.cpp   # WiFi connection management
│   └── tiago.txt         # Turnstile implementation draft
└── test/
    └── README
```</content>
<parameter name="filePath">/media/wgn/btrfs400G/Projects-Srcs-Etec/catracas-esp32/catracas-esp32/analysis.md