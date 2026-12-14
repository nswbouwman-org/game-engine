#include "scenes/CampaignLevelScene.h"

#include <string>

#include <engine/world/SceneManager.h>

#include "levels/CampaignProgress.h"

CampaignLevelScene::CampaignLevelScene(int number)
	: m_number(number)
{
}

void CampaignLevelScene::OnLoad()
{
	CampaignProgress::Visit(m_number);
	SpawnPlayer();
	LoadLevelFile("assets/levels/level" + std::to_string(m_number) + ".json");
	OrderSprites();

	// Reaching the goal opens the win screen, which returns to the main menu.
	if (engine::LevelTrigger* goal = MakeGoal())
	{
		goal->onReached = [this]()
		{
			CampaignProgress::Complete(m_number);
			GetSceneManager()->PushScene("Win");
		};
	}

	CreateTitle("LEVEL " + std::to_string(m_number));
	CreateVitals();
	CreateControls();
}
