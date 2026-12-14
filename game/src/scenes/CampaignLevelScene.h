#pragma once

#include "scenes/LevelScene.h"

// One level of the validation game (US07). The number picks assets/levels/levelN.json.
// Reaching the goal opens the win screen. Next there loads the following level.
// On the last enabled level, Next returns to the menu.
class CampaignLevelScene : public LevelScene
{
	public:
		explicit CampaignLevelScene(int number);

		void OnLoad() override;

	private:
		int m_number;
};
