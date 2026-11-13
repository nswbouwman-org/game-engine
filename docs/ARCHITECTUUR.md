# Architectuur

Dit document legt uit hoe de engine in elkaar zit en waarom. De klassendiagrammen staan in
[uml/](uml/README.md): `0-klassendiagram.png` is het hele diagram, `1-overzicht.png` toont de lagen
en de andere zoomen in op één deel.

## Vier lagen

```
 Game (validatie-app)          game/src            gebruikt alleen de publieke API
        |
 Publieke API                  engine/include      Engine, Scene, GameObject, Component, Input, ...
        |                                          geen enkel library-type
 Interne laag                  engine/src          facade-interfaces, ServiceLocator, EventQueue
        |
 Implementaties                engine/src/facades  RenderFacade (SFML), PhysicsFacade (Box2D), ...
        |                                          de ENIGE plek waar libraries voorkomen
 SFML / Box2D / libtcod
```

Elke laag gebruikt alleen de laag eronder. Daardoor merkt de gamedeveloper niets van de libraries
en kunnen we een library vervangen zonder dat zijn game verandert.

**Hoe houden we dat vol?**
- `engine/include` is de enige map van de engine die de game kent (zie `game.vcxproj`). Een
  `#include "facades/RenderFacade.h"` vanuit de game compileert dus niet.
- `tools/check-public-headers.ps1` faalt als `engine/include` of `game/src` SFML, Box2D, libtcod of
  nlohmann includeert. Dit draait bij elke pull request in GitHub Actions.
- `Engine.h` kent de facades alleen als *forward declaration* (`class RenderFacade;`). De destructor van
  `Engine` staat in `Engine.cpp`, zodat `std::unique_ptr<RenderFacade>` daar pas compleet hoeft te zijn.

## Patronen

### Facade met interface

Per library één kleine interface met alleen wat de engine nodig heeft (Interface Segregation),
en één klasse die de library aanroept:

| Interface (wat) | Implementatie (hoe) | Library |
| --- | --- | --- |
| `IRenderFacade` | `RenderFacade` | SFML Graphics |
| `IInputFacade` | `InputFacade` | SFML Window |
| `IAudioFacade` | `AudioFacade` | SFML Audio |
| `IPhysicsFacade` | `PhysicsFacade` | Box2D |
| - | `NavigationSystem` | libtcod |

Componenten kennen alleen de interface (Dependency Inversion). Bijvoorbeeld `Sprite::OnRender` roept
`IRenderFacade::DrawSprite` aan met een pad en de Transform, en weet niet dat er een `sf::Sprite` bestaat.
Een andere library gebruiken = een nieuwe implementatie van dezelfde interface schrijven.

Waarom geen PIMPL meer? Beide houden SFML uit de publieke headers. Met interfaces schrijf je gewone klassen
(geen `Impl`-struct per klasse) en kun je een implementatie vervangen, bijvoorbeeld door een
`NullAudioFacade` die niets afspeelt tijdens het testen.

### Service Locator

Componenten moeten bij de facades kunnen zonder dat we overal pointers doorgeven.
`Engine::Init` maakt de facades aan (Engine is eigenaar) en registreert ze:

```cpp
ServiceLocator::Provide<IAudioFacade>(m_audio.get());   // Engine::Init
auto* audio = ServiceLocator::Get<IAudioFacade>();      // in een component
```

De ServiceLocator staat in `engine/src`: de gamedeveloper gebruikt hem niet, hij gebruikt componenten
zoals `AudioSource` en klassen zoals `Input`.

### Event Queue

Modules roepen elkaar niet direct aan. Physics zet een `CollisionEvent` op de `EventQueue`;
wie geïnteresseerd is, abonneert zich. `Dispatch` verdeelt de events één keer per frame.

In een script:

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

Het script meldt zich vanzelf af als het wordt opgeruimd (destructor van `BehaviourScript`).

### Component-model (zoals Unity)

Een `GameObject` heeft altijd een `Transform` en een lijst componenten. Gedrag zit in componenten,
niet in subklassen van GameObject. Eigen gedrag schrijft de gamedeveloper in een `BehaviourScript`.

## Wie is eigenaar?

| Eigenaar | Van | Hoe |
| --- | --- | --- |
| `Engine` | facades, EventQueue, SceneManager, Clock | `std::unique_ptr` / member |
| `SceneManager` | de actieve `Scene` | `std::unique_ptr` |
| `Scene` | **alle** GameObjects, ook children | `std::vector<std::unique_ptr<GameObject>>` |
| `GameObject` | zijn componenten | `std::vector<std::unique_ptr<Component>>` |

Parent en children zijn gewone pointers zonder eigenaarschap. Een `ServiceLocator`-pointer ook.
Gevolg: niemand schrijft `new` of `delete`, en bij het wisselen van scene wordt alles vanzelf opgeruimd.

## Eén frame

`Engine::Run`:

| # | Stap | Waarom op deze plek |
| --- | --- | --- |
| 1 | `Clock::Tick` | deltaTime meten |
| 2 | `InputFacade::Poll` + sneltoetsen engine | input vóór de gamecode, zodat een script in dezelfde frame reageert |
| 3 | `SceneManager::Update` → `OnStart`/`OnUpdate` | scripts zetten bijvoorbeeld een snelheid |
| 4 | Physics met vaste stap (1/60 s, accumulator) | Box2D is stabiel met een vaste stap; verwerkt wat scripts net hebben gezet |
| 5 | `EventQueue::Dispatch` | botsingen van stap 4 komen nog in dezelfde frame aan |
| 6 | Tekenen: wereld (camera) → UI (scherm) → FPS / debug | het beeld toont de toestand van deze frame |
| 7 | `SceneManager::EndFrame` | verwijderde objecten opruimen, daarna eventueel van scene wisselen |

Stap 7 is waarom `Destroy` en `LoadScene` niet direct werken maar aan het einde van de frame:
anders verdwijnt een object terwijl een ander script of event er nog naar wijst.

## Afspraken over coördinaten

| Onderwerp | Afspraak |
| --- | --- |
| Oorsprong | (0, 0) linksboven, x naar rechts, y naar beneden |
| Eenheid in de API | pixels |
| Rotatie | graden, met de klok mee, om het midden van het object |
| Box2D | meters; 1 meter = 32 pixels. Alleen `PhysicsFacade` rekent dit om |
| Camera | de wereldpositie van de camera komt in het midden van het scherm |
| UI | positie in schermpixels, beweegt niet mee met de camera |

## De engine uitbreiden

**Nieuw component**
1. Header in `engine/include/engine/components/`, erft van `Component`.
2. `.cpp` in `engine/src/components/`. Toevoegen via Visual Studio.
3. Library nodig? Niet in de header includen: gebruik een facade via de `ServiceLocator`.

**Nieuw soort event**
1. Waarde toevoegen aan `EventType` in `events/Event.h`.
2. Klasse in `engine/include/engine/events/` die van `Event` erft.
3. De veroorzaker doet `Push`, luisteraars `SubscribeTo`.

**Nieuwe library**
1. Toevoegen aan `vcpkg.json`. Bij de volgende build installeert vcpkg hem voor iedereen.
2. Alleen includen in `engine/src`.
3. Kleine interface + implementatie in `engine/src/facades/`, registreren in `Engine::Init`.

## Waarom geen CMake?

vcpkg is een *package manager*: het haalt libraries op. CMake is een *build system*. vcpkg werkt ook
zonder CMake, rechtstreeks met Visual Studio-projecten (MSBuild): met `vcpkg integrate install` en
`VcpkgEnableManifest` in `build/Common.props` leest Visual Studio zelf `vcpkg.json`.

| | Visual Studio-solution (gekozen) | CMake |
| --- | --- | --- |
| Openen | dubbelklik `GameEngine.sln`, F5 | *Open Folder*, preset kiezen |
| Bestand toevoegen | rechtsklik > Add | `CMakeLists.txt` aanpassen |
| Andere IDE of besturingssysteem | nee | ja |

We bouwen alleen voor Windows 11 x64 en iedereen gebruikt Visual Studio (2022 of 2026), dus de solution
is voor ons het eenvoudigst. De projecten gebruiken `$(DefaultPlatformToolset)`, zodat elke versie zijn
eigen compiler kiest. Moet de engine later ook op andere platformen bouwen, dan kan er een `CMakeLists.txt`
naast; de code hoeft daarvoor niet te veranderen.
