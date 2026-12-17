# Architecture

This document explains how the engine is structured and why. The class diagrams are in
[uml/](uml/README.md): `0-klassendiagram.png` is the full diagram, `1-overzicht.png` shows the layers,
and the others zoom in on one part.

## Four layers

```
 Game (validation app)         game/src            shows functionality of the engine
        |
 Public API                    engine/include/engine   Engine, Scene, GameObject, Component, Input, ...
        |                                          no library types at all
 Internal layer                engine/src          facade interfaces, ServiceLocator, EventQueue
        |
 Implementations               engine/src/facades  RenderFacade (SFML), PhysicsFacade (Box2D), ...
        |                                          where the engine includes its libraries
 SFML / Box2D / libtcod / nlohmann-json
```

Each engine layer uses only the layer below it. The public API does not expose the libraries,
so game code written against that API does not change when a library is replaced.
The game project itself may include a library; nothing checks `game/src`.

**How do we enforce that?**
- The headers in `engine/include/engine` are the public API, and the only engine headers the game and the game developer gets. `game.vcxproj` adds `engine/include` to the include path, so game code writes `<engine/...>`. An `#include "facades/RenderFacade.h"` from the game therefore does not compile.
- `tools/check-public-headers.ps1` fails if `engine/include` includes SFML, Box2D, libtcod, nlohmann, or Catch2. It runs on every pull request.
- `Engine.h` knows the facades only as *forward declarations* (`class RenderFacade;`). The destructor of
  `Engine` lives in `Engine.cpp`, so `std::unique_ptr<RenderFacade>` only needs to be complete there.

## Patterns

### Facade with interface

Per library one small interface with only what the engine needs (Interface Segregation),
and one class that calls the library:

| Interface | Implementation | Library |
| --- | --- | --- |
| `IRenderFacade` | `RenderFacade` | SFML Graphics |
| `IInputFacade` | `InputFacade` | SFML Window |
| `IAudioFacade` | `AudioFacade` | SFML Audio |
| `IPhysicsFacade` | `PhysicsFacade` | Box2D |
| `INavigationFacade` | `NavigationFacade` | libtcod |
| `IJsonFacade` | `JsonFacade` | nlohmann-json |

Components know only the interface (Dependency Inversion). For example `Sprite::OnRender` calls
`IRenderFacade::DrawSprite` with a path and the Transform, and does not know that an `sf::Sprite` exists.
Spritesheet animation (`Animator`, JSON clips, frame events) is documented in [ANIMATION.md](ANIMATION.md).
Particle effects (`ParticleEmitter`: smoke, fire, explosion, rain, or your own settings) are documented in [PARTICLES.md](PARTICLES.md).
Using a different library means writing a new implementation of the same interface.

The library include belongs in that implementation, in `engine/src/facades`. `LevelLoader` and `SaveSystem` call `IJsonFacade`; only `JsonFacade` includes nlohmann-json. `KeyCode` is public, so it stays a plain enum and `InputFacade` maps the input library onto it.

Why no more PIMPL? With interfaces you write ordinary classes
(no `Impl` struct per class) and you can replace an implementation, for example with a
`NullAudioFacade` that plays nothing during tests.

### Service Locator

Components need access to the facades without passing pointers everywhere.
`Engine::Init` creates the facades (Engine owns them) and registers them:

```cpp
ServiceLocator::Provide<IAudioFacade>(m_audio.get());   // Engine::Init
auto* audio = ServiceLocator::Get<IAudioFacade>();      // in a component
```

The ServiceLocator lives in `engine/src`: the game developer does not use it; they use components
such as `AudioSource` and classes such as `Input`.

### Event Queue

Modules do not call each other directly. Physics puts a `CollisionEvent` on the `EventQueue`;
whoever is interested subscribes. `Dispatch` delivers the events once per frame.

In a script:

```cpp
class Coin : public engine::BehaviourScript
{
    void OnStart() override { SubscribeTo(engine::EventType::Collision); }
    void OnEvent(const engine::Event& event) override
    {
        const auto& collision = static_cast<const engine::CollisionEvent&>(event);
        // ...
    }
};
```

The script unsubscribes itself when it is cleaned up (destructor of `BehaviourScript`).

### Component model (like Unity)

A `GameObject` always has a `Transform` and a list of components. Behavior lives in components,
not in subclasses of GameObject. Custom behavior is written by the game developer in a `BehaviourScript`.

## Who owns what?

| Owner | Of | How |
| --- | --- | --- |
| `Engine` | facades, EventQueue, SceneManager, Clock | `std::unique_ptr` / member |
| `SceneManager` | the scene stack, top scene is active | `std::vector<std::unique_ptr<Scene>>` |
| `Scene` | **all** GameObjects, including children | `std::vector<std::unique_ptr<GameObject>>` |
| `GameObject` | its components | `std::vector<std::unique_ptr<Component>>` |

Parent and children are plain pointers without ownership. A `ServiceLocator` pointer likewise.
Result: nobody writes `new` or `delete`, and when switching scenes everything is cleaned up automatically.

## One frame

`Engine::Run`:

| # | Step | Why at this point |
| --- | --- | --- |
| 1 | `Clock::Tick` | measure deltaTime |
| 2 | `InputFacade::Poll` + engine hotkeys | input before game code, so a script can react in the same frame |
| 3 | `SceneManager::Update` → `OnStart`/`OnUpdate` | scripts set e.g. a velocity |
| 4 | Physics with fixed step (1/60 s, accumulator) | Box2D is stable with a fixed step; processes what scripts just set |
| 5 | `EventQueue::Dispatch` | collisions from step 4 still arrive in the same frame |
| 6 | Draw: world (camera) → UI (screen) → FPS / debug | the image shows this frame's state |
| 7 | `SceneManager::EndFrame` | clean up destroyed objects, then optionally switch scene |

Step 7 is why `Destroy` and `LoadScene` do not take effect immediately but at the end of the frame:
otherwise an object could disappear while another script or event still points to it.

## Coordinate conventions

| Topic | Convention |
| --- | --- |
| Origin | (0, 0) top-left, x right, y down |
| Unit in the API | pixels |
| Rotation | degrees, clockwise, around the center of the object |
| Box2D | meters; 1 meter = 32 pixels. Only `PhysicsFacade` converts this |
| Camera | the world position of the camera is placed at the center of the screen |
| UI | position in screen pixels, does not move with the camera |

## Levels (US01)

A region is one JSON file. `LevelLoader::Load` adds its objects to a scene: name, tag, transform, parent and child, `Sprite`, `BoxCollider` and `Camera`, plus the level name, version, music, background and spawn points. `LevelLoader::Save` writes that scene back in the same format and skips UI objects. Versions 0 and 1 are accepted. A missing or broken file is logged with the path and the reason, and the scene stays as it was.

`LevelLoader` talks to `IJsonFacade`. Only `JsonFacade` includes nlohmann-json. The validation game registers playable levels from `game/assets/levels/levels.json` (each entry points at a US01 JSON file such as `level1.json`). Each file is a region: objects, background, music and a spawn point. The in-game level editor (US105) lives under `engine/src/editor/` and is not part of the public API.

The placeholder character and prop sprites are BMP files, which have no alpha channel. Their empty pixels are pure magenta, `(255, 0, 255)`. `RenderFacade` turns that color transparent while loading the texture. PNG sprites, such as the menu logo, already carry a real alpha channel and are left alone.

## Saves (US11)

A save is a named slot for progress, statistics, unlocks and achievements. `SaveData` holds the values. `SaveSystem` only reads and writes a slot file into a `SaveData` you pass in, so two slots can be open at the same time. A getter returns its fallback when the key is missing or holds another type, so an integer and a fractional number stay distinct.

A missing file is a new empty `SaveData` and `Load` returns true. It does not create the file. A broken file, an unknown version or a value that does not match its type is logged with the path and the reason, and that `SaveData` stays as it was.

The directory defaults to `saves`. `SetDirectory` points tests and tools somewhere else. A slot name is 1 to 64 letters, digits, `_` or `-`, so a slot cannot leave that directory. The file is `<directory>/<slot>.json`.

Version 1 stores an `entries` list. Each entry has a `key`, a `type` (`int`, `number`, `string`, `bool`, `intList`, `numberList` or `stringList`) and a `value`. An empty list keeps its type. The internal `SaveDocument` helper reads and writes that schema through `IJsonFacade`. Only `JsonFacade` includes nlohmann-json.

The validation game has three slots, `saves/slot1.json` through `slot3.json`. **Start** picks a slot and begins level 1. **Load** continues a filled slot. **Save** on the pause screen writes the current progress into one of the three. **Menu** leaves those files on disk.

```cpp
SaveData progress;
SaveSystem::Load("slot1", progress);
progress.SetInt("level", 3);
progress.SetStringList("achievements", { "firstSteps" });
if (!SaveSystem::Save("slot1", progress))
    Logger::LogError("the save failed");
```

## Extending the engine

**New component**
1. Header in `engine/include/engine/components/`, inherits from `Component`.
2. `.cpp` in `engine/src/components/`. Add via Visual Studio.
3. Need a library? Do not put in in the public API, use a facade that implements the library and find it via `ServiceLocator`

**New event type**
1. Add a value to `EventType` in `events/Event.h`.
2. Class in `engine/include/engine/events/` that inherits from `Event`.
3. The producer does `Push`, listeners `SubscribeTo`.

**New library**
1. Add to `vcpkg.json`. On the next build vcpkg installs it for everyone.
2. Include it from `engine/src`, not from `engine/include`. The game is not checked.
3. Small interface + implementation in `engine/src/facades/`, register in `Engine::Init`.

## Why no CMake?

vcpkg is a *package manager*: it fetches libraries. CMake is a *build system*. vcpkg also works
without CMake, directly with Visual Studio projects (MSBuild): with `vcpkg integrate install` and
`VcpkgEnableManifest` in `build/Common.props`, Visual Studio itself reads `vcpkg.json`.

| | Visual Studio solution (chosen) | CMake |
| --- | --- | --- |
| Open | double-click `GameEngine.sln`, F5 | *Open Folder*, pick a preset |
| Add a file | right-click > Add | edit `CMakeLists.txt` |
| Other IDE or OS | no | yes |

We only build for Windows 11 x64 and everyone uses Visual Studio (2022 or 2026), so the solution
is the simplest for us. The projects use `$(DefaultPlatformToolset)`, so each version picks its
own compiler. If the engine later needs to build on other platforms, a `CMakeLists.txt` can sit
alongside; the code does not need to change for that.
