# Communication Protocol

## I²C Communication

### ESP8266 Role

Master

### Arduino Role

Slave

### Slave Address

```cpp
8
```

---

## Data Requested from Arduino

ESP8266 requests:

```cpp
Wire.requestFrom(8, 4);
```

Four bytes are expected.

| Byte | Description |
|--------|-------------|
| 0 | Voltage |
| 1 | Relay 1 State |
| 2 | Relay 2 State |
| 3 | Relay 3 State |

---

## Relay Commands

ESP8266 sends:

| Value | Action |
|---------|----------|
| 1 | Toggle Relay 1 |
| 2 | Toggle Relay 2 |
| 3 | Toggle Relay 3 |

Example:

```cpp
Wire.beginTransmission(8);
Wire.write(1);
Wire.endTransmission();
```

---

## WebSocket Communication

Endpoint:

```text
/ws
```

### Dashboard → ESP8266

Toggle relay:

```json
{
  "action": "toggleRelay",
  "relay": "relay1"
}
```

Reset energy:

```json
{
  "action": "reset"
}
```

### ESP8266 → Dashboard

```json
{
  "voltage": 220,
  "current": 0.42,
  "power": 92.4,
  "energy": 1.12,
  "relay1": true,
  "relay2": false,
  "relay3": true
}
```
