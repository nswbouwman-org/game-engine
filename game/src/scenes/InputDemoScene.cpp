#include "scenes/InputDemoScene.h"

#include <engine/components/Sprite.h>
#include <engine/world/Camera.h>

#include "scripts/InputEventLogger.h"
#include "scripts/PlayerController.h"
#include "scripts/SceneSwitcher.h"

void InputDemoScene::OnLoad()
{
	// Fixed camera in the center: screen pixels are then equal to world pixels (handy for the mouse).
	auto* camera = CreateGameObject<engine::Camera>("MainCamera");
	camera->backgroundColor = { 0.12f, 0.20f, 0.30f, 1.0f };
	camera->GetTransform().position = { 640.0f, 360.0f };
	SetMainCamera(camera);

	// Moves with the actions MoveLeft/MoveRight/MoveUp/MoveDown.
	auto* player = CreateGameObject("Player");
	player->GetTransform().position = { 640.0f, 360.0f };
	player->GetTransform().scale = { 2.5f, 2.5f };
	auto* sprite = player->AddComponent<engine::Sprite>();
	sprite->texturePath = "assets/sprites/player/idle.png";
	sprite->sourceRect = { 0, 0, 64, 64 };
	player->AddComponent<PlayerController>();

	auto* controls = CreateGameObject("DemoControls");
	controls->AddComponent<InputEventLogger>();
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Escape, "Menu");
}
