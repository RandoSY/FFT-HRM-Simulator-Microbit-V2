$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
Push-Location $root
try {
    py -3.13 -m pytest -q tests\test_project.py
    Write-Host "Python regression tests passed."
    Write-Host "The host C++ test is intended for a workstation with g++ or clang++ installed."
}
finally {
    Pop-Location
}
