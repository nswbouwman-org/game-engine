#include "scenes/MenuScene.h"

#include <engine/components/Sprite.h>
#include <engine/ui/Text.h>
#include <engine/world/Camera.h>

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

	// Text only becomes visible once US08 (DrawText) is done.
	auto* hint = CreateGameObject<engine::Text>("Hint");
	hint->text = "Press Enter to start";
	hint->GetTransform().position = { 640.0f, 480.0f };

	// Test object for gameplay speed (US06).
	auto* mover = CreateGameObject("SpeedTestMover");
	mover->GetTransform().position = { 640.0f, 580.0f };
	mover->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/rock.png";
	mover->AddComponent<SpeedTestMover>();

	auto* controls = CreateGameObject("MenuControls");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Enter, "Gameplay");

	// TODO(US02/US08): real menu buttons, e.g. to jump straight to each demo.
}
