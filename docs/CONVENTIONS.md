# Coding conventions

Short and deliberate: everything below is reflected in the existing code. Unsure? Look at how `GameObject` or `Sprite` does it.

## Names

| What | Style | Example |
| --- | --- | --- |
| Classes, structs, enums | PascalCase | `GameObject`, `BodyType` |
| Interfaces | `I` + PascalCase | `IRenderFacade`, `IEventListener` |
| Functions and methods | PascalCase | `AddComponent`, `GetDeltaTime` |
| Enum values | PascalCase | `KeyCode::PageUp` |
| Public fields | camelCase | `texturePath`, `backgroundColor` |
| Private/protected fields | `m_` + camelCase | `m_components`, `m_isActive` |
| Parameters and local variables | camelCase | `deltaTime`, `sceneName` |
| Constants | PascalCase | `PixelsPerMeter` |
| Bools | with `is`/`has` where that reads well | `m_isActive`, `m_hasStarted` |

Names in English (same as the classes in the class diagram). Comments in English.

Note: do not give a parameter the same name as a public field (`name`, `duration`), or Visual Studio
gives warning C4458. Use e.g. `objectName` or `durationSeconds`.

## Files

- One class per file, filename = class name: `Sprite.h` and `Sprite.cpp`.
- Public headers live in `engine/include/engine`. The include path is `engine/include`, so game code writes `#include <engine/...>`.
- The `.cpp` lives in the same subfolder under `engine/src` as the `.h` under `engine/include/engine`.
  So `include/engine/components/Sprite.h` → `src/components/Sprite.cpp`.
- Headers under `engine/src`, such as the facades, are not part of the public API.
- `#pragma once` at the top of every header.
- All engine code is in `namespace engine`. The game is not.

## Includes

```cpp
#include "engine/components/Sprite.h"   // own header first (in a .cpp)

#include <string>                       // standard library
#include <vector>

#include <SFML/Graphics.hpp>            // external library (engine/src only, not in engine/include or the game)

#include "engine/world/GameObject.h"    // public engine headers
#include "facades/IRenderFacade.h"      // internal engine headers (only in engine/src)
```

In the game: `#include <engine/...>` with angle brackets, `"scripts/..."` for your own files, and C++ standard headers such as `<string>`. External includes are not allowed to implement userstories directly into the frontend without having a proper engine implementation.

## Memory

- No bare `new` and `delete`.
- `std::unique_ptr` for the owner, a plain pointer or reference when you are not the owner.
- Create GameObjects via `scene.CreateGameObject(...)` and components via `AddComponent<T>()`.

## Other

- Compile with `/W4` without warnings. A pull request does not add warnings.
- `const` where possible, especially on getters (`float GetTime() const;`).
- `override` on every overridden virtual function.
- Unused parameter: name in a comment, `void OnUpdate(float /*deltaTime*/) override`.
- Outstanding work: `// TODO(US08): ...`. Visible in Visual Studio via **View > Task List**.

## Formatting

Formatting is fixed in `.clang-format`: tabs, braces on their own line, max 120 characters per line,
everything inside a namespace indented one tab, `public:`/`private:` one tab into the class and members
one more tab under that. A `struct` without `public:` also gets its fields two tabs deep; that is a
limitation of clang-format.
You do not need to watch this yourself:

- **One file:** `Ctrl+K, Ctrl+D` in Visual Studio. Visual Studio finds `.clang-format` itself.
- **Everything:** `powershell -ExecutionPolicy Bypass -File tools/format.ps1` in the repo root.
- **Check without changing:** the same with `-Check` appended.

Format before you open a pull request, and put large formatting changes in their own commit so the review
is about the content. Includes within one block are sorted alphabetically. A section you deliberately want
to keep different goes between `// clang-format off` and `// clang-format on`, each on its own line with no extra text (see `KeyCode.h`).
