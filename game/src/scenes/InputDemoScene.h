#pragma once

#include <engine/world/Scene.h>

// Demo for US03: actions from assets/input.json, input events and the mouse (see InputEventLogger).
class InputDemoScene : public engine::Scene
{
	public:
		void OnLoad() override;
};
