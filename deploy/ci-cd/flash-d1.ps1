# Nahrá firmware a LittleFS Web UI do WeMos D1 WiFi (ESP8266) cez USB
$ErrorActionPreference = "Stop"

$secretsPath = "src/firmware/include/secrets.h"
if (-not (Test-Path $secretsPath)) {
    Write-Error "Chyba $secretsPath! Skopiruj secrets.example.h na secrets.h a nastav vlastne Wi-Fi heslo (min. 12 znakov)."
    exit 1
}

if (-not (Get-Command pio -ErrorAction SilentlyContinue)) {
    Write-Error "PlatformIO CLI (pio) nie je na PATH. Nainstaluj ho cez: pip install platformio"
    exit 1
}

Write-Host "=== 1/2 Nahravam firmware (d1_mini) ==="
pio run -d src/firmware -e d1_mini -t upload

Write-Host "=== 2/2 Nahravam LittleFS Web UI ==="
pio run -d src/firmware -e d1_mini -t uploadfs

Write-Host "Hotovo! Otvor seriovy monitor: pio device monitor -d src/firmware -b 115200"
