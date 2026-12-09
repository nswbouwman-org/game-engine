#include "scripts/LevelController.h"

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
		const int number = CampaignProgress::NumberFromName(scenes->GetCurrentLevelName());
		CampaignProgress::Complete(number);
		scenes->PushScene("Win");
	}

	if (engine::Input::GetKeyDown(engine::KeyCode::Escape))
		scenes->PushScene("Pause");
}
