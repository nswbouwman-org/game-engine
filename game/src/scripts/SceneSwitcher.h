#pragma once

#include <string>

#include <engine/components/BehaviourScript.h>
#include <engine/input/KeyCode.h>

// Switches scene when you press a key.
// Shows that a component can receive arguments via AddComponent:
//     object->AddComponent<SceneSwitcher>(engine::KeyCode::Enter, "Gameplay");
class SceneSwitcher : public engine::BehaviourScript
{
	public:
		SceneSwitcher(engine::KeyCode key, std::string targetScene);

		void OnUpdate(float deltaTime) override;

	private:
		engine::KeyCode m_key;
		std::string m_targetScene;
};
