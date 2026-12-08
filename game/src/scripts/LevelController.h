#pragma once

#include <engine/components/BehaviourScript.h>

// Hotkeys for the levels of the validation app (US07), so the client can see every level quickly:
// R restarts the current level, N skips to the next level, Escape opens the pause menu (US02).
class LevelController : public engine::BehaviourScript
{
	public:
		void OnUpdate(float deltaTime) override;
};
