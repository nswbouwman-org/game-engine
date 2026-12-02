#include "scripts/SceneSwitcher.h"

#include <utility>

#include <engine/input/Input.h>
#include <engine/world/SceneManager.h>

SceneSwitcher::SceneSwitcher(engine::KeyCode key, std::string targetScene, bool isLevel)
	: m_key(key)
	, m_targetScene(std::move(targetScene))
	, m_isLevel(isLevel)
{
}

void SceneSwitcher::OnUpdate(float /*deltaTime*/)
{
	if (!engine::Input::GetKeyDown(m_key))
		return;

	engine::SceneManager* scenes = GetScene()->GetSceneManager();
	if (m_isLevel)
		scenes->LoadLevel(m_targetScene);
	else
		scenes->LoadScene(m_targetScene);
}
