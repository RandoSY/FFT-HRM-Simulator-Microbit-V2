# FFT+ Heart Rate Monitor Simulator for micro:bit V2

<p align="center">
  <img src="docs/images/fft-hrm-sim-hero.jpg" alt="Illustration of a micro:bit V2 broadcasting simulated heart-rate data over Bluetooth" width="100%">
</p>

<p align="center">
  <strong>Turn a spare BBC micro:bit V2 into a controllable Bluetooth heart-rate sensor for testing FFT+ and other BLE clients.</strong>
</p>

<p align="center">
  Standard Bluetooth HRS &bull; 30–220 BPM &bull; Button and serial control &bull; Contact-loss simulation
</p>

<p align="center">
  <a href="https://github.com/RandoSY/FFT-HRM-Simulator-Microbit-V2/actions/workflows/ci.yml"><img src="https://github.com/RandoSY/FFT-HRM-Simulator-Microbit-V2/actions/workflows/ci.yml/badge.svg" alt="Host tests"></a>
</p>

> [!IMPORTANT]
> This project generates laboratory test data. It does not measure a person, provide medical advice, or turn a micro:bit into a medical device.

## What is it?

The FFT+ Heart Rate Monitor Simulator makes a second BBC micro:bit V2 behave like a Bluetooth chest strap. It advertises as `FFT-HRM-SIM`, accepts a BLE connection, and sends standards-based Heart Rate Measurement notifications at a rate you control.

That makes it easy to test scanning, connection, subscription, BPM display, warning thresholds, and contact-loss behavior without asking anyone to exercise.

Because it uses the standard Bluetooth SIG Heart Rate Service, it can also be used with other compatible BLE heart-rate clients—not only FFT+.

| At a glance | Value |
|---|---|
| Target hardware | BBC micro:bit V2 / V2.21 |
| Bluetooth name | `FFT-HRM-SIM` |
| Default rate | 90 BPM |
| Adjustable range | 30–220 BPM |
| Default update interval | 1 second |
| Heart Rate Service | `0x180D` |
| License | MIT |

## How it fits together

<p align="center">
  <img src="docs/images/two-board-test-setup.jpg" alt="Illustration of two micro:bit V2 boards and a phone forming the FFT+ test setup" width="92%">
</p>

```text
┌───────────────────────┐    Bluetooth HRS     ┌───────────────────────┐
│ Simulator micro:bit   │ ───────────────────► │ FFT+ tester micro:bit │
│ FFT-HRM-SIM           │                      │ Central / HRS client  │
└───────────────────────┘                      └───────────┬───────────┘
                                                         │
                                                  Phone or browser
```

The simulator is the fake heart-rate sensor. The separate FFT+ tester discovers it, connects, subscribes, and receives the generated BPM values.

## Features

- Standards-based BLE Heart Rate Service and measurements
- Body Sensor Location reported as Chest
- Contact-supported and contact-detected flags
- Adjustable BPM from 30 to 220
- Debounced buttons with hold-to-repeat
- Nonblocking 5×5 LED matrix display
- Configurable notification interval and button step size
- Contact-loss simulation for exercising safety behavior
- USB serial diagnostics and automation commands
- Host-side packet and regression tests

## Build it

### Requirements

- A BBC micro:bit V2 or V2.21
- A data-capable USB cable
- Windows PowerShell
- Python 3.13 with PlatformIO Core

> [!NOTE]
> The pinned n-able toolchain currently supports Python 3.10–3.13, not Python 3.14. The included PowerShell scripts use Python 3.13 explicitly.

From this directory:

```powershell
Remove-Item -Recurse -Force .pio -ErrorAction SilentlyContinue
py -3.13 -m platformio run
```

The build produces:

```text
.pio\build\fft_hrm_sim_microbit_v2\firmware.hex
```

You can also use the helper:

```powershell
.\scripts\build.ps1
```

## Flash the micro:bit

Upload through CMSIS-DAP:

```powershell
py -3.13 -m platformio run -t upload
```

If OpenOCD/CMSIS-DAP is unreliable, connect the micro:bit and copy the HEX file to its `MICROBIT` drive:

```powershell
.\scripts\copy_hex_to_microbit.ps1
```

See [Build and flash](docs/BUILD_AND_FLASH.md) for more detail.

## Use it

The simulator begins at **90 BPM**.

| Control | Action |
|---|---|
| Button A | Decrease BPM |
| Button B | Increase BPM |
| Hold A or B | Auto-repeat |
| A+B | Reset to 90 BPM |
| LED matrix | Cycle through the current BPM digits |

To connect it to FFT+:

1. Power the simulator micro:bit.
2. Keep your phone or browser connected to the separate FFT+ tester micro:bit.
3. Send `HRM_SCAN` to the FFT+ tester.
4. Wait for it to discover `FFT-HRM-SIM`, connect, and subscribe.
5. Press A or B on the simulator and watch the received rate change.

Expected FFT+ tester status:

```text
state=SUBSCRIBED ready=1 name=FFT-HRM-SIM bpm=90 received=...
```

## Serial control

Open a 115200-baud serial monitor:

```powershell
py -3.13 -m platformio device monitor -b 115200
```

| Command | Purpose |
|---|---|
| `HELP` | List available commands |
| `STATUS` | Show BPM, connection, subscription, contact, and notify counters |
| `VERSION` | Show the firmware version |
| `BPM 120` | Set the simulated rate |
| `SET_BPM 120` | Alternate BPM command |
| `STEP 5` | Change the amount used by Buttons A and B |
| `INTERVAL 500` | Notify every 500 ms |
| `CONTACT ON` | Report body contact detected |
| `CONTACT OFF` | Report contact supported but not detected |
| `RESET` | Restore 90 BPM |

`CONTACT OFF` is particularly useful for verifying that FFT+ responds correctly when a sensor loses contact.

## Bluetooth protocol

| Item | UUID/value |
|---|---|
| Device name | `FFT-HRM-SIM` |
| Appearance | Heart Rate Sensor (`833`) |
| Heart Rate Service | `0x180D` |
| Heart Rate Measurement | `0x2A37`, Notify |
| Body Sensor Location | `0x2A38`, Read, Chest (`1`) |

The default 90 BPM packet is:

```text
06 5A
```

- `0x06` means sensor contact is supported and detected, using the 8-bit BPM format.
- `0x5A` is 90 in hexadecimal.

See [BLE protocol and testing](docs/PROTOCOL_AND_TESTING.md) for the complete two-board procedure.

## Project layout

```text
├── .github/workflows/ci.yml     Automated host tests
├── src/main.cpp                 Firmware, BLE server, controls, and display
├── include/hrm_sim_core.h       BPM limits and packet encoder
├── tests/                       Host regression and syntax tests
├── scripts/                     Build, upload, copy, and validation helpers
├── docs/                        Protocol, build, and validation notes
└── platformio.ini               Pinned micro:bit V2 build environment
```

## Validation

The included Python regression suite currently passes all five tests:

```powershell
py -3.13 -m pytest -q
```

Host-side packet encoding and source regression checks have passed. The maintainer has also confirmed a successful build, physical flash, and live test on BBC micro:bit V2 hardware. GitHub Actions repeats the host-side Python and C++ checks for every push and pull request.

## Contributing

Issues, test reports, documentation improvements, and focused pull requests are welcome. Please read [CONTRIBUTING.md](CONTRIBUTING.md) before submitting a change.

## License

Released under the [MIT License](LICENSE.txt). Use it, learn from it, modify it, and share what you build.

---

<sub>README artwork consists of original project illustrations created for this repository; it is not official product photography. BBC micro:bit and micro:bit are trademarks of the Micro:bit Educational Foundation. This independent project is not endorsed by the Foundation.</sub>
