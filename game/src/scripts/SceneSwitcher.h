#pragma once

#include <string>

#include <engine/components/BehaviourScript.h>
#include <engine/input/KeyCode.h>

// Wisselt van scene als je op een toets drukt.
// Laat zien dat een component argumenten kan krijgen via AddComponent:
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
