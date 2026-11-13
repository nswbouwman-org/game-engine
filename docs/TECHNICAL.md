# Technical guide

This page is the map of the repository for someone joining the engine. The class diagram in `game-engine-architecture.puml` is the picture. This file is how the pieces are used for US01 Level / Regio.

## Layers

Game code sees only `engine/include`. That folder has no SFML headers. `engine/src` is private: the facades, the service locator and the SFML calls live there. CMake enforces the split. `include` is a public include directory and `src` is private. SFML and nlohmann-json are linked privately, so a `#include <SFML/Graphics.hpp>` in the game fails.

| Folder | What belongs there |
| --- | --- |
| `engine/include/engine/core` | `Point`, `Color`, `Rect`, `Clock`, `Logger` |
| `engine/include/engine/world` | `Scene`, `SceneManager`, `GameObject`, `Transform`, `Camera`, `Component` |
| `engine/include/engine/components` | `Sprite`, `BoxCollider`, `BehaviourScript`, `ScriptRegistry` |
| `engine/include/engine/level` | `LevelLoader`, `SpawnPoint` |
| `engine/include/engine/input` | `Keyboard`, `KeyCode` |
| `engine/src/facades` | `IRenderFacade`, `IInputFacade`, `IAudioFacade` and the SFML classes |
| `engine/src/services` | `ServiceLocator` |
| `game/src` | Validation-game scripts only |
| `game/assets/levels` | JSON levels |

The output folders match that split. The static library is written under `engine/` inside the build tree. `game.exe` is written under `game/`.

## Frame

`Engine::Run` does one frame in this order:

1. `Clock::Tick` measures the frame and clamps it to 50 ms.
2. `InputFacade::Poll` reads the window.
3. The active scene updates. A component gets `OnStart` once, then `OnUpdate`.
4. The scene background is cleared and sprites are drawn, sorted by world Y so lower objects appear in front.
5. The window is presented.

Closing the window or pressing Escape leaves the loop. `Shutdown` drops the scene before the facades, so a level can stop its music while audio still exists.

`Engine::Init` sets the process working directory to the folder that contains the executable. Level and texture paths are relative to that folder. The post-build step copies `game/assets` next to `game.exe`.

## Coordinates

The origin is the top-left of the world. X grows right, Y grows down. Units are pixels. Rotation is degrees clockwise around the sprite center. Scale starts at `(1, 1)`. A child's world position is its local position, scaled and rotated by the parent, then added to the parent's world position.

## Level file

`LevelLoader` accepts versions 0 and 1. A missing version is version 0. A newer version is refused with an error that contains the path and the reason. The same happens for a missing file, a directory, or text that is not JSON. Nothing is thrown to the caller.

Version 0 is objects only. Version 1 adds `settings`:

| Field | Meaning |
| --- | --- |
| `settings.music` | Path of a looping track, played when the scene loads. An empty path plays nothing. |
| `settings.background` | Clear color, channels from 0 to 1. Copied onto the camera as well. |
| `settings.spawnPoints` | Named points. A spawn named `player` moves the root object tagged `Player`. |

An object may contain `name`, `tag`, `active`, `position`, `rotation`, `scale`, `components` and `children`. `type` is `GameObject` or `Camera`. A camera may set `zoom`.

Components used by this story:

| `type` | Fields |
| --- | --- |
| `Sprite` | `texture` (required), optional `tint` |
| `BoxCollider` | `width`, `height`, optional `offset`. The box is centered on the object. |
| `Script` | `name` of a script registered in `ScriptRegistry`. Other keys are passed to `SetProperty` as text. |

Unknown component types and unknown script names are warnings. The rest of the file still loads. A sprite without a texture, or a component without a type, fails the file.

`SceneManager::LoadScene` takes a level name or a path. `forest` resolves to `assets/levels/forest.json`. A path that already exists is used as-is. On failure the previous scene stays active.

A new level does not need a new C++ type. Add a JSON file, point it at the existing sprites, and register no new code unless you want a new behaviour. The validation game already registers `PlayerController` and `CameraFollow`.

## Adding a script

1. Subclass `engine::BehaviourScript` in `game/src`.
2. Read tuning values in `SetProperty`. Read other components in `OnStart`, not in the constructor.
3. Register the name in `game/src/main.cpp` before `LoadScene`.
4. Put `{ "type": "Script", "name": "YourScript" }` on an object in the level file.

`PlayerController` is the example. It moves the transform and, if the player has a `BoxCollider`, refuses a step that would overlap another active box. Flowers have no collider, so the player walks over them.

## Adding an engine component

1. Add the header under `engine/include/engine/components` and derive from `Component`.
2. Put the `.cpp` in `engine/src/components` and list it in `engine/CMakeLists.txt`.
3. If it needs SFML, call a facade from `ServiceLocator`. Do not include SFML in the public header.
4. Teach `LevelLoader` the new `type` string if it should be placeable from a level file.
5. Show it in the validation game.

`ServiceLocator` stores raw pointers. `Engine` owns the facades. Ask for a service in `OnStart` or later, not from a component constructor.

## Libraries on this branch

| Library | Role |
| --- | --- |
| SFML 3 | Window, sprites, keyboard, music. Used only inside `engine/src/facades`. |
| nlohmann-json | Level files. Used only inside `LevelLoader.cpp`. |

Box2D and libtcod are the chosen physics and navigation libraries. They are not linked on this branch. `BoxCollider` is the footprint a level file stores so the player can walk around obstacles until the physics story owns that.

## Tests

`tests/level_loader_tests.cpp` builds a scene from JSON without opening a window. It checks parent and child positions, sprite and collider fields, spawn points, version 0 files, a missing file and a broken file. `ctest` runs that executable. The workflow `.github/workflows/validate.yml` does the same on Windows.

## Where the next stories go

Scenes with a menu, input actions, the FPS overlay, time scale, HUD, animation, saving, audio mixing, navigation and the physics world each extend a package that is already named in the class diagram. Keep new library calls behind a facade in `engine/src`, and keep the validation game as the place where a reviewer can see the feature.
