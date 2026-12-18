# Hyperion2D

Hyperion2D is a 2D game engine and visual scene editor built with C++. It provides a real-time game runtime, in-editor scene simulation, and engine systems for rendering, physics, input, audio, assets, and world entities.

## Features

### 2D engine

- SDL3-based window, platform, and event management.
- Hardware-accelerated 2D rendering with layered draw queues.
- Camera transforms with world-to-screen and screen-to-world conversion.
- Sprite rendering with rotation, flipping, tinting, and alpha.
- Rectangle rendering for world-space and screen-space elements.
- Texture loading and managed texture handles.
- Box2D-backed physics with static, dynamic, and kinematic bodies.
- Box colliders, friction, restitution, sensors, and collision filtering.
- Physics stepping, velocity and position queries, ray casts, and overlap queries.
- Action-based input with pressed, held, and released states.
- Keyboard and gamepad input support.
- miniaudio-backed sound loading and one-shot playback.
- Independent overlapping sound voices, voice stopping, master volume control, and completed-voice cleanup.
- Entity and transform management with generation-aware entity handles.
- Asset registry with stable IDs and path lookup.
- Event subscription and publishing utilities.
- Basic animation clip and frame-timing data structures.

### Character movement

- Physics-backed 2D character motor.
- Ground detection through physics ray casts.
- Configurable movement speed and ground/air acceleration.
- Jump buffering and coyote time.
- Variable jump height.
- Maximum fall-speed control.

### Visual scene editor

- Create and open projects from folders.
- Save and reload project data and scene entities.
- Import BMP, PNG, JPG, and JPEG textures into a project asset folder.
- Browse imported assets and preview selected textures.
- Create, select, and delete scene entities.
- Assign textures to entities or drag assets into the scene.
- Edit entity names, positions, sizes, and rotation.
- Configure Sprite Renderer, Camera, Rigidbody, Box Collider, and Player Controller properties.
- Configure physics body type, gravity scale, damping, friction, restitution, and sensor state.
- Configure player movement speed and jump impulse.
- Arrange entities directly in the scene viewport.
- Preserve scene aspect ratio when the viewport is resized.
- Zoom the scene view with the mouse wheel.
- Convert screen and world coordinates for accurate selection and entity placement.

### In-editor scene runtime

- Start, pause, resume, step, and stop scene simulation without leaving the editor.
- Run physics on a runtime copy of the authored scene.
- Keep saved editor data unchanged during simulation.
- Simulate configured Box2D rigid bodies and colliders.
- Run player movement and jumping for entities with the Player Controller component.
- Fixed-step physics simulation.
- Smooth camera tracking using Camera2D or Player Controller entities.
- Clamp camera movement to scene boundaries.
- Fit the scene to the available viewport while preserving its aspect ratio.
- Zoom the runtime view with the mouse wheel.

## Applications

- **Hyperion2DGame** — playable engine sample demonstrating physics-based character movement and jumping.
- **Hyperion2DEditor** — visual project editor and in-editor scene runtime.
- **Hyperion2DPreview** — standalone scene preview application.

## Build

### Requirements

- CMake
- A C++ compiler with C++20 support
- Git
- Ninja or an available native build system
- Internet access for the first configure, so CMake can retrieve third-party dependencies

### Configure and build

From the repository root:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

To build without the visual editor:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DH2D_BUILD_EDITOR=OFF
cmake --build build
```

To build without tests:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DH2D_BUILD_TESTS=OFF
cmake --build build
```

CMake retrieves SDL3, Box2D, miniaudio, Dear ImGui, and stb as build dependencies. Dear ImGui and stb are used by the editor; the game runtime does not link Dear ImGui.

### Run the applications

Executable locations depend on the selected generator and build configuration. With a single-configuration Ninja Release build:

```bash
./build/Game/Hyperion2DGame
./build/Editor/Hyperion2DEditor
./build/Editor/Hyperion2DPreview <project-folder>
```

On Windows with a multi-configuration Visual Studio generator, executables are placed under the corresponding configuration directory, such as `build\\Game\\Release` and `build\\Editor\\Release`.

## Getting started

1. Build the repository and launch **Hyperion2DEditor**.
2. In Project Manager, choose a project folder and name, then select **Create Project**. To continue an existing project, enter its folder and select **Open Project**.
3. In the Assets panel, enter the path to a BMP, PNG, JPG, or JPEG image and select **Import Texture**.
4. Add an entity in Scene Hierarchy.
5. Select the imported asset and assign it in Inspector, or drag the asset into the scene viewport.
6. Edit the entity's transform and components in Inspector. You can also move entities by dragging them in the viewport.
7. Select **Save Project** to persist your changes.
8. Select **Play** in the editor toolbar to run the scene. Use **Pause**, **Resume**, **Step**, and **Stop** to control simulation.

Projects contain a `Project.h2d` file and an `Assets` directory. Imported texture files are copied into the project so the project can refer to them using project-relative paths.

## Controls

### Playable game sample

- **A / Left Arrow** — move left
- **D / Right Arrow** — move right
- **Space** — jump
- **Escape** — close the sample

The game sample also accepts gamepad D-pad movement and the south face button for jumping.

### Editor scene runtime

- **A / Left Arrow** — move left
- **D / Right Arrow** — move right
- **Space** — jump
- **Mouse wheel** — zoom the scene viewport

## Architecture

The engine exposes backend-independent interfaces for rendering, physics, audio, and platform input. SDL3, Box2D, and miniaudio are implemented behind those interfaces, keeping game-facing code separate from the underlying libraries.

The editor manages project data and scene authoring. Its runtime creates a separate simulation copy, so stopping a scene discards runtime changes and restores the authored editor scene.

## Current scope

The engine provides core 2D rendering, physics, input, audio, character movement, project management, texture-based scene authoring, and an in-editor physics-driven scene runtime.