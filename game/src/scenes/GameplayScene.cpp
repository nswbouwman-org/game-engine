#include "scenes/GameplayScene.h"

#include <engine/core/Logger.h>
#include <engine/level/LevelLoader.h>
#include <engine/components/Animator.h>
#include <engine/components/Sprite.h>
#include <engine/ui/HealthBar.h>
#include <engine/ui/Text.h>
#include <engine/world/Camera.h>

#include "scripts/HudController.h"
#include "scripts/PlayerController.h"
#include "scripts/SceneSwitcher.h"

std::string GameplayScene::s_levelPath = "assets/levels/level1.json";

void GameplayScene::SetLevelPath(const std::string& path)
{
	s_levelPath = path;
}

void GameplayScene::OnLoad()
{
	engine::GameObject* player = nullptr;
	if (!engine::LevelLoader::Load(*this, s_levelPath))
	{
		engine::Logger::LogError("Gameplay scene has no level. Check " + s_levelPath);

		auto* camera = CreateGameObject<engine::Camera>("MainCamera");
		camera->backgroundColor = { 0.20f, 0.12f, 0.12f, 1.0f };
		camera->GetTransform().position = { 640.0f, 360.0f };
		SetMainCamera(camera);
	}
	else
	{
		player = FindByTag("Player");
		if (player != nullptr)
		{
			player->AddComponent<PlayerController>()->speed = 220.0f;
			player->AddComponent<engine::Animator>()->Load("assets/animations/player.json");

		}

		engine::Camera* camera = GetMainCamera();
		if (camera == nullptr)
		{
			camera = CreateGameObject<engine::Camera>("MainCamera");
			camera->backgroundColor = GetBackground();
			SetMainCamera(camera);
		}
		if (player != nullptr && camera->GetParent() == nullptr)
		{
			camera->GetTransform().position = { 0.0f, 0.0f };
			camera->SetParent(player);
		}
	}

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

	auto* controls = CreateGameObject("GameplayControls");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Escape, "Menu");
}
