# Game engine – Team F

2D game engine in C++ voor CodedFun Games, met een structuur die lijkt op Unity.
De repository bevat drie projecten in één Visual Studio-solution:

- **engine**: de engine zelf, als statische library (`engine.lib`).
- **game**: de validatie-app. Gebruikt de engine precies zoals een gamedeveloper dat zou doen.
- **tests**: consoleprogramma met tests. Nu: de gameplay-snelheid (`tests/src/Clock_tests.cpp`).

Libraries: SFML 3 (beeld, input, audio), Box2D 3 (physics), libtcod (AI), nlohmann-json (levels en saves) en Catch2 (tests).
Ze worden automatisch opgehaald door **vcpkg**. CMake is niet nodig.

---

## Eenmalig per laptop

**1. Visual Studio 2022 of 2026** – open de Visual Studio Installer, kies *Modify* en vink de workload
**Desktop development with C++** aan. Beide versies werken door elkaar: het project gebruikt automatisch
de compiler van de versie waarin je het opent.

**2. vcpkg** – open PowerShell en voer uit:

```powershell
git clone https://github.com/microsoft/vcpkg.git C:\dev\vcpkg
C:\dev\vcpkg\bootstrap-vcpkg.bat -disableMetrics
C:\dev\vcpkg\vcpkg integrate install
```

De laatste regel koppelt vcpkg aan Visual Studio. Daarna weet elk project met een `vcpkg.json` zelf
welke libraries het nodig heeft. Herstart Visual Studio als die al open stond.

Twijfel je of je vcpkg al hebt? Voer deze stap gewoon uit: het kan geen kwaad, en zo gebruikt iedereen
dezelfde installatie. De libraries zelf installeer je **niet** met de hand; dat doet de eerste build.
Geeft `git` een foutmelding, installeer dan eerst Git voor Windows (git-scm.com).

**3. Repository** – clone de repository, ga naar `development` en open **`GameEngine.sln`**.
Kies bovenin **Debug** en **x64** en druk op **F5**.

> De eerste build duurt 15 tot 20 minuten: vcpkg compileert dan SFML, Box2D en libtcod.
> Daarna staan ze in de cache en gaat het snel.

Je ziet een menu. **Enter** start de demo, de pijltjes of **WASD** bewegen de speler en **Escape** gaat terug naar het menu.

**Werkt het niet?**

| Melding | Oplossing |
| --- | --- |
| `Cannot open include file: 'SFML/Graphics.hpp'` | Stap 2 is niet (goed) gedaan. Voer `vcpkg integrate install` uit en herstart Visual Studio. |
| Visual Studio vraagt om te retargeten | Klik *Cancel*: dat is niet nodig. Commit nooit een wijziging van `PlatformToolset` in een `.vcxproj`. |
| Venster opent, maar sprites ontbreken | Start met F5 vanuit Visual Studio. De app zoekt `assets/` in de map `game/`. |

**Formatteren:** `Ctrl+K, Ctrl+D` formatteert het open bestand volgens `.clang-format`.
Alle bestanden tegelijk: `powershell -ExecutionPolicy Bypass -File tools/format.ps1`.

**Tip:** zet in de Solution Explorer **Show All Files** aan (knop bovenin). Je ziet dan de echte mappen,
en *Add > New Item* zet een nieuw bestand meteen in de goede map.

---

## Mappen

```
GameEngine.sln
vcpkg.json                  welke libraries we gebruiken (en de vaste versie)
build/Common.props          instellingen voor beide projecten (C++20, /W4, vcpkg)
docs/                       architectuur, conventies; docs/uml/ = klassendiagrammen
engine/
  include/engine/           PUBLIEKE API: wat de gamedeveloper ziet. Nooit SFML/Box2D/libtcod!
    Engine.h
    core/                   Point, Color, Clock, Timer, Logger, DebugDraw
    world/                  SceneManager, Scene, GameObject, Transform, Camera
    components/             Component, BehaviourScript, Sprite, AudioSource, Rigidbody, ...
    input/                  Input, KeyCode, MouseButton, IKeyListener, IMouseListener
    events/                 Event, CollisionEvent, IEventListener
    ui/                     UIObject, Text, Button
    level/  save/  ai/      LevelLoader, SaveSystem, NavigationAgent, AIStateMachine
  src/                      INTERN: implementatie
    facades/                interfaces (IRenderFacade, ...) + SFML/Box2D-implementaties
    services/               ServiceLocator, EventQueue
    navigation/             libtcod
    debug/  editor/         FpsCounter, LevelEditor
    ...                     .cpp-bestanden, in dezelfde mappen als de headers
game/
  src/                      main.cpp, scenes/ en scripts/ van de validatie-app
  assets/                   sprites/, audio/, levels/, fonts/
tests/
  src/                      tests, bijvoorbeeld Clock_tests.cpp. Bouwen en daarna out/x64/Debug/tests.exe draaien.
tools/                      check-public-headers.ps1
```

---

## Waar komt mijn user story?

Elke user story heeft al een plek. Zoek in Visual Studio via **View > Task List** naar je eigen
`TODO(USxx)`: daar staat wat er nog moet gebeuren.

| US | Onderwerp | Bestanden | Al aanwezig in de opzet |
| --- | --- | --- | --- |
| US01 | Level / regio | `level/LevelLoader`, `game/assets/levels/` | Lege basis. Werkende versie staat in de oude US01-branch (`feature/48-USERSTORY-01-Level-Regio`). |
| US02 | Scenes | `world/SceneManager`, `world/Scene`, `game/src/scenes/` | Registreren, wisselen aan einde frame, foutmelding bij onbekende scene, `OnLoad`/`OnUnload` |
| US03 | Input | `input/`, `facades/InputFacade` | Pressed/Held/Released, muispositie. Nog niet: listeners, acties, rebinden |
| US04 | FPS | `debug/FpsCounter`, `Engine::HandleEngineHotkeys` | FPS berekenen. Nog niet: sneltoets, tekenen |
| US05 | GameObject | `world/GameObject`, `components/Component`, `world/Transform` | Add/Get/RemoveComponent, levenscyclus, opruimen aan einde frame, parent-child (alleen positie) |
| US06 | Snelheid | `core/Clock`, `Engine::HandleEngineHotkeys` | Time scale in Clock, geschaalde en ongeschaalde deltaTime |
| US07 | Levels navigeren | `world/SceneManager` | - |
| US08 | HUD | `ui/`, `Scene::Render`, `facades/RenderFacade` | UI wordt apart en boven de wereld getekend. Nog niet: `DrawText` |
| US09 | Spritesheet | `components/Animator`, `components/Sprite` | Lege basis |
| US10 | Berekende animatie | `components/Tween` | Lege basis |
| US11 | Opslaan / laden | `save/SaveSystem` | Lege basis |
| US12 | Audio | `components/AudioSource`, `facades/AudioFacade` | Effecten (fire and forget) en muziek afspelen/pauzeren/stoppen |
| US13 | AI | `ai/`, `src/navigation/` | Lege basis, libtcod staat in vcpkg.json |
| US14 | Physics | `components/Rigidbody`, `Collider`, `BoxCollider`, `CircleCollider`, `facades/PhysicsFacade`, `events/CollisionEvent` | Box2D-wereld met vaste tijdstap. Nog niet: bodies, events |
| US101 | Particles | `components/ParticleEmitter` | Lege basis |
| US105 | Level editor | `src/editor/LevelEditor` | Lege basis |

---

## Van user story tot merge

```powershell
git checkout development
git pull
git checkout -b feature/US03-input
# ... werken, klein en vaak committen: "US03: GetKeyDown voor muisknoppen"
git merge development          # regelmatig, zodat conflicten klein blijven
git push -u origin feature/US03-input
```

Open daarna een pull request naar `development`. Minimaal één teamlid reviewt.
GitHub Actions bouwt de solution en controleert de publieke headers.

---

## Vijf regels

1. **SFML, Box2D, libtcod en nlohmann alleen in `engine/src`.** Nooit in `engine/include` of `game/src`.
   `tools/check-public-headers.ps1` controleert dit bij elke pull request.
2. **De game gebruikt alleen `engine/include`.** Mist er iets? Voeg het toe aan de API, niet als hack in de game.
3. **Geen losse `new` en `delete`.** De scene is eigenaar van GameObjects, een GameObject van zijn componenten.
4. **Services ophalen in `OnStart`, niet in een constructor.**
5. **Nieuwe `.cpp` of `.h`? Toevoegen via Visual Studio**, zodat hij in `engine.vcxproj` komt.

Meer uitleg: [docs/ARCHITECTUUR.md](docs/ARCHITECTUUR.md), [docs/CONVENTIES.md](docs/CONVENTIES.md) en de klassendiagrammen in [docs/uml/](docs/uml/README.md).
