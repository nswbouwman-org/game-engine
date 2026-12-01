#include "scripts/LevelController.h"

#include <engine/input/Input.h>
#include <engine/world/SceneManager.h>

void LevelController::OnUpdate(float /*deltaTime*/)
{
	engine::SceneManager* scenes = GetScene()->GetSceneManager();

	if (engine::Input::GetKeyDown(engine::KeyCode::R))
		scenes->ReloadLevel();

	if (engine::Input::GetKeyDown(engine::KeyCode::N))
		scenes->LoadNextLevel();
}
