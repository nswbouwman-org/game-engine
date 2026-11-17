#pragma once

#include <engine/world/Scene.h>

// Speelbare demo: een speler die je met de pijltjes of WASD bestuurt (US02, US05).
class GameplayScene : public engine::Scene
{
	public:
		void OnLoad() override;
};
