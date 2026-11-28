#pragma once

#include <engine/world/Scene.h>

// Start screen of the validation app (US02). Enter starts gameplay, 3 opens the input demo.
class MenuScene : public engine::Scene
{
	public:
		void OnLoad() override;
};
