#include "scripts/LevelController.h"

#include <string>

#include <engine/input/Input.h>
#include <engine/world/SceneManager.h>

#include "levels/CampaignProgress.h"

void LevelController::OnUpdate(float /*deltaTime*/)
{
	engine::SceneManager* scenes = GetScene()->GetSceneManager();

	if (engine::Input::GetKeyDown(engine::KeyCode::R))
		scenes->ReloadLevel();

	if (engine::Input::GetKeyDown(engine::KeyCode::N))
	{
		const std::string& levelName = scenes->GetCurrentLevelName();
		int number = 0;
		if (levelName.rfind("Level", 0) == 0)
		{
			for (std::size_t index = 5; index < levelName.size(); ++index)
				number = number * 10 + (levelName[index] - '0');
		}
		CampaignProgress::Complete(number);

		if (levelName == "Level10")
			scenes->LoadScene("Jumpscare");
		else
			scenes->PushScene("Win");
	}

	if (engine::Input::GetKeyDown(engine::KeyCode::Escape))
		scenes->PushScene("Pause");
}
