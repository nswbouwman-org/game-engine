# Wijzigingen ten opzichte van de vorige opzet

Gebruik deze lijst om het technisch document (v0.1, 2-11-2026) en de presentatie bij te werken.

## Build en ontwikkelomgeving

| Onderwerp | Eerder | Nu | Waarom |
| --- | --- | --- | --- |
| Visual Studio-versie | aparte presets voor VS2022 en VS2026 | `PlatformToolset` = `$(DefaultPlatformToolset)`: werkt in VS 2022 en VS 2026 zonder retargeten | Teamleden gebruiken verschillende versies |
| Build | CMake met 4 presets (Ninja, VS2022, VS2026) | Visual Studio-solution `GameEngine.sln` met `engine.vcxproj` en `game.vcxproj` | Iedereen werkt in Visual Studio; openen en F5, bestanden toevoegen zonder `CMakeLists.txt` |
| vcpkg | via CMake-toolchain | manifest-modus via MSBuild: `vcpkg integrate install` + `VcpkgEnableManifest` in `build/Common.props` | Zelfde `vcpkg.json`, zonder CMake |
| Libraries | SFML + nlohmann-json (Box2D en libtcod ontbraken) | SFML 3.1, Box2D 3.2, libtcod 2.3 (zonder SDL), nlohmann-json 3.12 | Alles uit het onderzoeksverslag staat er vanaf het begin in; nlohmann voor US01 en US11 |
| Gedeelde instellingen | per CMakeLists | één property sheet `build/Common.props` (C++20, /W4, /utf-8) | Eén plek om instellingen te wijzigen |
| Werkmap bij F5 | via Windows-API naar de map van de exe | `game/` via `LocalDebuggerWorkingDirectory` | Geen `Windows.h` in de engine; levelbestand aanpassen zonder te bouwen |
| Scheiding API / libraries | afgedwongen door CMake (`PRIVATE`) | `game.vcxproj` kent alleen `engine/include` + `tools/check-public-headers.ps1` in GitHub Actions | Zelfde regel, gecontroleerd bij elke pull request |
| Codeconventies | 5 bestanden (~950 regels), snake_case, botste met de code | `docs/CONVENTIES.md`, PascalCase zoals het klassendiagram | Eén korte set regels die overeenkomt met de code |

**Technisch document:** hoofdstuk 3 (ontwikkelomgeving) en 4 (repository en build) vervangen door de
stappen uit `README.md` en de vergelijking "Waarom geen CMake?" uit `ARCHITECTUUR.md`. In tabel 2 CMake
vervangen door MSBuild en nlohmann-json toevoegen.

## Klassendiagram

Het klassendiagram staat in `docs/uml/0-klassendiagram.puml`. Het is opnieuw opgebouwd van links naar rechts:
de wereld bovenaan, de componenten in één kolom eronder en de interne laag rechtsonder, zodat er veel minder
lijnen kruisen. Kleine hulpklassen staan in een apart diagram (5), en er is een overzicht in lagen (1) plus
detaildiagrammen per deel (2 t/m 4) voor uitleg en presentaties. Gedeelde kleuren staan in `stijl.iuml`.

## Code en klassendiagram

| Klasse | Wijziging | Waarom |
| --- | --- | --- |
| `Engine` | `Init(EngineSettings)` met venstertitel en -grootte | Niet hardcoded "Validatie-app" in de engine |
| `SceneManager` | `RegisterScene<T>(name)`; `LoadScene` wisselt aan het einde van de frame | Scenes (US02) los van levelbestanden (US01); veilig wisselen |
| `Scene` | eigen scenes erven van `Scene` en overschrijven `OnLoad`/`OnUnload` | Duidelijke levenscyclus (US02 Medium) |
| `Scene` | `CreateGameObject<T>(name)` in plaats van `AddGameObject(go)` | Scene is altijd eigenaar; geen `make_unique` + `move` in gamecode |
| `Scene` | `Destroy(go)`: opruimen aan het einde van de frame | Geen pointers naar verwijderde objecten (US05 Medium) |
| `Scene` | eigenaar van alle objecten in één lijst; parent/children zijn gewone pointers | Eenvoudiger zoeken, updaten en opruimen |
| `Scene` | muziek, achtergrond en spawnpunten verwijderd | Dat zijn levelinstellingen (US01), geen taken van elke scene |
| `GameObject` | `RemoveComponent<T>()`, `SetParent`, `GetChildren` | US05 |
| `Component` | `OnRender()` en `OnDestroy()` toegevoegd; `Component.h` naar `components/` | Componenten tekenen zichzelf (Sprite, later ParticleEmitter); map klopt met package |
| `BehaviourScript` | implementeert `IEventListener`, `SubscribeTo(type)`, meldt zich zelf af | Scripts kunnen veilig op events reageren (zie technisch document 7.5) |
| `IEventListener` | `OnEvent(const Event&)` zonder `bool` | Returnwaarde werd nergens gebruikt |
| `EventQueue` | `Push(unique_ptr<Event>)`, `Unsubscribe` | Uit tabel 5 van het technisch document |
| `Camera` | `aspectWidth`/`aspectHeight` vervangen door `zoom` | Grootte volgt het venster |
| `Keyboard` | vervangen door `Input` met `GetKey`/`GetKeyDown`/`GetKeyUp` en muis | Pressed/Held/Released (US03), zoals Unity |
| `IKeyListener`, `IMouseListener` | parameters toegevoegd (toets, knop, positie) | Uit tabel 5 van het technisch document |
| `IAudioFacade` | `PlayEffect`, `PlayMusic`, `PauseMusic`, `ResumeMusic`, `StopMusic` | US12; niet `PlaySound` omdat Windows daar een macro voor heeft |
| `Clock` | `GetUnscaledDeltaTime`, `SetTimeScale` | US04 en US06 |
| `ParticleSystem` | hernoemd naar `ParticleEmitter` | Naam uit de acceptatiecriteria van US101 |
| `PolygonCollider` | verwijderd | Niet nodig voor de acceptatiecriteria van US14 |
| `Button` | erft van `Text` | Een knop heeft een label |
| `LevelEditor` | naar de interne laag (`src/editor`) | Engine opent hem met een sneltoets; de game roept hem niet aan |
| Nieuw | `Tween` (US10), `SaveSystem` (US11), `NavigationAgent`, `AIStateMachine`, `NavigationSystem` (US13), `FpsCounter` (US04), `LevelLoader` (US01) | Elke user story heeft een plek in de code en het diagram |
| `ScriptRegistry`, `SpawnPoint`, `LevelLoadResult`, `Rect`, `Math` | (nog) niet overgenomen | Horen bij US01; komen terug bij het overzetten van de US01-branch |
