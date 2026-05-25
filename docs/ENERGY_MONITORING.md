# Energy Monitoring

## Current Measurement

Current measurements are obtained using:

- ACS712
- EmonLib

Configuration:

```cpp
emon1.current(A0, 7);
```

---

## Current Noise Filtering

Values below:

```cpp
0.05 A
```

are treated as zero.

---

## Power Calculation

Formula:

Power (W) = Voltage × Current

---

## Energy Accumulation

Formula:

Energy (kWh)

Accumulated continuously during operation.

---

## Automatic Reset

Interval:

```cpp
604800000 ms
```

Equivalent to:

7 days

After reset:

- Energy becomes zero
- EEPROM updated
- Dashboard synchronized
