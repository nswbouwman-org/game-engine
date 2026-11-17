# Klassendiagrammen

**`0-klassendiagram`** is het volledige klassendiagram in één plaat: wereld, UI, componenten,
input en events, en de interne laag met facades, ServiceLocator en EventQueue. Gebruik dit in het
technisch document. Kleine hulpklassen (Point, Color, Clock, Logger, KeyCode, ...) staan in diagram 5.

Daarnaast zijn er vijf kleinere plaatjes die op één deel inzoomen, handig voor uitleg of een presentatie:

| # | Bestand | Laat zien |
| --- | --- | --- |
| 1 | `1-overzicht` | De vier lagen (game, publieke API, intern, libraries) met alle klassenamen |
| 2 | `2-wereld` | Engine, SceneManager, Scene, GameObject, Transform, Camera en UI: wie is eigenaar van wat |
| 3 | `3-componenten` | Component en alle componenten die ervan erven |
| 4 | `4-facades-en-services` | Hoe componenten via interfaces en de ServiceLocator bij SFML en Box2D komen |
| 5 | `5-input-events-en-overig` | Input, events, tijd, debug, level/save en de interne systemen |

Kleuren: **groen** = publieke API (`engine/include`), **grijs** = intern (`engine/src`),
**blauw** = game, **oranje** = library. `(USxx)` achter een naam = nog een lege basis voor die user story.

## Aanpassen

De `.puml`-bestanden zijn de bron; de `.png`'s worden ervan gemaakt. Pas na een wijziging in de code
ook het diagram aan (Definition of Done). `stijl.iuml` bevat de kleuren voor alle diagrammen.

Plaatjes opnieuw maken:
- **Visual Studio Code** met de extensie *PlantUML*: open een `.puml` en kies *Export Current Diagram*.
- **Command line** (Java nodig): `java -jar plantuml.jar -tpng docs/uml/*.puml`
