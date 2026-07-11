$ErrorActionPreference = "Stop"
Push-Location (Split-Path -Parent $PSScriptRoot)
try {
    $hex = Resolve-Path ".pio\build\fft_hrm_sim_microbit_v2\firmware.hex"
    $microbit = Get-Volume -FileSystemLabel MICROBIT | Select-Object -First 1
    if (-not $microbit) { throw "MICROBIT drive not found." }
    $destination = "$($microbit.DriveLetter):\firmware.hex"
    Copy-Item $hex.Path $destination
    Write-Host "Copied $($hex.Path) to $destination"
}
finally {
    Pop-Location
}
