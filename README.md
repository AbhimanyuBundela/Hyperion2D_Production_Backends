# Hyperion2D

Hyperion2D is a 2D game engine and editor built with C++. It includes a real-time game runtime, a visual scene editor, a separate scene preview application, and engine systems for rendering, physics, input, audio, assets, and world entities.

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

### Scene preview

- Launch the saved project in a separate preview application from the editor.
- Load project textures and entity transforms from the saved project.
- Simulate configured Box2D rigid bodies and colliders.
- Run player movement and jumping for entities with the Player Controller component.
- Fixed-step physics simulation.
- Follow-player camera with smoothing.
- Toggle between follow-camera and free-camera behavior.
- Zoom the view with the mouse wheel.

## Applications

The repository builds three main applications:

- **Hyperion2DGame** — the playable engine sample demonstrating physics-based character movement and jumping.
- **Hyperion2DEditor** — the visual project and scene editor.
- **Hyperion2DPreview** — the standalone runtime used to preview editor-authored scenes.

## Build

### Requirements

- CMake
- A C++ compiler with C++20 support
- Git
- Ninja or an available native build system
- Internet access for the first configure, so CMake can retrieve the third-party dependencies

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

## Getting started with the editor

1. Build the repository and launch **Hyperion2DEditor**.
2. In Project Manager, choose a project folder and name, then select **Create Project**. To continue an existing project, enter its folder and select **Open Project**.
3. In the Assets panel, enter the path to a BMP, PNG, JPG, or JPEG image and select **Import Texture**.
4. Add an entity in Scene Hierarchy.
5. Select the imported asset and assign it in Inspector, or drag the asset into the scene viewport.
6. Edit the entity's transform and components in Inspector. You can also move entities by dragging them in the viewport.
7. Select **Save Project** to persist your changes.
8. Select **Play Scene** to save and launch the project in Hyperion2DPreview.

Projects contain a `Project.h2d` file and an `Assets` directory. Imported texture files are copied into the project so the project can refer to them using project-relative paths.

## Controls

### Playable game sample

- **A / Left Arrow** — move left
- **D / Right Arrow** — move right
- **Space** — jump
- **Escape** — close the sample

The game sample also accepts gamepad D-pad movement and the south face button for jumping.

### Scene preview

- **A / D** — move the player
- **Space** — jump
- **F** — toggle player-follow camera
- **Mouse wheel** — zoom
- **Arrow keys** — move the player while following; pan the camera in free-camera mode
- **Escape** — close the preview

## Architecture

The engine exposes backend-independent interfaces for rendering, physics, audio, and platform input. SDL3, Box2D, and miniaudio are implemented behind those interfaces, keeping game-facing code separate from the underlying libraries.

The editor and preview are separate applications. The editor manages project data and scene authoring; the preview loads the saved project and runs its supported physics and player-controller components.

## Current scope

The editor and preview provide project management, texture-based scene authoring, component configuration, and a basic physics-driven scene runtime. The repository is an actively developed engine foundation; features listed above describe the functionality currently present in the source.
