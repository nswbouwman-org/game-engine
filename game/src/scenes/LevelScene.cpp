#include "scenes/LevelScene.h"

#include <engine/components/Animator.h>
#include <engine/components/BoxCollider.h>
#include <engine/components/Sprite.h>
#include <engine/core/Logger.h>
#include <engine/input/KeyCode.h>
#include <engine/ui/Text.h>
#include <engine/world/Camera.h>

#include "scripts/LevelController.h"
#include "scripts/PlayerController.h"
#include "scripts/SceneSwitcher.h"

void LevelScene::LoadLevelFile(const std::string& path)
{
	if (!engine::LevelLoader::Load(*this, path))
		engine::Logger::LogWarning("Level could not be loaded from " + path);
}

engine::GameObject* LevelScene::SpawnPlayer()
{
	engine::GameObject* player = FindByTag("Player");
	if (player != nullptr)
		return player; // carried over from the previous level

	// The same player as in GameplayScene / forest.json.
	player = CreateGameObject("Player");
	player->tag = "Player";
	player->persistent = true; // US07: the player stays when the next level starts
	player->GetTransform().scale = { 3.0f, 3.0f };

	player->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/soldier_red.png";
	auto* collider = player->AddComponent<engine::BoxCollider>();
	collider->width = 22.0f;
	collider->height = 18.0f;
	collider->offset = { 0.0f, 6.0f };
	player->AddComponent<PlayerController>()->speed = 220.0f;
	player->AddComponent<engine::Animator>()->Load("assets/animations/player.json");

	// The camera is a child of the player, so it moves with them and stays with them.
	auto* camera = CreateGameObject<engine::Camera>("MainCamera");
	camera->zoom = 1.15f;
	camera->SetParent(player);
	SetMainCamera(camera);
	return player;
}

engine::LevelTrigger* LevelScene::MakeGoal()
{
	engine::GameObject* goal = FindByName("Goal");
	if (goal == nullptr)
	{
		engine::Logger::LogWarning("The level has no object called Goal");
		return nullptr;
	}

	auto* trigger = goal->AddComponent<engine::LevelTrigger>();
	trigger->width = 96.0f;
	trigger->height = 96.0f;
	return trigger;
}

void LevelScene::CreateTitle(const std::string& title)
{
	auto* titleText = CreateGameObject<engine::Text>("LevelTitle");
	titleText->anchor = engine::UIAnchor::TopLeft;
	titleText->GetTransform().position = { 16.0f, 16.0f };
	titleText->size = 24;
	titleText->text = title;

	auto* helpText = CreateGameObject<engine::Text>("LevelHelp");
	helpText->anchor = engine::UIAnchor::TopLeft;
	helpText->GetTransform().position = { 16.0f, 48.0f };
	helpText->size = 18;
	helpText->text = "R = restart level   N = next level   Esc = menu";
}

void LevelScene::CreateControls()
{
	auto* controls = CreateGameObject("LevelControls");
	controls->AddComponent<LevelController>();
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Escape, "Menu");
}
