# Contributing

Thanks for helping improve the FFT+ Heart Rate Monitor Simulator.

## Good contributions

- Reproducible micro:bit V2 hardware test results
- Compatibility reports from BLE Heart Rate Service clients
- Focused bug fixes with a clear explanation
- Packet-encoding and boundary-condition tests
- Build, flashing, and troubleshooting improvements
- Documentation corrections and accessibility improvements

## Development setup

Use Python 3.10–3.13. The pinned n-able toolchain does not currently support Python 3.14.

```powershell
py -3.13 -m pip install platformio pytest
py -3.13 -m pytest -q
py -3.13 -m platformio run
```

The host C++ packet test can also be built with a C++11 compiler:

```text
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude tests/hrm_sim_core_test.cpp -o hrm_sim_core_test
```

## Pull requests

1. Keep each pull request focused on one change.
2. Explain the problem, the proposed behavior, and how it was tested.
3. Run the host tests before submitting.
4. For firmware behavior changes, include the board revision and physical test results when possible.
5. Do not commit `.pio`, editor state, Python caches, credentials, or generated local logs.

## Safety and scope

This project generates synthetic heart-rate data for software testing. Contributions must not describe it as a physiological measurement device or a substitute for medical equipment. Bench-test warning thresholds without asking a participant to exceed a safety boundary.
