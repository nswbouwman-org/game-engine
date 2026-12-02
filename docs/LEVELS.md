# Navigating between levels (US07)

A level is a `Scene` that is registered in an order. `LoadLevel`, `LoadNextLevel`, `ReloadLevel` and
`UnloadLevel` on the `SceneManager` start, restart and remove levels. The objects of a level themselves come
from a JSON file ([US01](ARCHITECTURE.md#levels-us01)), so a new level needs no extra engine code.

```cpp
scenes.RegisterLevel<Level1Scene>("Level1");   // the order of registration is the order of the levels
scenes.RegisterLevel<Level2Scene>("Level2");
scenes.LoadLevel("Level1");                    // the first level loads at once
scenes.LoadNextLevel();                        // Level2, at the end of the frame, behind a loading screen
scenes.ReloadLevel();                          // start the current level over
scenes.UnloadLevel();                          // remove it, persistent objects included

void Level1Scene::OnLoad()
{
	// The player is created once and stays: GameObject::persistent = true.
	LevelLoader::Load(*this, "assets/levels/level1.json"); // puts a carried player at the spawn point "player"
}
```

## Minimum

| Criterion | How |
| --- | --- |
| At least 2 levels | `RegisterLevel` in `main.cpp`: Level1 and Level2 |
| `loadLevel`, `reloadLevel`, `unloadLevel` | `SceneManager::LoadLevel`, `ReloadLevel`, `UnloadLevel` |
| Old objects are cleaned up | The old scene is destroyed with all its GameObjects before the new one is created |

## Medium

| Criterion | How |
| --- | --- |
| Next level at the goal | `LevelTrigger` on the goal object. The target (tag `Player`) inside its area starts `LoadNextLevel()`, or `nextLevel`, or runs `onReached` |
| Designated objects persist | `GameObject::persistent = true`. The object and its children (and the main camera if it is a child) move to the next level and do not get `OnStart` again |
| Loading screen | `SceneManager::Render` draws a loading screen while a level is pending. The old level stands still behind it and stays at least `SetLoadingScreenDuration` seconds (0.5 by default, real time) |

## Good to know

- A switch happens at the end of the frame (step 7 of `Engine::Run`), like `LoadScene`. The loading screen is drawn at
  least once before the old level is removed.
- `LoadScene` (for example the menu) does not carry persistent objects: it cleans up everything.
- A persistent object under a normal parent leaves that parent and keeps its place in the world.
- A level file only holds objects, background, music and spawn points. Per-level settings are not carried over, and the music stops when a level is left.
- `LevelTrigger` checks the position of the target against a rectangle. TODO(US14 Medium): use trigger colliders and `CollisionEvent`.
- Maximum (regions that load by player position, no loading screen) is not implemented: TODO(US07 Maximum).

## Validation app

The menu button "Levels" (or key `4`) starts Level1. The levels are the files `game/assets/levels/level1.json` and
`level2.json` (US01): objects, hierarchy, background, music and the spawn point of the player. In a level: `R` restarts, `N` skips to the next level (cheat for the demo), `Esc` goes to the menu,
walking to the green stone starts the next level. In Level2 the stone goes back to the menu.
