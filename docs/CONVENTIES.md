# Codeafspraken

Kort en bewust: alles hieronder zie je terug in de bestaande code. Twijfel je? Kijk hoe `GameObject` of `Sprite` het doet.

## Namen

| Wat | Stijl | Voorbeeld |
| --- | --- | --- |
| Klassen, structs, enums | PascalCase | `GameObject`, `BodyType` |
| Interfaces | `I` + PascalCase | `IRenderFacade`, `IEventListener` |
| Functies en methodes | PascalCase | `AddComponent`, `GetDeltaTime` |
| Enum-waarden | PascalCase | `KeyCode::PageUp` |
| Publieke velden | camelCase | `texturePath`, `backgroundColor` |
| Private/protected velden | `m_` + camelCase | `m_components`, `m_isActive` |
| Parameters en lokale variabelen | camelCase | `deltaTime`, `sceneName` |
| Constanten | PascalCase | `PixelsPerMeter` |
| Bools | met `is`/`has` waar dat leest | `m_isActive`, `m_hasStarted` |

Namen in het Engels (net als de klassen in het klassendiagram). Commentaar in het Nederlands.

Let op: geef een parameter niet dezelfde naam als een publiek veld (`name`, `duration`), anders geeft
Visual Studio warning C4458. Gebruik bijvoorbeeld `objectName` of `durationSeconds`.

## Bestanden

- Eén klasse per bestand, bestandsnaam = klassenaam: `Sprite.h` en `Sprite.cpp`.
- De `.cpp` staat in dezelfde submap onder `engine/src` als de `.h` onder `engine/include/engine`.
  Dus `include/engine/components/Sprite.h` → `src/components/Sprite.cpp`.
- `#pragma once` bovenaan elke header.
- Alle enginecode staat in `namespace engine`. De game niet.

## Includes

```cpp
#include "engine/components/Sprite.h"   // eigen header eerst (in een .cpp)

#include <string>                       // standaardbibliotheek
#include <vector>

#include <SFML/Graphics.hpp>            // library (ALLEEN in engine/src)

#include "engine/world/GameObject.h"    // publieke engine-headers
#include "facades/IRenderFacade.h"      // interne engine-headers (alleen in engine/src)
```

In de game: `#include <engine/...>` met punthaken, en `"scripts/..."` voor eigen bestanden.

## Geheugen

- Geen losse `new` en `delete`.
- `std::unique_ptr` voor de eigenaar, een gewone pointer of referentie als je geen eigenaar bent.
- Maak GameObjects via `scene.CreateGameObject(...)` en componenten via `AddComponent<T>()`.

## Overig

- Compileren met `/W4` zonder warnings. Een pull request voegt geen warnings toe.
- `const` waar het kan, vooral bij getters (`float GetTime() const;`).
- `override` bij elke overschreven virtuele functie.
- Ongebruikte parameter: naam in commentaar, `void OnUpdate(float /*deltaTime*/) override`.
- Openstaand werk: `// TODO(US08): ...`. Zichtbaar in Visual Studio via **View > Task List**.

## Opmaak

De opmaak staat vast in `.clang-format`: tabs, accolades op een eigen regel, maximaal 120 tekens per regel,
alles binnen een namespace één tab ingesprongen, `public:`/`private:` één tab in de klasse en de members daar
weer één tab onder. Een `struct` zonder `public:` krijgt zijn velden ook twee tabs diep; dat is een beperking
van clang-format.
Je hoeft er dus niet zelf op te letten:

- **Eén bestand:** `Ctrl+K, Ctrl+D` in Visual Studio. Visual Studio vindt `.clang-format` zelf.
- **Alles:** `powershell -ExecutionPolicy Bypass -File tools/format.ps1` in de hoofdmap.
- **Controleren zonder te wijzigen:** hetzelfde met `-Check` erachter.

Formatteer vóór je een pull request opent, en doe grote opmaakwijzigingen in een eigen commit, zodat de review
over de inhoud gaat. Includes binnen één blok worden alfabetisch gesorteerd. Een stuk dat je bewust anders wilt
houden, zet je tussen `// clang-format off` en `// clang-format on`, elk op een eigen regel zonder extra tekst (zie `KeyCode.h`).
