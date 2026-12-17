#pragma once

#include <engine/world/Scene.h>

// Start screen (US02). Start opens level 1, Settings lists the controls, Quit closes the window.
class MenuScene : public engine::Scene
{
	public:
		void OnLoad() override;
};
