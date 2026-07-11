# Build and flash

## Requirements

- Windows 11
- Python 3.13
- PlatformIO Core
- BBC micro:bit V2.21 connected through a data-capable USB cable

## Build

```powershell
Remove-Item -Recurse -Force .pio -ErrorAction SilentlyContinue
py -3.13 -m platformio run
```

Output:

```text
.pio\build\fft_hrm_sim_microbit_v2\firmware.hex
```

## Upload through CMSIS-DAP

Close serial monitors and debugger sessions first:

```powershell
py -3.13 -m platformio run -t upload
```

## DAPLink mass-storage upload

If OpenOCD reports CMSIS-DAP command mismatch or NVMC erase errors, copy the built HEX to the `MICROBIT` drive:

```powershell
$hex = Resolve-Path ".pio\build\fft_hrm_sim_microbit_v2\firmware.hex"
$microbit = Get-Volume -FileSystemLabel MICROBIT | Select-Object -First 1
Copy-Item $hex.Path "$($microbit.DriveLetter):\firmware.hex"
```
