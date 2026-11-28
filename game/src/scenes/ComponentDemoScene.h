#pragma once

#include <engine/world/Scene.h>

// Demo voor US05: objecten met verschillend gedrag door verschillende componenten,
// en componenten tijdens het spelen toevoegen en verwijderen (zie ComponentDemoController).
class ComponentDemoScene : public engine::Scene
{
	public:
		void OnLoad() override;
};
