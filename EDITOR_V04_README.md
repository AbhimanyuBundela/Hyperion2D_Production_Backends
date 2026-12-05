# Hyperion2D v0.4 — Editor Foundation

## Build on Windows

Double-click `build_windows.bat` with Visual Studio 2022 C++ tools and internet access (CMake FetchContent downloads SDL3, Box2D, miniaudio, Dear ImGui docking and stb).

Open `build/Editor/Release/Hyperion2DEditor.exe`. SDL3.dll is copied beside the editor by CMake.

## First project (no C++ required)

1. In **Project Manager**, set Project folder to `C:\Games\My2DGame` (choose any writable folder), set New project name to `My2DGame`, and click **Create Project**.
2. In **Assets**, enter an absolute path to a `.png`, `.jpg`, `.jpeg`, or `.bmp` and click **Import Texture**. The editor copies it into `Assets/` and records its persistent ID in `Project.h2d`.
3. Click **+ Add Entity** in Scene Hierarchy, then select it.
4. Select the imported asset and click **Assign Selected Asset** in Inspector, or drag the asset onto Inspector/Viewport.
5. Adjust Position and Size in Inspector, or drag the entity inside Scene Viewport.
6. Click **Save Project**. Close the editor, reopen it, enter the project folder and click **Open Project**. Assets and entity placements should reload.

## Scope / limitations

This is an **editor foundation**, not a finished Unity/Godot equivalent. The editor previews textures and persists scene entities, but the existing playable sample remains a separate hardcoded game. Runtime scene serialization integration, prefab system, undo/redo, tilemap painting, audio assignment, cooked asset builds, thumbnails, transform gizmos and Play-in-Editor are future work. Rotation is persisted but not yet applied in the editor preview. The asset import currently uses a source-path text field rather than an OS file-picker. The project format is a simple versioned text format, not JSON.

### Third-party dependencies

- SDL3 `release-3.2.22`
- Box2D `v3.1.0`
- miniaudio `0.11.21`
- Dear ImGui `docking` branch (editor-only)
- stb `master` (editor image decode)

The Dear ImGui/stb branches should be pinned to tested commits for a release. This source ZIP is not a fully vendored/offline build.

## Verification

`Editor/ProjectData.cpp` and `Editor/project_tests.cpp` were compiled with g++ C++20 and the project create/save/open/texture import test passed in the authoring container. The full GUI application was not compiled here because this container cannot access GitHub for dependencies. Run the Windows build and send any compiler errors for an exact fix.
