#pragma once

#include <engine/world/Scene.h>

// Startscherm van de validatie-app (US02). Enter start de gameplay, 1/2 kiest een demo.
class MenuScene : public engine::Scene
{
	public:
		void OnLoad() override;
};
