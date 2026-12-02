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

		// Gives the object called "Goal" from the level file the behaviour of a goal:
		// when the player reaches it, the next level starts.
		// Set nextLevel or onReached on the returned trigger to do something else.
		engine::LevelTrigger* MakeGoal();

		// A title and the controls in the top-left corner of the screen.
		void CreateTitle(const std::string& title);

		// R restarts the level, N skips to the next level (to show the client quickly), Escape goes to the menu.
		void CreateControls();
};
