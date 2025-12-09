#Requires -Version 5.1
[CmdletBinding()]
param(
    [string]$ArduinoCli = "arduino-cli",
    [switch]$SkipSpresense,
    [switch]$SkipEsp8266,
    [switch]$SkipImu
)

$ErrorActionPreference = "Stop"

if (-not (Get-Command $ArduinoCli -ErrorAction SilentlyContinue)) {
    throw "Cannot find '$ArduinoCli'. Install arduino-cli and make sure it is on PATH or pass -ArduinoCli."
}

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot ".." )).Path

$spresenseFqbn = if ($env:SPRESENSE_FQBN) { $env:SPRESENSE_FQBN } else { "SPRESENSE:spresense" }
$spresenseSubFqbn = if ($env:SPRESENSE_SUB_FQBN) { $env:SPRESENSE_SUB_FQBN } else { $spresenseFqbn }
$esp8266Fqbn = if ($env:ESP8266_FQBN) { $env:ESP8266_FQBN } else { "esp8266:esp8266:nodemcuv2" }
$imuFqbn = if ($env:IMU_FQBN) { $env:IMU_FQBN } else { "arduino:avr:nano" }

function Invoke-SketchBuild {
    param(
        [string]$Label,
        [string]$SketchPath,
        [string]$Fqbn
    )

    if (-not (Test-Path $SketchPath)) {
        Write-Warning "Skip $Label, path not found: $SketchPath"
        return
    }

    Write-Host "=== $Label ===" -ForegroundColor Cyan
    & $ArduinoCli compile --fqbn $Fqbn $SketchPath
    if ($LASTEXITCODE -ne 0) {
        throw "Build failed for $Label"
    }
}

if (-not $SkipSpresense) {
    $spresenseTargets = @(
        @{ Label = "Spresense Vision (semaseg_camera)"; Path = Join-Path $repoRoot "firmware/spresense/semaseg_camera"; Fqbn = $spresenseFqbn },
        @{ Label = "Spresense Player Core (yuru_player_core)"; Path = Join-Path $repoRoot "firmware/spresense/yuru_player_core"; Fqbn = $spresenseFqbn },
        @{ Label = "Spresense Conductor Main (sony_player_multicore/main/SONY_player)"; Path = Join-Path $repoRoot "firmware/spresense/sony_player_multicore/main/SONY_player"; Fqbn = $spresenseFqbn },
        @{ Label = "Spresense Conductor Subcore (sony_player_multicore/player_subcore)"; Path = Join-Path $repoRoot "firmware/spresense/sony_player_multicore/player_subcore"; Fqbn = $spresenseSubFqbn },
        @{ Label = "Spresense Conductor Vision Stub (sony_player_multicore/semaseg_camera)"; Path = Join-Path $repoRoot "firmware/spresense/sony_player_multicore/semaseg_camera"; Fqbn = $spresenseFqbn }
    )

    foreach ($target in $spresenseTargets) {
        Invoke-SketchBuild -Label $target.Label -SketchPath $target.Path -Fqbn $target.Fqbn
    }
}

if (-not $SkipEsp8266) {
    $espTargets = @(
        @{ Label = "ESP8266 UDP Bridge"; Path = Join-Path $repoRoot "firmware/esp8266/sony_udp_bridge"; Fqbn = $esp8266Fqbn },
        @{ Label = "ESP8266 WiFi UDP Client"; Path = Join-Path $repoRoot "firmware/esp8266/wifi_udp_client"; Fqbn = $esp8266Fqbn }
    )

    foreach ($target in $espTargets) {
        Invoke-SketchBuild -Label $target.Label -SketchPath $target.Path -Fqbn $target.Fqbn
    }
}

if (-not $SkipImu) {
    $imuTargets = @(
        @{ Label = "IMU Node (mpu6050_basic)"; Path = Join-Path $repoRoot "firmware/imu-node/mpu6050_basic"; Fqbn = $imuFqbn }
    )

    foreach ($target in $imuTargets) {
        Invoke-SketchBuild -Label $target.Label -SketchPath $target.Path -Fqbn $target.Fqbn
    }
}

Write-Host "Build complete" -ForegroundColor Green
