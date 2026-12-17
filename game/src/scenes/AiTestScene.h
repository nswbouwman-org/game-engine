#pragma once

#include "scenes/LevelScene.h"

// Test field for US13 Medium: 20 guards between 80 rocks, so well over 100 GameObjects.
// F1 shows the FPS, F2 the route and state of every guard. Opened with T in the main menu; Escape goes back.
class AiTestScene : public LevelScene
{
	public:
		void OnLoad() override;
		void OnStart() override;
};
