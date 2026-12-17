#include "scenes/AiTestScene.h"

#include <engine/components/BoxCollider.h>
#include <engine/components/Sprite.h>
#include <engine/input/KeyCode.h>
#include <engine/world/Camera.h>

#include "levels/LevelBounds.h"
#include "scripts/SceneSwitcher.h"

void AiTestScene::OnLoad()
{
	engine::GameObject* player = SpawnPlayer();
	player->GetTransform().position = { LevelBounds::MapWidth * 0.5f, LevelBounds::MapHeight * 0.5f };
	GetMainCamera()->backgroundColor = { 0.20f, 0.36f, 0.22f, 1.0f };

	// 80 rocks in a loose grid of 10 by 8, every other row shifted, so the guards must walk around them.
	for (int row = 0; row < 8; ++row)
	{
		for (int column = 0; column < 10; ++column)
		{
			auto* rock = CreateGameObject("Rock");
			const float shift = (row % 2 == 0) ? 0.0f : 120.0f;
			rock->GetTransform().position = { LevelBounds::MinX + 100.0f + column * 250.0f + shift,
				LevelBounds::MinY + 80.0f + row * 200.0f };
			rock->GetTransform().scale = { 2.0f, 2.0f };
			rock->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/rock.png";
			auto* collider = rock->AddComponent<engine::BoxCollider>();
			collider->width = 48.0f;
			collider->height = 32.0f;
		}
	}

	CreateTitle("AI TEST");
	CreateGameObject("AiTestControls")->AddComponent<SceneSwitcher>(engine::KeyCode::Escape, "Menu");
}

void AiTestScene::OnStart()
{
	BuildNavigationGrid();

	// 20 guards spread over the field: 5 columns by 4 rows.
	for (int row = 0; row < 4; ++row)
	{
		for (int column = 0; column < 5; ++column)
			SpawnGuard({ LevelBounds::MinX + 250.0f + column * 550.0f, LevelBounds::MinY + 180.0f + row * 400.0f });
	}
}
