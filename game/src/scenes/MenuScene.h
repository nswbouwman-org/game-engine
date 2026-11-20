#pragma once

#include <engine/world/Scene.h>

// Start screen of the validation app (US02). Enter starts gameplay.
class MenuScene : public engine::Scene
{
	public:
		void OnLoad() override;
};
