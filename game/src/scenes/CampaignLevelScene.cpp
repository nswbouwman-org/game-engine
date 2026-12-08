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

	// Reaching the goal opens the win screen. The last level ends the game instead.
	if (engine::LevelTrigger* goal = MakeGoal())
	{
		goal->onReached = [this]()
		{
			CampaignProgress::Complete(m_number);
			if (m_number == 10)
				GetSceneManager()->LoadScene("Jumpscare");
			else
				GetSceneManager()->PushScene("Win");
		};
	}

	CreateTitle("LEVEL " + std::to_string(m_number));
	CreateVitals();
	CreateControls();
}
