#include "scenes/MenuScene.h"

#include <engine/components/Sprite.h>
#include <engine/ui/Button.h>
#include <engine/ui/Text.h>
#include <engine/world/Camera.h>
#include <engine/world/SceneManager.h>
#include <engine/core/Logger.h>

#include "scripts/SceneSwitcher.h"
#include "scripts/SpeedTestMover.h"

void MenuScene::OnLoad()
{
	auto* camera = CreateGameObject<engine::Camera>("MainCamera");
	camera->backgroundColor = { 0.10f, 0.12f, 0.22f, 1.0f };
	camera->GetTransform().position = { 640.0f, 360.0f }; // center of a 1280x720 window
	SetMainCamera(camera);

	auto* logo = CreateGameObject("Logo");
	logo->GetTransform().position = { 640.0f, 320.0f };
	logo->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/logo.png";

	auto* startButton = CreateGameObject<engine::Button>("StartButton");
	startButton->anchor = engine::UIAnchor::TopCenter;
	startButton->text = "Start";
	startButton->size = 28;
	startButton->width = 120.0f;
	startButton->height = 40.0f;
	startButton->GetTransform().position = { -startButton->width * 0.5f, 420.0f };
	startButton->onClick = [this]() { GetSceneManager()->LoadScene("Gameplay"); };

	// Keyboard shortcut to the input demo (US03).
	auto* controls = CreateGameObject("MenuControls");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Num3, "InputDemo");
	engine::Logger::Log("Menu: 3 = input demo (US03)");

	// Test object for gameplay speed (US06).
	auto* mover = CreateGameObject("SpeedTestMover");
	mover->GetTransform().position = { 640.0f, 580.0f };
	mover->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/rock.png";
	mover->AddComponent<SpeedTestMover>();
}
