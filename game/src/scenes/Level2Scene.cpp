#include "scenes/Level2Scene.h"

#include <engine/world/SceneManager.h>

void Level2Scene::OnLoad()
{
	// The player of Level 1 is still there: the level file only puts them at the start of this level.
	SpawnPlayer();
	LoadLevelFile("assets/levels/level2.json");

	// This is the last level, so the goal takes the player back to the menu instead.
	if (engine::LevelTrigger* goal = MakeGoal())
		goal->onReached = [this]()
		{
			GetSceneManager()->LoadScene("Menu");
		};

	CreateTitle("Level 2: the player came along. Walk to the green stone");
	CreateControls();
}
