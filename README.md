# Hyperion2D 0.3 — Playable Vertical Slice

This repository is the next milestone after the verified production-backend build. See `NEXT_MILESTONE.md` for controls and expected output.

# Hyperion2D 0.2 - Production Backends

C++20 2D engine baseline with real SDL3 platform/render/input, Box2D 3.1 physics, and miniaudio playback backends.

## Dependencies
CMake fetches pinned upstream releases on first configure:
- SDL 3.2.22
- Box2D 3.1.0
- miniaudio 0.11.21 (single header)

## Build
```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/Game/Hyperion2DGame --smoke
```
On Windows with Visual Studio, omit `-G Ninja` if desired and run `build\\Game\\Release\\Hyperion2DGame.exe`.

## Controls
A/Left and D/Right: movement actions; W/S or arrows: vertical actions; Space: Jump; J/Left Ctrl: Fire; C: Crouch; Esc: Pause. Basic gamepad D-pad + south/west buttons are mapped.

## Architecture
Game code sees Renderer2D, PhysicsWorld2D, AudioSystem and InputSystem. SDL3, Box2D and miniaudio are confined to backend implementation files.

## Asset notes
The SDL backend currently loads BMP directly through `LoadTextureBMP`. A production asset cooker/PNG pipeline is a later engine subsystem, not hidden inside this backend. The audio backend accepts formats supported by miniaudio through `LoadSound`.
