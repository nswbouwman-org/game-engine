#include "scripts/SceneSwitcher.h"

#include <utility>

#include <engine/input/Input.h>
#include <engine/world/SceneManager.h>

SceneSwitcher::SceneSwitcher(engine::KeyCode key, std::string targetScene)
	: m_key(key)
	, m_targetScene(std::move(targetScene))
{
}

void SceneSwitcher::OnUpdate(float /*deltaTime*/)
{
	if (engine::Input::GetKeyDown(m_key))
		GetScene()->GetSceneManager()->LoadScene(m_targetScene);
}
