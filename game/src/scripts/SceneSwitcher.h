#pragma once

#include <string>

#include <engine/components/BehaviourScript.h>
#include <engine/input/KeyCode.h>

// Switches scene when you press a key.
// Shows that a component can receive arguments via AddComponent:
//     object->AddComponent<SceneSwitcher>(engine::KeyCode::Enter, "Gameplay");
//
// For a level (US07), with a loading screen, add true: the target is loaded with LoadLevel instead of LoadScene.
//     object->AddComponent<SceneSwitcher>(engine::KeyCode::Num4, "Level1", true);
class SceneSwitcher : public engine::BehaviourScript
{
	public:
		SceneSwitcher(engine::KeyCode key, std::string targetScene, bool isLevel = false);

		void OnUpdate(float deltaTime) override;

	private:
		engine::KeyCode m_key;
		std::string m_targetScene;
		bool m_isLevel;
};
