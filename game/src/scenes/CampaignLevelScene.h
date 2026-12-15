#pragma once

#include <string>

#include "scenes/LevelScene.h"

// One campaign level (US07). Id/path come from assets/levels/levels.json.
// Reaching the goal opens the win screen. Progress uses the number in the id (Level1 → 1).
class CampaignLevelScene : public LevelScene
{
	public:
		CampaignLevelScene(std::string levelId, std::string levelPath);

		void OnLoad() override;

	private:
		void BindGoalAndHud();

		std::string m_levelId;
		std::string m_levelPath;
		int m_number = 0;
};
