# Smart Home Energy Monitoring and Relay Control System

## Overview

This project implements a Wi-Fi-enabled Smart Home Monitoring and Control System built around the ESP8266 platform.

The system provides:

- Real-time voltage monitoring
- Real-time current measurement using EmonLib
- Power calculation
- Energy consumption tracking (kWh)
- EEPROM-based persistence of energy data
- Automatic weekly energy reset
- Web-based dashboard
- Wireless relay control through WebSockets
- Physical push-button relay control
- ESP8266 ↔ Arduino communication through I²C
- Soft Access Point (AP) mode operation

The ESP8266 serves as the primary controller and web server, while an Arduino is responsible for relay actuation and voltage measurement.

Users can connect directly to the ESP8266 access point and access a browser-based dashboard for monitoring and controlling the system.

---

## Features

### Energy Monitoring

The system continuously measures:

- Voltage
- Current
- Power
- Accumulated Energy Consumption

Current measurements are performed using:

- ACS712 (or compatible current sensor)
- EmonLib library

Power is calculated using:

Power (W) = Voltage × Current

Energy is accumulated over time and stored as:

kWh

---

### Relay Control

Three relays can be controlled using:

#### Web Dashboard

Users can:

- Turn Relay 1 ON/OFF
- Turn Relay 2 ON/OFF
- Turn Relay 3 ON/OFF

Commands are transmitted via WebSocket and forwarded to the Arduino through I²C.

#### Physical Push Buttons

Three dedicated buttons provide manual override capability.

The ESP8266:

1. Detects button press
2. Debounces the signal
3. Sends a relay toggle command to Arduino
4. Requests updated relay states
5. Synchronizes dashboard status

---

### Data Persistence

Energy consumption data is stored in EEPROM.

Stored information includes:

- Accumulated Energy (kWh)
- Last Reset Timestamp

This prevents data loss during:

- Power failures
- Device reboots
- Unexpected resets

---

### Automatic Energy Reset

The system automatically resets accumulated energy data every:

7 days

Reset operations:

- kWh value cleared
- New reset timestamp saved
- Dashboard updated automatically

---

### Real-Time Dashboard Updates

The dashboard receives live updates using WebSockets.

Data pushed to clients includes:

- Voltage
- Current
- Power
- Energy Consumption
- Relay States

No page refresh is required.

---

## System Architecture

Detailed architecture documentation is available in:

- docs/ARCHITECTURE.md

---

## Project Structure

```text
.
├── data
│   ├── dashboard.html
│   ├── highcharts.js
│   └── styles.css
├── docs
│   ├── ARCHITECTURE.md
│   ├── COMMUNICATION_PROTOCOL.md
│   ├── ENERGY_MONITORING.md
│   ├── EEPROM_STORAGE.md
│   ├── WEB_DASHBOARD.md
│   └── TROUBLESHOOTING.md
├── README.md
└── smarthomeV2.ino
```

---

## Dashboard Files

The dashboard frontend is stored inside the `data/` directory.

```text
data/
├── dashboard.html
├── styles.css
└── highcharts.js
```

Before uploading firmware, these files must be uploaded to SPIFFS.

The ESP8266 serves these files directly from SPIFFS.

### Uploading Dashboard Files to SPIFFS

Using the Arduino IDE:

1. Install ESP8266 board support.
2. Install the ESP8266 Sketch Data Upload tool.
3. Place dashboard files inside the `data/` folder.
4. Select the correct board and COM port.
5. Execute:

Tools → ESP8266 Sketch Data Upload

After upload, the files become available through the internal filesystem and are served by the web server.

Failure to upload the SPIFFS files will result in:

- Blank dashboard
- Missing CSS styling
- Missing JavaScript functionality
- HTTP 404 errors

---

## Hardware Requirements

### Controller

- ESP8266 NodeMCU

### Secondary Controller

- Arduino Uno/Nano

### Sensors

- ACS712 Current Sensor

### Outputs

- 3-Channel Relay Module

### Inputs

- 3 Push Buttons

### Storage

- Internal EEPROM

---

## Libraries Used

### Networking

- ESP8266WiFi
- ESPAsyncTCP
- ESPAsyncWebServer

### Communication

- Wire

### Storage

- EEPROM
- FS (SPIFFS)

### Measurement

- EmonLib

### Scheduling

- Ticker

### Data Serialization

- ArduinoJson

---

## Pin Mapping

| Function       | GPIO   | NodeMCU Pin |
| -------------- | ------ | ----------- |
| Relay 1        | GPIO5  | D1          |
| Relay 2        | GPIO4  | D2          |
| Relay 3        | GPIO0  | D3          |
| Button 1       | GPIO2  | D4          |
| Button 2       | GPIO14 | D5          |
| Button 3       | GPIO12 | D6          |
| Current Sensor | A0     | A0          |

---

## Communication Flow

```text
Browser Dashboard
        │
        ▼
   WebSocket
        │
        ▼
     ESP8266
        │
      I²C Bus
        │
        ▼
     Arduino
        │
        ▼
      Relays
```

---

## Documentation

Detailed project documentation is available in the `docs` directory:

| Document                                                 | Description                                      |
| -------------------------------------------------------- | ------------------------------------------------ |
| [Architecture](docs/ARCHITECTURE.md)                     | System architecture and component interactions   |
| [Communication Protocol](docs/COMMUNICATION_PROTOCOL.md) | I²C and WebSocket communication details          |
| [Energy Monitoring](docs/ENERGY_MONITORING.md)           | Voltage, current, power, and energy calculations |
| [EEPROM Storage](docs/EEPROM_STORAGE.md)                 | Persistent data storage design                   |
| [Web Dashboard](docs/WEB_DASHBOARD.md)                   | Dashboard architecture and SPIFFS deployment     |
| [Troubleshooting](docs/TROUBLESHOOTING.md)               | Common issues and debugging steps                |

## License

Specify your preferred license.
