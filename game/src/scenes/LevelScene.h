#pragma once

#include <string>

#include <engine/components/LevelTrigger.h>
#include <engine/level/LevelLoader.h>
#include <engine/world/Scene.h>

// Building blocks that the levels of the validation app share (US07).
// The objects of a level (rocks, goal), its background and its start position are in a JSON file (US01).
// A level inherits from this and only adds what a file cannot hold, such as the player and the goal behaviour.
class LevelScene : public engine::Scene
{
	protected:
		// Loads assets/levels/<file>. A missing or broken file is logged by the engine and the level stays empty.
		void LoadLevelFile(const std::string& path);

		// The player stays when the next level starts, so only the first level creates it.
		// A later level finds it again. Call this before LoadLevelFile: the file (US01) puts the player
		// at its spawn point "player".
		engine::GameObject* SpawnPlayer();

		// Gives the object called "Goal" from the level file the behaviour of a goal.
		// By default that starts the next level. Set onReached to do something else.
		engine::LevelTrigger* MakeGoal();

		// Floor tiles draw under the player. Small plants draw above the floor and under the player.
		void OrderSprites();

		// The level name, drawn in the pixel font at the top of the screen.
		void CreateTitle(const std::string& title);

		// One stats frame: health in the upper slot, sprint in the slot below it.
		void CreateVitals();

		// R restarts the level, N opens the win screen, Escape opens the pause menu.
		void CreateControls();

		// The pathfinding grid for the guards (US13), over the field inside the border.
		// Call this in OnStart: then every object of the level exists, and it runs on the main thread.
		void BuildNavigationGrid();

		// A guard (US13) that wanders near position, chases the player when it sees them and walks back.
		// Its states are in assets/ai/guard.json. Call BuildNavigationGrid first.
		engine::GameObject* SpawnGuard(engine::Point position);
};
