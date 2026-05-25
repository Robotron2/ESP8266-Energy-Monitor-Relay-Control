# EEPROM Storage

## Overview

EEPROM is used to persist:

1. Energy Consumption
2. Last Reset Timestamp

---

## Memory Layout

| Address | Data |
|-----------|--------|
| 0 | accumulatedEnergy |
| 4 | lastResetTime |

---

## Save Interval

```cpp
300000 ms
```

Equivalent to:

5 minutes

---

## Startup Recovery

During boot:

1. EEPROM initialized
2. Stored values loaded
3. Validation performed
4. Defaults applied if invalid

---

## Corruption Detection

Invalid values:

- NaN
- Negative values
- 0xFFFFFFFF

trigger automatic recovery.
