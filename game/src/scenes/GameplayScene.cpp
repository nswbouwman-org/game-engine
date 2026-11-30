#include "scenes/GameplayScene.h"

#include <engine/components/Animator.h>
#include <engine/components/Sprite.h>
#include <engine/ui/HealthBar.h>
#include <engine/ui/Text.h>
#include <engine/world/Camera.h>

#include "scripts/HudController.h"
#include "scripts/PlayerController.h"
#include "scripts/SceneSwitcher.h"
#include "scripts/Rotator.h"

void GameplayScene::OnLoad()
{
	// The player
	auto* player = CreateGameObject("Player");
	player->tag = "Player";
	player->GetTransform().position = { 640.0f, 360.0f };
	player->GetTransform().scale = { 3.0f, 3.0f };
	player->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/soldier_red.png";
	player->AddComponent<engine::Animator>()->Load("assets/animations/player.json");
	player->AddComponent<PlayerController>();

	// The camera is a child of the player, so it moves with them.
	auto* camera = CreateGameObject<engine::Camera>("MainCamera");
	camera->backgroundColor = { 0.20f, 0.36f, 0.22f, 1.0f };
	camera->SetParent(player);
	SetMainCamera(camera);

	// A few rocks so you can see the world stays still while the camera moves.
	for (int i = 0; i < 6; ++i)
	{
		auto* rock = CreateGameObject("Rock");
		rock->GetTransform().position = { 160.0f + 200.0f * static_cast<float>(i), (i % 2 == 0) ? 180.0f : 540.0f };
		rock->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/rock.png";
		rock->AddComponent<Rotator>()->speed = 90.0f;
	}

	// HUD
	auto* healthBar = CreateGameObject<engine::HealthBar>("HealthBar");
	healthBar->anchor = engine::UIAnchor::TopLeft;
	healthBar->GetTransform().position = { 16.0f, 16.0f };
	healthBar->width = 220.0f;
	healthBar->height = 22.0f;
	healthBar->health = 100.0f;
	healthBar->maxHealth = 100.0f;

	auto* timer = CreateGameObject<engine::Text>("Timer");
	timer->anchor = engine::UIAnchor::TopRight;
	timer->GetTransform().position = { -110.0f, 16.0f };
	timer->size = 22;
	timer->text = "00:00";

	auto* hud = CreateGameObject("Hud");
	hud->AddComponent<HudController>()->SetTargets(healthBar, timer);

	// Escape: back to the menu.
	auto* controls = CreateGameObject("GameplayControls");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Escape, "Menu");

	// TODO(US01): load this scene from a level file later using LevelLoader.
}
