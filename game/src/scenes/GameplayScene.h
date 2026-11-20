#pragma once

#include <engine/world/Scene.h>

// Playable demo: a player you control with arrow keys or WASD (US02, US05).
class GameplayScene : public engine::Scene
{
	public:
		void OnLoad() override;
};
