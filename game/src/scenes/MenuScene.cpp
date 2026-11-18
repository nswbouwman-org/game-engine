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
	camera->GetTransform().position = { 640.0f, 360.0f }; // midden van een venster van 1280x720
	SetMainCamera(camera);

	auto* logo = CreateGameObject("Logo");
	logo->GetTransform().position = { 640.0f, 320.0f };
	logo->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/logo.png";

	// Tekst wordt pas zichtbaar als US08 (DrawText) klaar is.
	auto* hint = CreateGameObject<engine::Text>("Hint");
	hint->text = "Druk op Enter om te starten";
	hint->GetTransform().position = { 640.0f, 480.0f };

	// Testobject voor de gameplay-snelheid (US06).
	auto* mover = CreateGameObject("SpeedTestMover");
	mover->GetTransform().position = { 640.0f, 580.0f };
	mover->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/rock.png";
	mover->AddComponent<SpeedTestMover>();

	auto* controls = CreateGameObject("MenuControls");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Enter, "Gameplay");

	// TODO(US02/US08): echte menuknoppen, bijvoorbeeld om direct naar elke demo te gaan.
}
