#include "scenes/Level1Scene.h"

void Level1Scene::OnLoad()
{
	SpawnPlayer();
	LoadLevelFile("assets/levels/level1.json"); // rocks, goal, background and the player's start position

	// Without nextLevel the goal starts the next level in the order of RegisterLevel: Level2.
	MakeGoal();

	CreateTitle("Level 1: walk to the green stone");
	CreateControls();
}
