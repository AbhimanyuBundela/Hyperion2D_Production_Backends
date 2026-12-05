# Hyperion2D v0.6 — Component Scene Authoring and Runtime Physics

This release upgrades the working v0.5 editor and preview. It preserves existing project and asset management, texture assignment, and viewport manipulation.

## Editor workflow

1. Run `build_windows.bat` from the project root, then launch `build/Editor/Release/Hyperion2DEditor.exe`.
2. Create a project or open an existing v0.5 project (the v0.5 format is supported).
3. Create a ground entity. Set Position (100, 600), Size (900, 70), enable Rigidbody2D (Static) and BoxCollider2D.
4. Create a player entity. Set Position (250, 300), Size (48, 64), enable Rigidbody2D (Dynamic), BoxCollider2D and PlayerController2D. Set Move Speed and Jump Impulse.
5. Optionally import textures and assign them using the Assets panel.
6. Save and click **Play Scene**. The preview uses the saved project, initializes Box2D, and runs at fixed 60 Hz with 4 substeps.
7. A/D or arrow keys move the player; Space jumps; Esc closes the preview. If a PlayerController2D exists, the arrow keys also affect camera movement; use A/D for player movement.

## Data compatibility

`Project.h2d` now writes `H2D_PROJECT_2` records with per-entity component flags and physics properties. Existing `H2D_PROJECT_1` projects can still be opened. **Back up your v0.5 project before saving in v0.6**, because v0.5 cannot read v0.6's new format.

## Scope / limitations

- Components are stored directly on each entity in v0.6, rather than a fully extensible ECS or dynamic component registry.
- Collider dimensions follow the entity's width and height. No independent collider offset/shape editing yet.
- Jump uses a short ground ray and low vertical speed as a basic prototype. It is not a robust character controller, and it can respond imperfectly to slopes, platforms or sensors.
- No undo/redo, prefab pipeline, tilemaps, scripting, asset cooking, or packaged game export yet.
- Runtime physics currently runs in a separate preview window, not embedded Play-in-Editor.
- v0.6 GUI and Box2D build requires Windows verification; project serialization test was compiled and run locally.
