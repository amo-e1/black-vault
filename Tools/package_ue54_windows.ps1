#requires -Version 5.1
[CmdletBinding()]
param(
    [string]$EngineRoot = "",
    [string]$OutputDirectory = "",
    [switch]$Launch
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
        Test-Path (Join-Path $_ "Engine\Build\BatchFiles\RunUAT.bat")
    } | Select-Object -First 1
}

if ([string]::IsNullOrWhiteSpace($EngineRoot)) {
    throw "Unreal Engine 5.4 was not found. Install UE 5.4, then pass -EngineRoot with its install folder."
}

$RunUAT = Join-Path $EngineRoot "Engine\Build\BatchFiles\RunUAT.bat"
if (-not (Test-Path $RunUAT)) {
    throw "RunUAT.bat was not found under EngineRoot: $EngineRoot"
}

if ([string]::IsNullOrWhiteSpace($OutputDirectory)) {
    $OutputDirectory = Join-Path $ProjectRoot "Builds\Windows"
}
$OutputDirectory = [System.IO.Path]::GetFullPath($OutputDirectory)
New-Item -ItemType Directory -Force -Path $OutputDirectory | Out-Null

Write-Host "BLACK VAULT - local Windows package" -ForegroundColor Cyan
Write-Host "Project: $ProjectFile"
Write-Host "Engine:  $EngineRoot"
Write-Host "Output:  $OutputDirectory"
Write-Host "This builds a private local Development package; it does not publish or deploy anything."

$arguments = @(
    "BuildCookRun",
    "-project=$ProjectFile",
    "-noP4",
    "-platform=Win64",
    "-clientconfig=Development",
    "-build",
    "-cook",
    "-stage",
    "-pak",
    "-archive",
    "-archivedirectory=$OutputDirectory",
    "-utf8output"
)

& $RunUAT @arguments
if ($LASTEXITCODE -ne 0) {
    throw "Packaging failed with exit code $LASTEXITCODE. Review the Unreal output above."
}

$Executable = Get-ChildItem -Path $OutputDirectory -Filter "BlackVault.exe" -File -Recurse |
    Select-Object -First 1

if (-not $Executable) {
    throw "Unreal reported success, but BlackVault.exe was not found under $OutputDirectory."
}

Write-Host "Package ready: $($Executable.FullName)" -ForegroundColor Green
if ($Launch) {
    Start-Process -FilePath $Executable.FullName -WorkingDirectory $Executable.DirectoryName
} else {
    Write-Host ("To launch it, run: " + $Executable.FullName)
}
