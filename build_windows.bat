@echo off
setlocal EnableExtensions
cd /d "%~dp0"
title Hyperion2D Build

echo ============================================================
echo  Hyperion2D - Windows Build
echo ============================================================
echo.

where cmake >nul 2>nul
if errorlevel 1 (
  set "VS_CMAKE=C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
  if exist "%VS_CMAKE%" (
    set "CMAKE=%VS_CMAKE%"
  ) else (
    echo [ERROR] CMake was not found in PATH or the standard VS 2022 Community location.
    echo Install "C++ CMake tools for Windows" in Visual Studio Installer.
    goto :fail
  )
) else (
  set "CMAKE=cmake"
)

"%CMAKE%" -S . -B build -A x64
if errorlevel 1 goto :fail
"%CMAKE%" --build build --config Release --parallel
if errorlevel 1 goto :fail
"%CMAKE%" --build build --config Release --target Hyperion2DTests
if errorlevel 1 goto :fail
"%CMAKE%" -E env "PATH=%PATH%" ctest --test-dir build -C Release --output-on-failure
if errorlevel 1 goto :fail

echo.
echo ============================================================
echo  BUILD SUCCESSFUL
echo  Editor: build\Editor\Release\Hyperion2DEditor.exe
  Game: build\Game\Release\Hyperion2DGame.exe
echo  SDL3.dll is deployed automatically beside the executable.
echo ============================================================
echo.
if /I "%~1"=="--no-pause" exit /b 0
pause
exit /b 0

:fail
echo.
echo ============================================================
echo  BUILD FAILED - review the error above.
echo ============================================================
echo.
if /I "%~1"=="--no-pause" exit /b 1
pause
exit /b 1
