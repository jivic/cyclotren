# Spustí dostupné lokálne kontroly pre CycloTren (Windows PowerShell)
$ErrorActionPreference = "Stop"

Write-Host "=== 1. WebUI & Secrets Contract Tests ==="
node tests/integration/test_webui_contract.mjs

Write-Host "=== 2. C++ Core Tests (g++) ==="
if (Get-Command g++ -ErrorAction SilentlyContinue) {
    $core = @(
        "src/firmware/lib/cyclotren_core/SensorProcessor.cpp",
        "src/firmware/lib/cyclotren_core/SessionManager.cpp",
        "src/firmware/lib/cyclotren_core/ProtocolCodec.cpp",
        "src/firmware/lib/cyclotren_core/HeartRateProcessor.cpp"
    )
    New-Item -ItemType Directory -Force -Path "build/tests" | Out-Null
    Get-ChildItem -Path "tests/unit/*.cpp", "tests/integration/*.cpp" | ForEach-Object {
        $out = "build/tests/$($_.BaseName).exe"
        & g++ -std=c++17 -Wall -Wextra -Werror -I src/firmware/lib/cyclotren_core $_.FullName @core -o $out
        & $out
    }
} else {
    Write-Warning "g++ nie je nainstalovany - C++ testy preskocene (bezia v CI)."
}

Write-Host "=== 3. PlatformIO Firmware Build ==="
if (Get-Command pio -ErrorAction SilentlyContinue) {
    pio run -d src/firmware -e d1_mini
    pio run -d src/firmware -e d1_mini -t buildfs
} else {
    Write-Warning "PlatformIO (pio) nie je nainstalovany - firmware build preskoceny (bezi v CI)."
}
