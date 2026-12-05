# Backend implementation notes

## SDL3
`SDLPlatform` initializes video/gamepad, owns the window, pumps events, and translates keyboard/gamepad input into engine Actions. `SDLRenderer2D` owns `SDL_Renderer`, BMP textures, a layer-sorted sprite queue, camera conversion, flips, rotation, VSync, clear and present.

## Box2D 3.1
`Box2DPhysicsWorld` owns `b2WorldId`, maps engine `BodyID` to opaque Box2D body IDs, creates filtered box shapes, steps with four substeps, exposes velocity/position, closest ray casts, and AABB overlap queries. Engine body IDs are stored as Box2D shape user data for query translation.

## miniaudio 0.11.21
`MiniaudioSystem` owns a high-level `ma_engine`. Engine `SoundHandle`s retain file paths and each playback creates an independent `ma_sound`, allowing overlapping one-shots. Voices can be explicitly stopped and master volume can be controlled.

## Dependency policy
The repository pins dependency tags through CMake FetchContent. They are third-party projects and are intentionally not copied into this source ZIP. The first configure requires internet access. CMake then builds them as part of the project.
