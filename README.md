# Game engine – Team F

2D game engine in C++ for CodedFun Games, with a structure similar to Unity.
The repository contains three projects in one Visual Studio solution:

- **engine**: the engine itself, as a static library (`engine.lib`).
- **game**: the validation app. Uses the engine exactly as a game developer would.
- **tests**: console program with tests (`tests/src/Clock_tests.cpp`, `tests/src/HUD_tests.cpp`, `tests/src/LevelLoader_tests.cpp`).

Libraries: SFML 3 (graphics, input, audio), Box2D 3 (physics), libtcod (AI), nlohmann-json (levels and saves) and Catch2 (tests).
They are fetched automatically by **vcpkg**. CMake is not needed.

---

## Once per laptop

**1. Visual Studio 2022 or 2026** – open the Visual Studio Installer, choose *Modify* and enable the workload
**Desktop development with C++**. Both versions work interchangeably: the project automatically uses
the compiler of the version you open it in.

**2. vcpkg** – open PowerShell and run:

```powershell
git clone https://github.com/microsoft/vcpkg.git C:\dev\vcpkg
C:\dev\vcpkg\bootstrap-vcpkg.bat -disableMetrics
C:\dev\vcpkg\vcpkg integrate install
```

The last line links vcpkg to Visual Studio. After that, every project with a `vcpkg.json` knows
which libraries it needs. Restart Visual Studio if it was already open.

Not sure whether you already have vcpkg? Just run this step: it is harmless, and this way everyone
uses the same install. You do **not** install the libraries by hand; the first build does that.
If `git` gives an error, install Git for Windows first (git-scm.com).

**3. Repository** – clone the repository, switch to `development` and open `GameEngine.sln`.
Select **Debug** and **x64** at the top and press **F5**.

> The first build takes 15 to 20 minutes: vcpkg then compiles SFML, Box2D and libtcod.
> After that they are cached and it is fast.

You see a menu. **Enter** starts the forest region, **Rocks** starts a second region, the arrow keys or **WASD** move the player and **Escape** returns to the menu. Trees, rocks, bushes and stumps block the player.

The forest and rocks sprites are BMP files. A BMP has no alpha channel, so the empty pixels are pure magenta (`255, 0, 255`). The renderer turns that color transparent when it loads the texture, which is why those sprites have no pink rectangle. The menu images are PNGs and already have a real alpha channel.

Both regions loop a CC0 track. Attribution is not required; the authors are listed anyway.

| File | Region | Author | Source |
| --- | --- | --- | --- |
| `game/assets/audio/forest.mp3` | forest | TinyWorlds | [Forest Ambience](https://opengameart.org/content/forest-ambience) |
| `game/assets/audio/rocks.ogg` | rocks | yd | [Desert theme](https://opengameart.org/content/desert-theme) |

**Not working?**

| Message | Fix |
| --- | --- |
| `Cannot open include file: 'SFML/Graphics.hpp'` | Step 2 was not (done correctly). Run `vcpkg integrate install` and restart Visual Studio. |
| Visual Studio asks to retarget | Click *Cancel*: that is not needed. Never commit a `PlatformToolset` change in a `.vcxproj`. |
| Window opens, but sprites are missing | Start with F5 from Visual Studio. The app looks for `assets/` in the `game/` folder. |

**Formatting:** `Ctrl+K, Ctrl+D` formats the open file according to `.clang-format`.
All files at once: `powershell -ExecutionPolicy Bypass -File tools/format.ps1`.

**Tip:** turn on **Show All Files** in Solution Explorer (button at the top). You then see the real folders,
and *Add > New Item* places a new file in the right folder immediately.

---

## Run from the terminal

Open **Developer PowerShell for Visual Studio** in the repository root, so `msbuild` is on the PATH.

**Solution.** Builds the engine, the game, and the tests.

```powershell
msbuild GameEngine.sln /m /p:Configuration=Debug /p:Platform=x64
```

**Game.** Run it from `game\`, so it finds `assets\`.

```powershell
cd game
..\out\x64\Debug\game.exe
cd ..
```

**Tests.** Run them from the repository root.

```powershell
out\x64\Debug\tests.exe
```

**One project.** Building the game also builds the engine. The engine is a static library (`out\x64\Debug\engine.lib`) and has no program to start.

For **Release**, use `Configuration=Release`. The game is then `out\x64\Release\game.exe`, and the tests are `out\x64\Release\tests.exe`. Release does not open a terminal.

**Distributable zip.** Build Release, then pack `game.exe`, its libraries, and `assets\` with `tools/package-release.ps1`. The zip is `game-release.zip` in the repository root. Unzip it and run `game.exe`.

```powershell
msbuild GameEngine.sln /m /p:Configuration=Release /p:Platform=x64
powershell -ExecutionPolicy Bypass -File tools/package-release.ps1
```

A pull request into `test`, `acceptance`, or `main` uploads the same zip as `game-release-<branch>`.

---

## Folders

`engine/include/engine` is the public API. Every header supplied to the game developer lives there. Those headers do not reference external libraries. The game includes them as `<engine/...>`.

```
GameEngine.sln
vcpkg.json                  which libraries we use (and the pinned version)
build/Common.props          settings for both projects (C++20, /W4, vcpkg)
docs/                       architecture, conventions, animation; docs/uml/ = class diagrams
engine/
  include/engine/           public API: every header for the game developer, no library references
    Engine.h
    core/                   Point, Color, Clock, Timer, Logger, DebugDraw
    world/                  SceneManager, Scene, GameObject, Transform, Camera
    components/             Component, BehaviourScript, Sprite, AudioSource, Rigidbody, ...
    input/                  Input, KeyCode, MouseButton, IKeyListener, IMouseListener
    events/                 Event, CollisionEvent, IEventListener
    ui/                     UIObject, Text, Button
    level/  save/  ai/      LevelLoader, SaveSystem, NavigationAgent, AIStateMachine
  src/                      source
    facades/                interfaces and implementations (SFML, Box2D, libtcod, nlohmann-json)
    services/               ServiceLocator, EventQueue
    debug/                  FpsCounter
    editor/                 LevelEditor
    ...                     .cpp files, in the same folders as the headers
game/
  src/                      main.cpp, scenes/ and scripts/ of the validation app
  assets/                   sprites/, animations/, audio/, levels/, fonts/
tests/
  src/                      tests, e.g. Clock_tests.cpp and LevelLoader_tests.cpp. Build then run out/x64/Debug/tests.exe.
tools/
  check-public-headers.ps1
  package-release.ps1       Release game.exe, libraries, and assets into game-release.zip
```

---

## Where does my user story go?

Every user story already has a place. In Visual Studio use **View > Task List** to find your
`TODO(USxx)`: that is what still needs to be done.

| US | Topic | Files | Already in the setup |
| --- | --- | --- | --- |
| US01 | Level / region | `level/LevelLoader`, `game/assets/levels/` | Load and save a region as JSON (version 0 and 1). Gameplay loads `forest.json`; the menu also opens `rocks.json`. |
| US02 | Scenes | `world/SceneManager`, `world/Scene`, `game/src/scenes/` | Register, switch at end of frame, error on unknown scene, `OnLoad`/`OnUnload` |
| US03 | Input | `input/`, `facades/InputFacade` | Pressed/Held/Released, mouse position. Not yet: listeners, actions, rebinding |
| US04 | FPS | `debug/FpsCounter`, `Engine::HandleEngineHotkeys` | FPS calculation. Not yet: hotkey, drawing |
| US05 | GameObject | `world/GameObject`, `components/Component`, `world/Transform` | Add/Get/RemoveComponent, lifecycle, cleanup at end of frame, parent-child (position only) |
| US06 | Speed | `core/Clock`, `Engine::HandleEngineHotkeys` | Time scale in Clock, scaled and unscaled deltaTime |
| US07 | Navigate levels | `world/SceneManager` | - |
| US08 | HUD | `ui/`, `Scene::Render`, `facades/RenderFacade` | Screen-space UI above the world, anchors, Text/Button/HealthBar, DrawText/DrawRect |
| US09 | Spritesheet | `components/Animator`, `components/Sprite`, `events/AnimationEvent`, `game/assets/animations/` | Spritesheet clips + state machine from JSON, `sourceRect`, frame events. Not yet: game listeners for Footstep/Hit |
| US10 | Tweened animation | `components/Tween` | Empty stub |
| US11 | Save / load | `save/SaveSystem` | Empty stub |
| US12 | Audio | `components/AudioSource`, `facades/AudioFacade` | Effects (fire and forget) and music play/pause/stop |
| US13 | AI | `ai/`, `facades/INavigationFacade`, `facades/NavigationFacade` | Empty stub, libtcod is in vcpkg.json |
| US14 | Physics | `components/Rigidbody`, `Collider`, `BoxCollider`, `CircleCollider`, `facades/PhysicsFacade`, `events/CollisionEvent` | Box2D world with fixed timestep. Not yet: bodies, events |
| US101 | Particles | `components/ParticleEmitter` | Empty stub |
| US105 | Level editor | `src/editor/LevelEditor` | `SaveScene` writes the US01 level format. Placing and moving objects is still a stub |

---

## From user story to merge

```powershell
git checkout development
git pull
git checkout -b feature/US03-input
# ... work, commit small and often: "US03: GetKeyDown for mouse buttons"
git merge development          # regularly, so conflicts stay small
git push -u origin feature/US03-input
```

Then open a pull request to `development`. At least one teammate reviews.
GitHub Actions builds the solution in Release, runs the tests, and checks that `engine/include` includes no external libraries.

---

## Rules

1. **Every header for the game developer lives in `engine/include/engine`.** Those headers do not reference external libraries. `tools/check-public-headers.ps1` checks `engine/include` on every pull request. The engine includes SFML, Box2D, libtcod and nlohmann-json from `engine/src`. Catch2 stays in the tests. The game is not checked.
2. **No bare `new` and `delete`.** The scene owns GameObjects, a GameObject owns its components.
3. **Fetch services in `OnStart`, not in a constructor.**
4. **New `.cpp` or `.h`? Add them in Visual Studio**, so they end up in `engine.vcxproj`. If not using Visual Studio, pay attention to this manually.

More detail: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md), [docs/CONVENTIONS.md](docs/CONVENTIONS.md) and the class diagrams in [docs/uml/](docs/uml/README.md).
