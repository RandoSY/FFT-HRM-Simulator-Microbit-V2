# BLE protocol and FFT+ test procedure

## Standard GATT profile

| Item | UUID/value |
|---|---|
| Device name | `FFT-HRM-SIM` |
| Appearance | Heart Rate Sensor, `833` |
| Heart Rate Service | `0x180D` |
| Heart Rate Measurement | `0x2A37`, Notify |
| Body Sensor Location | `0x2A38`, Read, Chest (`1`) |

The default Heart Rate Measurement packet is two bytes:

```text
06 5A
```

- `0x06`: sensor contact supported and detected; 8-bit BPM format.
- `0x5A`: 90 BPM.

## Full two-board test

```text
micro:bit #1: FFT+ tester
  Peripheral/NUS toward phone or browser
  Central/HRS client toward simulator

micro:bit #2: FFT-HRM-SIM
  Peripheral/HRS generator
```

On the FFT+ tester, send:

```text
HRM_STATUS
HRM_SCAN
```

Expected progression:

```text
IDLE -> SCANNING -> CONNECTING -> SUBSCRIBED
```

The simulator serial terminal should show:

```text
CONNECTED handle=...
SUBSCRIPTION hrs_notify=1
HR_NOTIFY seq=1 bpm=90 flags=0x06 contact=1 ok=1
```

## Bench-only safety testing

Use deliberately low FFT+ thresholds only when nobody is exercising. Raise the simulator BPM with Button B or `BPM 120` and verify warning/stop logic. Never require a participant to exceed a safety boundary to test software.
