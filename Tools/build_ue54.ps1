[CmdletBinding()]
param(
    [string]$EngineRoot = ""
)

$ErrorActionPreference = "Stop"
$ProjectRoot = Split-Path -Parent $PSScriptRoot
$ProjectFile = Join-Path $ProjectRoot "BlackVault.uproject"

if (-not (Test-Path $ProjectFile)) {
    throw "BlackVault.uproject was not found at: $ProjectFile"
}

$candidates = @(
    "D:\Epic Games\UE_5.4",
    "D:\EpicGames\UE_5.4",
    "C:\Program Files\Epic Games\UE_5.4",
    "C:\Epic Games\UE_5.4"
)

if ([string]::IsNullOrWhiteSpace($EngineRoot)) {
    $EngineRoot = $candidates | Where-Object {
        Test-Path (Join-Path $_ "Engine\Build\BatchFiles\Build.bat")
    } | Select-Object -First 1
}

if ([string]::IsNullOrWhiteSpace($EngineRoot)) {
    Write-Host "Unreal Engine 5.4 was not found in the common install folders." -ForegroundColor Yellow
    Write-Host "Run this script with -EngineRoot pointing to your UE_5.4 folder."
    Write-Host "Example: .\Tools\build_ue54.ps1 -EngineRoot 'D:\Epic Games\UE_5.4'"
    exit 2
}

$BuildBat = Join-Path $EngineRoot "Engine\Build\BatchFiles\Build.bat"
if (-not (Test-Path $BuildBat)) {
    throw "Build.bat was not found under EngineRoot: $EngineRoot"
}

Write-Host "Project: $ProjectFile"
Write-Host "Engine:  $EngineRoot"
Write-Host "Target:  BlackVaultEditor Win64 Development"
Write-Host "Building..."

& $BuildBat "BlackVaultEditor" "Win64" "Development" $ProjectFile "-WaitMutex" "-NoHotReloadFromIDE"
if ($LASTEXITCODE -ne 0) {
    throw "Unreal build failed with exit code $LASTEXITCODE. Review the compiler output above."
}

Write-Host "Build succeeded. Open BlackVault.uproject in Unreal Engine 5.4 and press Play." -ForegroundColor Green
