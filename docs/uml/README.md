# Class diagrams

**`0-klassendiagram`** is the full class diagram in one image: world, UI, components,
input and events, and the internal layer with facades, ServiceLocator and EventQueue. Use this in the
technical document. Small helper classes (Point, Color, IntRect, Clock, Logger, KeyCode, ...) are in diagram 5.

In addition there are five smaller images that zoom in on one part, useful for explanation or a presentation:

| # | File | Shows |
| --- | --- | --- |
| 1 | `1-overzicht` | The four layers (game, public API, internal, libraries) with all class names |
| 2 | `2-wereld` | Engine, SceneManager, Scene, GameObject, Transform, Camera and UI: who owns what |
| 3 | `3-componenten` | Component and all components that inherit from it |
| 4 | `4-facades-en-services` | How components reach SFML and Box2D via interfaces and the ServiceLocator |
| 5 | `5-input-events-en-overig` | Input, events, time, debug, level/save and the internal systems |

Colors: **green** = public API (`engine/include/engine`), **gray** = internal (`engine/src`),
**blue** = game, **orange** = library. `(USxx)` after a name = still an empty stub for that user story.
`LevelLoader`, `SpawnPoint` and `ParticleEmitter` are implemented, so they are not marked as a stub. `SaveSystem` (US11) still is.

## Editing

The `.puml` files are the source; the `.png`s are generated from them. After a code change,
update the diagram as well (Definition of Done). `stijl.iuml` holds the colors for all diagrams.

Regenerate images:
- **Visual Studio Code** with the *PlantUML* extension: open a `.puml` and choose *Export Current Diagram*.
- **Command line** (Java required): `java -jar plantuml.jar -tpng docs/uml/*.puml`
