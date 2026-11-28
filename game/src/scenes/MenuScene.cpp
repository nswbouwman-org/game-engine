#include "scenes/MenuScene.h"

#include <engine/components/Sprite.h>
#include <engine/core/Logger.h>
#include <engine/ui/Text.h>
#include <engine/world/Camera.h>

#include "scripts/SceneSwitcher.h"

void MenuScene::OnLoad()
{
	auto* camera = CreateGameObject<engine::Camera>("MainCamera");
	camera->backgroundColor = { 0.10f, 0.12f, 0.22f, 1.0f };
	camera->GetTransform().position = { 640.0f, 360.0f }; // midden van een venster van 1280x720
	SetMainCamera(camera);

	auto* logo = CreateGameObject("Logo");
	logo->GetTransform().position = { 640.0f, 320.0f };
	logo->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/logo.png";

	// Tekst wordt pas zichtbaar als US08 (DrawText) klaar is.
	auto* hint = CreateGameObject<engine::Text>("Hint");
	hint->text = "Druk op Enter om te starten";
	hint->GetTransform().position = { 640.0f, 480.0f };

	auto* controls = CreateGameObject("MenuControls");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Enter, "Gameplay");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Num1, "Gameplay");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Num2, "ComponentDemo");

	// Tot US08 klaar is, staan de keuzes in de console.
	engine::Logger::Log("Menu: Enter/1 = gameplay, 2 = component-demo (US05)");

	// TODO(US02/US08): echte menuknoppen.
}
