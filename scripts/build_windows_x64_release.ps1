param(
    [string]$Configuration = "Release",
    [string]$Platform = "x64"
)

Write-Host "Assumes solution generated; run scripts/generate.bat if needed"

# vs2022 writes a .sln, vs2026 a .slnx
$solution = Get-ChildItem -Path "build\rsc.sln*" -ErrorAction SilentlyContinue | Select-Object -First 1 -ExpandProperty FullName
if (-not $solution) {
    Write-Host "Solution not found: build\rsc.sln" -ForegroundColor Yellow
    Write-Host "Check premake5 output or run this script from repo root."
    exit 2
}

Write-Host "Building solution $solution ($Configuration|$Platform)..."
msbuild.exe $solution /m /p:Configuration=$Configuration /p:Platform=$Platform

Write-Host "Build finished."
