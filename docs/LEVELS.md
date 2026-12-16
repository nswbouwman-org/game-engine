# Navigating between levels (US07)

A level is a `Scene` that is registered in an order. `LoadLevel`, `LoadNextLevel`, `ReloadLevel` and
`UnloadLevel` on the `SceneManager` start, restart and remove levels. The objects of a level themselves come
from a JSON file ([US01](ARCHITECTURE.md#levels-us01)), so a new level needs no extra engine code.

```cpp
LevelRegistry registry;
registry.Load("assets/levels/levels.json"); // ordered list of id + path
registry.ApplyTo(scenes, [](SceneManager& s, const LevelEntry& e) {
	s.RegisterLevel(e.id, [e] {
		return std::make_unique<CampaignLevelScene>(e.id, e.path);
	});
});
scenes.LoadLevel("Level1");
scenes.LoadNextLevel();
scenes.ReloadLevel();
scenes.UnloadLevel();
```

`CampaignLevelScene` loads the JSON path from the manifest, spawns the persistent player / HUD, and binds the Goal trigger.

## Level editor (US105)

The editor is **in-game only** (no separate tool). Code lives under `engine/src/editor/` and is not part of the public API. Press **F3** in a loaded level for design mode: the clock pauses, gameplay and physics stop, and the editor overlays run on top of the frozen scene.

### Wiring (`BindLevelEditor`)

The validation app owns a `LevelRegistry` and registers levels from the same manifest the editor edits.
Wiring lives in `game/src/levels/CampaignLevels` (next to `CampaignProgress`), not in the engine:

```cpp
LevelRegistry levelRegistry;
levelRegistry.Load(CampaignLevelsManifest);
RegisterCampaignLevels(scenes, levelRegistry); // SetLevelCount + RegisterLevel per entry
engine.BindLevelEditor(&levelRegistry, CampaignLevelsManifest,
	[&] { RegisterCampaignLevels(scenes, levelRegistry); });
```

`BindLevelEditor` stores the registry, manifest path, and a **rebind** callback. After Ctrl+N / Ctrl+Delete / Ctrl+Up/Down the editor saves `levels.json` and calls that callback so `SceneManager` registrations and `CampaignProgress::SetLevelCount` match the new order. Play order, door list, and editor CRUD share one file.

### What you can edit

| Editable | Not editable |
| --- | --- |
| World objects from the level JSON (trees, rocks, Goal, …) | `UIObject`s, HUD labels (`LevelControls`, `LevelTitle`, `LevelHelp`) |
| Position, rotation, scale, sprite texture | Objects with tag `Player` or `persistent == true` |
| Add / delete via palette and Delete | Children of the player; editor UI itself (`EditorUI_*`) |

Selection uses an AABB (box collider if present, otherwise a scaled default). Undo/redo covers place, delete, transform, and sprite changes (`EditorCommand` / `EditorHistory`).

### Palette and panels

The left palette scans `assets/sprites` for `.png`/`.bmp` when design mode opens (skips `ui/`, `player/`, and `logo.png`). New placements default to tag `Obstacle` with a 32×32 collider. The right panel shows the selection’s name, axes, scale, and current sprite path.

| Key | Action |
| --- | --- |
| Click palette / mouse wheel | Browse sprites; with no selection, click world to place; with a selection, palette sets that object's sprite |
| LMB | Select / drag world objects (middle of the screen; side panels ignore world clicks) |
| WASD | Pan the camera (detached from the player while editing) |
| Delete / Backspace | Remove selection |
| Ctrl+S | Save US01 JSON (`scene.GetLevelPath()`, or `assets/levels/<scene>.json`) |
| Ctrl+Z / Y | Undo / redo |
| Ctrl+N | Create a new empty level in `levels.json` (+ minimal JSON: spawn, empty `objects`, no asset paths) |
| Ctrl+Delete | Remove current level from the manifest (refuses if it is the only entry) |
| Ctrl+Up/Down | Reorder current level in the manifest |
| F3 | Exit design mode (unpause; camera follows the player again) |

Ctrl+Delete removes the entry from the manifest only; the level JSON file stays on disk.

### Sharing a level

1. Copy the US01 file (for example `game/assets/levels/level3.json`).
2. Add an entry to `game/assets/levels/levels.json`:

```json
{ "id": "Level3", "path": "assets/levels/level3.json" }
```

3. Restart (or create/reorder in the editor so rebind runs). The door list and `LoadNextLevel` order follow that array.

To drop a level from the campaign without deleting the file, remove its entry from `levels.json` (or use Ctrl+Delete in design mode).

### Limits

- No standalone editor executable; F3 only works while a level scene is active.
- Background colour, music and spawn points are not edited in the UI; change them in the JSON (or rely on the Ctrl+N template: empty music, plain background, player spawn, no Goal until you place one).
- Palette does not configure custom tags/colliders per sprite beyond the Obstacle default.
- Manifest delete does not delete the JSON file on disk.
- Design mode freezes the whole clock; pause menu / win screen are separate scenes, not the editor.

## Minimum

| Criterion | How |
| --- | --- |
| At least 2 levels | `assets/levels/levels.json` + `CampaignLevelScene` |
| `loadLevel`, `reloadLevel`, `unloadLevel` | `SceneManager::LoadLevel`, `ReloadLevel`, `UnloadLevel` |
| Old objects are cleaned up | The old scene is destroyed with all its GameObjects before the new one is created |

## Medium

| Criterion | How |
| --- | --- |
| Next level at the goal | `LevelTrigger` on the goal object. The target (tag `Player`) inside its area starts `LoadNextLevel()`, or `nextLevel`, or runs `onReached` |
| Designated objects persist | `GameObject::persistent = true`. The object and its children (and the main camera if it is a child) move to the next level and do not get `OnStart` again |
| Loading screen | `SceneManager::Render` draws a loading screen while a level is pending. The old level stands still behind it and the screen stays at least `SetLoadingScreenDuration` seconds (0.5 by default, real time). The next level is built on a background thread while the screen keeps moving (US02) |

## Good to know

- A switch happens at the end of the frame (step 7 of `Engine::Run`), like `LoadScene`. The loading screen is drawn at
  least once before the old level is removed.
- `LoadScene` (for example the menu) does not carry persistent objects: it cleans up everything.
- A persistent object under a normal parent leaves that parent and keeps its place in the world.
- A level file only holds objects, background, music and spawn points. Per-level settings are not carried over, and the music stops when a level is left.
- `LevelTrigger` checks the position of the target against a rectangle. TODO(US14 Medium): use trigger colliders and `CollisionEvent`.
- Maximum (regions that load by player position, no loading screen) is not implemented: TODO(US07 Maximum).

## Validation app

**Start** on the menu opens three save slots and begins Level 1 in the slot you pick. **Load** continues a filled slot at the next open level. **Settings** lists the controls; pause has the same screen, plus **Save** for the three slots. Order for play and the editor comes from `game/assets/levels/levels.json`. The door list size follows that manifest (`CampaignProgress::SetLevelCount`); unlock still uses visit/complete.
In a level: `Shift` sprints, `R` restarts, `N` opens a win screen over the level, `Esc` opens a pause menu (the level stays loaded) and `Esc` again closes it. `F3` opens the level editor (shortcuts in the design-mode panel and in the table above). Health and sprint share the two slots of one frame in the corner. The ground is the scene background color.
Pause has Resume, Restart, Save, Levels, Settings and Menu. The level list is pages of doors. A finished level has stars, an open level has an arrow, a locked level has a lock, and a circle with no level is dark. Level 1 is always open. Finishing a level opens the next one.
The win screen has Again (restart this level) and Next (load the next level, or the main menu if there is none). Reaching the goal opens that same screen. Close and `Esc` on the win screen return to the main menu. Pause **Menu** returns to the main menu and leaves the three save files on disk. Share a level by copying its US01 JSON and listing it in `levels.json`. A larger window scales the 1280×720 picture. The program is `Dungeon Fawler.exe`.
