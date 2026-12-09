#pragma once

#include <engine/components/BehaviourScript.h>

// Hotkeys for the levels of the validation app (US07):
// R restarts the current level, N finishes it, Escape opens the pause menu (US02).
class LevelController : public engine::BehaviourScript
{
	public:
		void OnUpdate(float deltaTime) override;
};
