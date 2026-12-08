#pragma once

#include <engine/world/Scene.h>

// The controls that used to sit in the corner of a level. Pushed from the main menu and from pause.
class SettingsScene : public engine::Scene
{
	public:
		void OnLoad() override;
		void OnUpdate(float deltaTime) override;
};
