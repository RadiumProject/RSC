@echo off
setlocal
pushd %~dp0\.. || (echo Failed to change directory & exit /b 1)

rem the premake action to run, vs2026 unless another one is given: generate.bat vs2022
set "ACTION=%~1"
if "%ACTION%"=="" set "ACTION=vs2026"

echo Updating git submodules...
git submodule update --init --recursive

echo Generating the %ACTION% solution...
tools\premake5.exe %ACTION%
if errorlevel 1 (
  echo premake5 failed.
  popd
  exit /b 2
)

popd
echo Generation complete.
