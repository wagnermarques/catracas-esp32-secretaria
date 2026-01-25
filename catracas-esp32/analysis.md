# Project Analysis: catracas-esp32

## Overview
This is an ESP32-based RFID turnstile (catraca) access control system built using PlatformIO and the Arduino framework. The project leverages **FreeRTOS** to manage concurrent tasks for hardware peripherals, logic processing, and cloud connectivity. It features offline capability with local logging and asynchronous synchronization to **Firebase Firestore**.

## Hardware Configuration
- **MCU**: ESP32 NodeMCU-32S
- **RFID**: MFRC522 (SPI)
  - SS: GPIO 5, RST: GPIO 27, SCK: GPIO 18, MISO: GPIO 19, MOSI: GPIO 23
- **Display**: 16x2 LCD with I2C Backpack
  - SDA: GPIO 21, SCL: GPIO 22
- **Feedback**:
  - Green LED (Access Granted): GPIO 4
  - Red LED (Access Denied): GPIO 15
  - Yellow LED (Standby/Reading): GPIO 13
  - Buzzer: GPIO 26
- **Actuator**:
  - Solenoid Lock (Trinca): GPIO 32 (via TIP122/Optocoupler)
  - **Logic**: Fail-safe (HIGH = Locked/Energized, LOW = Open/De-energized)

## Software Architecture
The application uses a modular, multi-tasking architecture based on FreeRTOS. Configurations are centralized in `include/Config.h`.

### Core System
- **`main.cpp`**: Initializes hardware, loads whitelist from SPIFFS, and spawns tasks.
- **`Config.h`**: Centralized pin definitions and system constants.
- **`WiFiManager`**: Handles WiFi connection.
- **SPIFFS**: Persistent storage for `uids.txt` (whitelist) and `logs.txt` (buffer).

### FreeRTOS Tasks
1.  **`MFRCTask`** (Core 0):
    -   Detects RFID cards and initiates the validation flow.
2.  **`UidCheckTask`** (Core 0):
    -   Validates UIDs against the local `std::vector` whitelist.
3.  **`DisplayTask`** (Core 0):
    -   Manages LCD output with synchronized timing.
4.  **`LedTask`** (Core 0):
    -   **Feedback & Control**: Handles LEDs, Buzzer tones, and **Solenoid Lock actuation**.
    -   Access Granted: Unlocks for 3s, Green LED ON, Single Beep.
    -   Access Denied: Red LED ON, Triple Beep.
5.  **`FirebaseTask`** (Core 1):
    -   Asynchronous cloud sync of local logs to Firestore.
6.  **`LogTask`** (Core 1):
    -   Appends access events to local SPIFFS with NTP timestamps.

## Implementation Details
- **Fail-safe Lock**: The system ensures the lock is energized (HIGH) by default and de-energized (LOW) to grant access, adhering to standard safety practices for solenoid turnstiles.
- **Non-blocking Feedback**: `LedTask` handles the blocking `vTaskDelay` for solenoid/feedback timing, keeping `MFRCTask` and `DisplayTask` responsive to user interaction.