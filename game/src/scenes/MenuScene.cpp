#include "scenes/MenuScene.h"
#include "scenes/GameplayScene.h"

#include <engine/components/Sprite.h>
#include <engine/core/Logger.h>
#include <engine/ui/Button.h>
#include <engine/ui/Text.h>
#include <engine/world/Camera.h>
#include <engine/world/SceneManager.h>

#include "scripts/SceneSwitcher.h"
#include "scripts/SpeedTestMover.h"

void MenuScene::OnLoad()
{
	GameplayScene::SetLevelPath("assets/levels/forest.json");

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
	startButton->onClick = [this]()
	{
		GetSceneManager()->LoadScene("Gameplay");
	};

	auto* rocksButton = CreateGameObject<engine::Button>("RocksButton");
	rocksButton->anchor = engine::UIAnchor::TopCenter;
	rocksButton->text = "Rocks";
	rocksButton->size = 28;
	rocksButton->width = 120.0f;
	rocksButton->height = 40.0f;
	rocksButton->GetTransform().position = { -rocksButton->width * 0.5f, 470.0f };
	rocksButton->onClick = [this]()
	{
		GameplayScene::SetLevelPath("assets/levels/rocks.json");
		GetSceneManager()->LoadScene("Gameplay");
	};

	// US07: the levels, with a loading screen between them.
	auto* levelsButton = CreateGameObject<engine::Button>("LevelsButton");
	levelsButton->anchor = engine::UIAnchor::TopCenter;
	levelsButton->text = "Levels";
	levelsButton->size = 28;
	levelsButton->width = 120.0f;
	levelsButton->height = 40.0f;
	levelsButton->GetTransform().position = { -levelsButton->width * 0.5f, 520.0f };
	levelsButton->onClick = [this]()
	{
		GetSceneManager()->LoadLevel("Level1");
	};

	// Keyboard shortcut to the input demo (US03).
	auto* controls = CreateGameObject("MenuControls");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Enter, "Gameplay");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Num1, "Gameplay");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Num2, "ComponentDemo");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Num3, "InputDemo");
	controls->AddComponent<SceneSwitcher>(engine::KeyCode::Num4, "Level1", true); // US07

	// Tot US08 klaar is, staan de keuzes in de console.
	engine::Logger::Log("Menu: Enter/1 = forest, Rocks = rocks, 2 = component-demo (US05), 4 = levels (US07)");

	// Test object for gameplay speed (US06).
	auto* mover = CreateGameObject("SpeedTestMover");
	mover->GetTransform().position = { 640.0f, 580.0f };
	mover->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/rock.png";
	mover->AddComponent<SpeedTestMover>();
}
