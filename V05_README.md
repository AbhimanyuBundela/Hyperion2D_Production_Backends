# Hyperion2D v0.5 — Editor to Playable Scene

## New capability
Scenes created in the editor can be launched in **Hyperion2DPreview** without changing or recompiling C++ source. The preview reads the saved `Project.h2d` and loads project textures via the same asset IDs as the editor. This is an isolated runtime process, not in-editor embedded play mode.

## How to use
1. Run `build_windows.bat` and launch `build/Editor/Release/Hyperion2DEditor.exe`.
2. Create/open a project, import PNG/JPG/BMP textures, add entities, assign textures, arrange them in the viewport.
3. Click **Play Scene** on the top menu bar. The editor saves first, then launches `Hyperion2DPreview.exe`.
4. In preview, use **WASD/arrows** to pan, **mouse wheel** to zoom, and **Esc** to exit.
5. Change the scene in the editor, click Play Scene again, and see the saved changes.

## Scope and limitations
- v0.5 preview is a **scene renderer**, not a gameplay scripting/physics simulation. Editor-authored entities have visual transforms and textures only.
- `Project.h2d` remains the v0.4 serialization format, preserving project compatibility.
- There is one scene per project currently. Multiple scene files, scene assets, undo/redo, prefab instances, component inspection, asset cooking and game packaging remain later milestones.
- The preview runs as a separate process and does not hot-reload edits until restarted.
- Windows uses the existing Visual Studio CMake setup. SDL3, Box2D, miniaudio, Dear ImGui and stb are still fetched from upstream on the first configure; an internet connection is required.
