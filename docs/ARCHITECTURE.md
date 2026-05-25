# System Architecture

## High-Level Overview

The system is divided into four major subsystems:

1. ESP8266 Controller
2. Arduino Relay Controller
3. Web Dashboard
4. Energy Monitoring Module

```text
                ┌─────────────────┐
                │ Web Dashboard   │
                └────────┬────────┘
                         │
                    WebSocket
                         │
                         ▼
                ┌─────────────────┐
                │    ESP8266      │
                │ Main Controller │
                └───────┬─────────┘
                        │
                       I²C
                        │
                        ▼
                ┌─────────────────┐
                │    Arduino      │
                │ Relay Controller│
                └───────┬─────────┘
                        │
                        ▼
                     Relays
```

## ESP8266 Responsibilities

- Wi-Fi Access Point
- Web Server
- WebSocket Server
- Energy Monitoring
- EEPROM Storage
- Dashboard Synchronization
- I²C Master Device

## Arduino Responsibilities

- Relay Switching
- Voltage Measurement
- I²C Slave Device

## Dashboard Responsibilities

- Display measurements
- Display relay status
- Relay control interface
- Energy reset interface
