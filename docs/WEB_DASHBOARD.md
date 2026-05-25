# Web Dashboard

## Overview

The dashboard provides a browser-based interface for:

- Monitoring electrical parameters
- Viewing relay states
- Controlling relays
- Resetting energy data

---

## Hosted Files

```text
data/
├── dashboard.html
├── styles.css
└── highcharts.js
```

These files are uploaded into SPIFFS and served directly by the ESP8266.

---

## Real-Time Updates

The dashboard receives updates using:

WebSockets

Update sources:

- Voltage changes
- Current changes
- Power changes
- Energy changes
- Relay state changes

---

## Charting

Highcharts is used for graphical visualization.

File:

```text
highcharts.js
```
