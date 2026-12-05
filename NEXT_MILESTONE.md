# Hyperion2D 0.3 - Playable Vertical Slice

This milestone upgrades the verified SDL3 + Box2D + miniaudio backend build into an immediately playable engine test.

## Controls
- A / D or Left / Right: move
- Space: jump (includes coyote time and jump buffering; releasing early shortens the jump)
- Escape: quit

## What you should see
A dark-blue test stage with a floor, three platforms, a colored player rectangle, a camera that follows with horizontal look-ahead, and a simple top-left state bar. The player is green while grounded and amber while airborne.

## Production fixes in this milestone
- SDL3.dll is copied automatically beside the game and test executables after every Windows build.
- build_windows.bat discovers Visual Studio 2022 Community's bundled CMake when cmake is not on PATH.
- The batch file pauses on success or failure when double-clicked.
- MSVC CRT selection is made consistently from the root CMake project.
- Camera world/screen conversion and resize-aware drawable viewport are implemented.
- Renderer supports colored debug/gameplay rectangles in both world and screen space.
- Physics API exposes linear velocity and fixed-rotation bodies.

## Build
Double-click build_windows.bat, or from PowerShell:

    .\build_windows.bat

Then run:

    .\build\Game\Release\Hyperion2DGame.exe
