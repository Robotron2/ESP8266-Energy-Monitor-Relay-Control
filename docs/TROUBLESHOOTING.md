# Troubleshooting

## Dashboard Not Loading

Possible causes:

- SPIFFS upload not performed
- dashboard.html missing
- SPIFFS mount failure

Check:

```cpp
SPIFFS.begin()
```

---

## Relay Not Responding

Check:

- Arduino powered
- I²C wiring
- Slave address
- Relay module power supply

---

## No Voltage Reading

Check:

- Arduino voltage sensor
- I²C communication
- Voltage scaling logic

---

## Current Always Zero

Check:

- ACS712 wiring
- Calibration value
- Current threshold filter

```cpp
if(Irms < 0.05)
```

---

## EEPROM Not Saving

Check:

```cpp
EEPROM.commit();
```

Verify save interval logic.

---

## WebSocket Updates Missing

Check:

- Browser console
- WebSocket endpoint
- Wi-Fi connection
- ESP8266 memory usage
