#include "scenes/ComponentDemoScene.h"

#include <string>
#include <vector>

#include <engine/components/Sprite.h>
#include <engine/world/Camera.h>

#include "scripts/ComponentDemoController.h"
#include "scripts/Rotator.h"
#include "scripts/SceneSwitcher.h"

void ComponentDemoScene::OnLoad()
{
	auto* camera = CreateGameObject<engine::Camera>("MainCamera");
	camera->backgroundColor = { 0.22f, 0.16f, 0.28f, 1.0f };
	camera->GetTransform().position = { 640.0f, 360.0f };
	SetMainCamera(camera);

	// Vijf stenen: de even stenen draaien (Rotator), de oneven niet. Zelfde object, ander gedrag.
	std::vector<engine::GameObject*> rocks;
	for (int i = 0; i < 5; ++i)
	{
		auto* rock = CreateGameObject("Rock " + std::to_string(i + 1));
		rock->GetTransform().position = { 240.0f + 200.0f * static_cast<float>(i), 360.0f };
		rock->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/rock.png";

		if (i % 2 == 0)
		{
			auto* rotator = rock->AddComponent<Rotator>();
			rotator->speed = 45.0f * static_cast<float>(i + 1);
			rotator->logLifecycle = true;
		}
		rocks.push_back(rock);
	}

	auto* controls = CreateGameObject("DemoControls");
	controls->AddComponent<ComponentDemoController>(rocks);
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Escape, "Menu");
}
