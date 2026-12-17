#include "scenes/LevelScene.h"

#include <engine/ai/AIStateMachine.h>
#include <engine/ai/Navigation.h>
#include <engine/ai/NavigationAgent.h>
#include <engine/components/Animator.h>
#include <engine/components/BoxCollider.h>
#include <engine/components/Sprite.h>
#include <engine/core/Color.h>
#include <engine/core/Logger.h>
#include <engine/ui/HealthBar.h>
#include <engine/ui/Image.h>
#include <engine/world/Camera.h>

#include "levels/LevelBounds.h"
#include "ui/PixelText.h"

#include "scripts/GuardController.h"
#include "scripts/LevelController.h"
#include "scripts/PlayerController.h"
#include "scripts/VitalHud.h"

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

	player = CreateGameObject("Player");
	player->tag = "Player";
	player->persistent = true; // US07: the player stays when the next level starts
	player->GetTransform().scale = { 2.5f, 2.5f };

	player->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/player/idle.png";
	auto* collider = player->AddComponent<engine::BoxCollider>();
	collider->width = 26.0f;
	collider->height = 16.0f;
	collider->offset = { 0.0f, 22.0f };
	// Animator first, then the controller, so the facing row is applied after the frame is chosen.
	player->AddComponent<engine::Animator>()->Load("assets/animations/player.json");
	player->AddComponent<PlayerController>()->speed = 220.0f;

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

void LevelScene::OrderSprites()
{
	ForEachGameObject([](engine::GameObject& object)
		{
			engine::Sprite* sprite = object.GetComponent<engine::Sprite>();
			if (sprite == nullptr)
				return;
			if (object.name.rfind("Floor", 0) == 0)
				sprite->sortingOrder = -20;
			else if (object.name.rfind("Detail", 0) == 0)
				sprite->sortingOrder = -10;
		});
}

void LevelScene::CreateTitle(const std::string& title)
{
	const engine::Color keepSheet{ 1.0f, 1.0f, 1.0f, 1.0f };
	DrawPixelText(*this, "LevelTitle", title, 0.0f, 28.0f, 4.0f, keepSheet, engine::UIAnchor::TopCenter, nullptr,
		PixelFont::White);
}

void LevelScene::CreateVitals()
{
	// One stats frame. Health fills the upper slot, sprint the slot under the gold divider.
	constexpr float scale = 4.0f;
	constexpr float left = 16.0f;
	constexpr float top = 16.0f;

	auto* frame = CreateGameObject<engine::Image>("VitalFrame");
	frame->anchor = engine::UIAnchor::TopLeft;
	frame->texturePath = "assets/sprites/ui/stats.png";
	frame->sourceRect = { 0, 0, 84, 30 };
	frame->textureSize = { 84.0f, 30.0f };
	frame->width = 84.0f * scale;
	frame->height = 30.0f * scale;
	frame->GetTransform().position = { left, top };

	const engine::Color trough{ 0.40f, 0.24f, 0.16f, 1.0f };

	auto* health = CreateGameObject<engine::HealthBar>("HealthBar");
	health->anchor = engine::UIAnchor::TopLeft;
	health->width = 52.0f * scale;
	health->height = 4.0f * scale;
	health->GetTransform().position = { left + 28.0f * scale, top + 7.0f * scale };
	health->backgroundColor = trough;
	health->fillColor = { 0.78f, 0.16f, 0.14f, 1.0f };
	health->maxHealth = 100.0f;
	health->health = 100.0f;

	auto* stamina = CreateGameObject<engine::HealthBar>("StaminaBar");
	stamina->anchor = engine::UIAnchor::TopLeft;
	stamina->width = 44.0f * scale;
	stamina->height = 4.0f * scale;
	stamina->GetTransform().position = { left + 29.0f * scale, top + 12.0f * scale };
	stamina->backgroundColor = trough;
	stamina->fillColor = { 0.86f, 0.55f, 0.16f, 1.0f };
	stamina->maxHealth = 100.0f;
	stamina->health = 100.0f;

	CreateGameObject("VitalHud")->AddComponent<VitalHud>();
}

void LevelScene::CreateControls()
{
	auto* controls = CreateGameObject("LevelControls");
	controls->AddComponent<LevelController>();
}

void LevelScene::BuildNavigationGrid()
{
	engine::Navigation::BuildGrid(
		*this, { LevelBounds::MinX, LevelBounds::MinY }, { LevelBounds::MaxX, LevelBounds::MaxY }, 32.0f);
}

engine::GameObject* LevelScene::SpawnGuard(engine::Point position)
{
	auto* guard = CreateGameObject("Guard");
	guard->GetTransform().position = position;
	guard->GetTransform().scale = { 2.5f, 2.5f };

	// The player sheet in red. Animator first, then GuardController, the same order as the player.
	auto* sprite = guard->AddComponent<engine::Sprite>();
	sprite->texturePath = "assets/sprites/player/idle.png";
	sprite->tint = { 1.0f, 0.45f, 0.45f, 1.0f };
	guard->AddComponent<engine::Animator>()->Load("assets/animations/player.json");
	guard->AddComponent<engine::NavigationAgent>();
	guard->AddComponent<engine::AIStateMachine>()->Load("assets/ai/guard.json");
	guard->AddComponent<GuardController>();
	return guard;
}
