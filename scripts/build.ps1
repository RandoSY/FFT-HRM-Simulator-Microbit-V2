$ErrorActionPreference = "Stop"
Push-Location (Split-Path -Parent $PSScriptRoot)
try {
    py -3.13 -m platformio run
}
finally {
    Pop-Location
}
