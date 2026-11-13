# Game engine

A 2D game engine for CodedFun Games, with a Unity-like API. This branch implements **US01 Level / Regio**: a level is a JSON file, and the validation game shows that level as a top-down world.

The engine is a static library. The validation game is a separate executable. Neither target includes SFML in a public header.

## What you can do

- Walk with WASD or the arrow keys. Escape or the window close button quits.
- Trees, rocks, bushes and stumps block the player. Flowers do not.
- The camera follows the player. Sprites lower on the screen draw in front.
- `forest` is a green clearing. `rocks` is a second level made only by adding a JSON file.
- A missing or broken level file is reported with the file name and the reason. The process does not crash.

```text
game.exe
game.exe rocks
game.exe path\to\my-level.json
```

## Layout

```text
game-engine/
├── CMakeLists.txt
├── CMakePresets.json
├── vcpkg.json
├── engine/                 static library, output in out/.../engine
│   ├── include/engine/     public headers
│   └── src/                facades and implementations
├── game/                   validation game, output in out/.../game
│   ├── assets/levels/      forest.json and rocks.json
│   └── src/
├── tests/                  level loader tests
└── docs/
    ├── TECHNICAL.md
    └── game-engine-architecture.puml
```

Build products are split on purpose:

- `out/build/x64-debug/engine/Debug` holds `engine.lib`
- `out/build/x64-debug/game/Debug` holds `game.exe` and a copy of `assets`
- A Visual Studio preset writes `engine.vcxproj` and `game.vcxproj` under `out/vs`

## Setup

Install Visual Studio 2022 or 2026 with the **Desktop development with C++** workload, including MSVC, the Windows SDK and C++ CMake tools.

```powershell
git clone https://github.com/microsoft/vcpkg.git C:\dev\vcpkg
cd C:\dev\vcpkg
.\bootstrap-vcpkg.bat
setx VCPKG_ROOT "C:\dev\vcpkg"
```

Open a new terminal after `setx`. The baseline in `vcpkg.json` pins the library versions.

### CMake (Ninja)

From a Visual Studio developer prompt, in the repository root:

```powershell
cmake --preset x64-debug
cmake --build --preset x64-debug
ctest --preset x64-debug --output-on-failure
.\out\build\x64-debug\game\Debug\game.exe
```

Use `x64-release` for a release build.

### Visual Studio projects

```powershell
cmake --preset vs2026
```

On Visual Studio 2022, use the preset `vs2022` instead. Open `out/vs/vs2026/game-engine.slnx` in Visual Studio 2026. Visual Studio 2022 writes `out/vs/vs2022/game-engine.sln` instead. The startup project is `game`. Build the Debug configuration and press F5. `engine.vcxproj` and `game.vcxproj` are separate projects, and their binaries land in separate output folders.

You can also open the repository folder in Visual Studio and select the `x64-debug` CMake preset.

## Tests

GitHub Actions workflow `Validate` configures, builds and runs the tests on every push and pull request. Locally, `ctest --preset x64-debug` runs the same suite. The tests cover hierarchy, level settings, an older file version, a missing file and a broken file.

## Levels

Edit `game/assets/levels/forest.json` and run the game again. No compile is required for a level change. The format, the parent-child rules and how to add a script are in [docs/TECHNICAL.md](docs/TECHNICAL.md).

Regenerate the placeholder sprites and tones with `scripts/generate_assets.ps1`. Magenta pixels are treated as transparent.

## Further reading

- [Technical guide](docs/TECHNICAL.md) for a new developer
- [Class diagram](docs/game-engine-architecture.puml)
- [C++ conventions](code_conventions/README.md)

Public type and method names follow the class diagram (`GameObject`, `LoadScene`). The conventions document describes file layout, formatting and comments.
