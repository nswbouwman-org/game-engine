#include "scenes/GameplayScene.h"

#include <engine/components/Sprite.h>
#include <engine/world/Camera.h>

#include "scripts/PlayerController.h"
#include "scripts/SceneSwitcher.h"
#include "scripts/Rotator.h"

void GameplayScene::OnLoad()
{
	// De speler
	auto* player = CreateGameObject("Player");
	player->tag = "Player";
	player->GetTransform().position = { 640.0f, 360.0f };
	player->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/player.png";
	player->AddComponent<PlayerController>();

	// De camera is een child van de speler, dus hij beweegt mee.
	auto* camera = CreateGameObject<engine::Camera>("MainCamera");
	camera->backgroundColor = { 0.20f, 0.36f, 0.22f, 1.0f };
	camera->SetParent(player);
	SetMainCamera(camera);

	// Een paar stenen, zodat je ziet dat de wereld stil staat en de camera beweegt.
	for (int i = 0; i < 6; ++i)
	{
		auto* rock = CreateGameObject("Rock");
		rock->GetTransform().position = { 160.0f + 200.0f * static_cast<float>(i), (i % 2 == 0) ? 180.0f : 540.0f };
		rock->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/rock.png";
		rock->AddComponent<Rotator>()->speed = 90.0f;
	}

	// Escape: terug naar het menu.
	auto* controls = CreateGameObject("GameplayControls");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Escape, "Menu");

	// TODO(US01): deze scene later uit een levelbestand laden met LevelLoader.
}
