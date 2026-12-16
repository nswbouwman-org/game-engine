# Game engine – Team F

2D game engine in C++ for CodedFun Games, with a structure similar to Unity.
The repository contains three projects in one Visual Studio solution:

- **engine**: the engine itself, as a static library (`engine.lib`).
- **game**: the validation app. Uses the engine exactly as a game developer would.
- **tests**: console program with tests (`tests/src/Clock_tests.cpp`, `tests/src/HUD_tests.cpp`, `tests/src/LevelLoader_tests.cpp`, `tests/src/SaveSystem_tests.cpp`).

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

The window title is **Dungeon Fawler**. The menu has **Start**, **Load**, **Settings** and **Quit**. **Settings** lists the controls, and the same screen opens from the pause menu. **Start** and **Load** open three save slots. **Start** begins level 1 in the slot you pick. **Load** continues a filled slot. Play order and the door list come from `game/assets/levels/levels.json` (count follows the manifest); unlock still uses visit/complete. Level 1 has rain fixed to the top of the screen. Every level has a campfire (fire and smoke) just to the right of the spawn, drawn behind the player. The win screen plays an explosion above the panel. While a level loads, a loading screen keeps moving and the next level is built in the background. The arrow keys or **WASD** move the player. **Shift** sprints until stamina runs out; a diagonal covers the same distance per second as a straight line. Health and sprint share one frame in the corner, and the level name is at the top. The ground is a flat color, and a few levels are a desert or a stone valley. **Escape** opens a pause menu over the level (Resume, Restart, Save, Levels, Settings and Menu), and **Escape** again closes it. **Save** writes the current progress into one of the three slots (`saves/slot1.json`, `slot2.json`, `slot3.json`). **Menu** returns to the main menu and leaves those slots on disk. **Levels** shows doors: stars for a finished level, an arrow for one you can play, a lock for the rest, and a dark circle where a page has no level. **Back** returns to pause and the arrow opens the next page. **N** or the goal opens a win screen. **Next** starts the following level. On the last level, **Next** returns to the main menu, and close and **Escape** always do. **Again** restarts the level. Two red guards walk near the goal. A guard that sees the player (close enough, nothing in between) chases them, and walks back home when the player is far away. **F2** opens the in-game level editor (US105): place and edit objects, save the US01 JSON with **Ctrl+S**, and manage entries in `levels.json`. Share a level by sending that JSON file (and adding it to `levels.json`). The same key also toggles the AI debug view of routes and guard state (US13). **T** in the main menu opens an AI test field with 20 guards between 80 rocks; **F1** shows the FPS there. Trees, rocks, bushes and the border of the field block the player. A larger window scales the picture instead of showing more of the field.

The level sprites and the menu buttons are PNGs with a real alpha channel. The player, trees, bushes, flowers, stumps and rocks come from the new sprite pack and replace the old BMP set.

The old menu sting, the footsteps, the sword, the victory sting and the ending are short sounds generated for this project. `menu.wav` stays in the project and is not played. The menu loops a separate CC0 title track, and each level loops its own CC0 track. Attribution is not required; the authors are listed anyway.

| File | Level | Author | Source |
| --- | --- | --- | --- |
| `game/assets/audio/menu-theme.ogg` | menu | GboxMikeFozzy | [Title Screen Loop](https://opengameart.org/content/title-screen-loop) |
| `game/assets/audio/forest.mp3` | 1 meadow | TinyWorlds | [Forest Ambience](https://opengameart.org/content/forest-ambience) |
| `game/assets/audio/grove.ogg` | 2 moss | burabotti | [Happy Beat](https://opengameart.org/content/happy-beat) |
| `game/assets/audio/adventure.mp3` | 3 orchard | TinyWorlds | [Happy Adventure](https://opengameart.org/content/happy-adventure-loop) |
| `game/assets/audio/calm.mp3` | 4 autumn | wipics | [Calm Loop](https://opengameart.org/content/calm-loop) |
| `game/assets/audio/upbeat.ogg` | 5 garden | beardalaxy | [Upbeat Title Theme](https://opengameart.org/content/upbeat-title-theme-loop) |
| `game/assets/audio/rocks.ogg` | 6 canyon | yd | [Desert theme](https://opengameart.org/content/desert-theme) |
| `game/assets/audio/cave.ogg` | 7 burned | beardalaxy | [Mysterious Cave](https://opengameart.org/content/mysterious-cave-theme-loop) |
| `game/assets/audio/snow.ogg` | 8 snow | Chris Murphy | [Village of Snow](https://opengameart.org/content/village-of-snow) |
| `game/assets/audio/bright.ogg` | 9 beach | Fupi | [Elevate](https://opengameart.org/content/elevate-instrument-tracks) |
| `game/assets/audio/cave-theme.ogg` | 10 finale | Brandon75689 | [Cave Theme](https://opengameart.org/content/cave-theme) |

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
..\out\x64\Debug\"Dungeon Fawler.exe"
cd ..
```

**Tests.** Run them from the repository root.

```powershell
out\x64\Debug\tests.exe
```

**One project.** Building the game also builds the engine. The engine is a static library (`out\x64\Debug\engine.lib`) and has no program to start.

For **Release**, use `Configuration=Release`. The game is then `out\x64\Release\Dungeon Fawler.exe`, and the tests are `out\x64\Release\tests.exe`. Release does not open a terminal.

**Distributable zip.** Build Release, then pack `Dungeon Fawler.exe`, its libraries, and `assets\` with `tools/package-release.ps1`. The zip is `game-release.zip` in the repository root. Unzip it and run `Dungeon Fawler.exe`.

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
    editor/                 LevelEditor, EditorPalette, EditorLevelCrud, EditorUi,
                            EditorCommand, LevelRegistry (US105; internals, not public API)
    ...                     .cpp files, in the same folders as the headers
game/
  src/                      main.cpp, scenes/ and scripts/ of the validation app
  assets/                   sprites/, animations/, audio/, levels/ (levels.json + levelN.json), fonts/
tests/
  src/                      tests, e.g. Clock_tests.cpp, LevelLoader_tests.cpp and ParticleEmitter_tests.cpp. Build then run out/x64/Debug/tests.exe.
tools/
  check-public-headers.ps1
  package-release.ps1       Release Dungeon Fawler.exe, libraries, and assets into game-release.zip
```

---

## Where does my user story go?

Every user story already has a place. In Visual Studio use **View > Task List** to find your
`TODO(USxx)`: that is what still needs to be done.

| US | Topic | Files | Already in the setup |
| --- | --- | --- | --- |
| US01 | Level / region | `level/LevelLoader`, `game/assets/levels/` | Load and save a region as JSON (version 0 and 1). Campaign paths come from `levels.json`. |
| US02 | Scenes | `world/SceneManager`, `world/Scene`, `game/src/scenes/` | Register, switch at end of frame, error on unknown scene, lifecycle `OnLoad`/`OnStart`/`OnUpdate`/`OnUnload`, scene stack (pause), background load behind a moving loading screen |
| US03 | Input | `input/`, `facades/InputFacade` | Pressed/Held/Released, mouse position. Not yet: listeners, actions, rebinding |
| US04 | FPS | `debug/FpsCounter`, `Engine::HandleEngineHotkeys` | FPS calculation. Not yet: hotkey, drawing |
| US05 | GameObject | `world/GameObject`, `components/Component`, `world/Transform` | Add/Get/RemoveComponent, lifecycle, cleanup at end of frame, parent-child (position only) |
| US06 | Speed | `core/Clock`, `Engine::HandleEngineHotkeys` | Time scale in Clock, scaled and unscaled deltaTime |
| US07 | Navigate levels | `world/SceneManager`, `level/LevelRegistry`, `game/src/scenes/CampaignLevelScene` | Ordered levels from `levels.json`; `LoadLevel` / `LoadNextLevel` / `ReloadLevel` / `UnloadLevel`; goal → win screen |
| US08 | HUD | `ui/`, `Scene::Render`, `facades/RenderFacade` | Screen-space UI above the world, anchors, Text/Button/HealthBar, DrawText/DrawRect |
| US09 | Spritesheet | `components/Animator`, `components/Sprite`, `events/AnimationEvent`, `game/assets/animations/` | Spritesheet clips + state machine from JSON, `sourceRect`, frame events. Not yet: game listeners for Footstep/Hit |
| US10 | Tweened animation | `components/Tween` | Empty stub |
| US11 | Save / load | `save/SaveSystem` | Empty stub |
| US12 | Audio | `components/AudioSource`, `facades/AudioFacade` | Effects (fire and forget) and music play/pause/stop |
| US13 | AI | `ai/Navigation`, `ai/NavigationAgent`, `ai/AIStateMachine`, `facades/NavigationFacade`, `core/DebugDraw`, `game/assets/ai/guard.json` | Grid from the BoxColliders, A* route with libtcod (new route when the goal changes cell), state machine from JSON (wander, chase, return), detection range and line of sight, debug view of route and state (F2). Not yet: learning and heatmap (Maximum) |
| US14 | Physics | `components/Rigidbody`, `Collider`, `BoxCollider`, `CircleCollider`, `facades/PhysicsFacade`, `events/CollisionEvent` | Box2D world with fixed timestep. Not yet: bodies, events |
| US101 | Particles | `components/ParticleEmitter`, `tests/src/ParticleEmitter_tests.cpp` | Smoke, fire, explosion and rain presets. `Play`, `Stop`, `Emit`; lifetime, speed, color, gravity and shape. See [docs/PARTICLES.md](docs/PARTICLES.md). |
| US105 | Level editor | `src/editor/` (`LevelEditor`, `EditorPalette`, `EditorLevelCrud`, `EditorUi`, `EditorCommand`), `level/LevelRegistry` | F2 design mode: palette place/set sprite, drag/delete, property panel (pos/rot/scale/sprite), undo, create/delete/reorder via `levels.json`. See [docs/LEVELS.md](docs/LEVELS.md). |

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
