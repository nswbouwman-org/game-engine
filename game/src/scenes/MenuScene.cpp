#include "scenes/MenuScene.h"

#include <engine/core/Color.h>
#include <engine/input/Input.h>
#include <engine/input/KeyCode.h>
#include <engine/ui/Image.h>
#include <engine/world/SceneManager.h>

#include "scripts/SceneSwitcher.h"
#include "scenes/SaveSlotScene.h"
#include "ui/PixelText.h"
#include "ui/Widgets.h"

void MenuScene::OnLoad()
{
	SetBackground({ 0.16f, 0.28f, 0.18f, 1.0f });
	// menu.wav stays in assets and is not played. The menu uses the title loop instead.
	SetMusic("assets/audio/menu-theme.ogg");
	SetMusicVolume(0.5f);

	auto* background = CreateGameObject<engine::Image>("MenuBackground");
	background->texturePath = "assets/sprites/ui/menu_background.png";
	background->textureSize = { 1750.0f, 899.0f };
	background->coverWindow = true;

	auto* hero = CreateGameObject<engine::Image>("MenuHero");
	hero->texturePath = "assets/sprites/player/idle.png";
	hero->sourceRect = { 0, 0, 64, 64 };
	hero->textureSize = { 64.0f, 64.0f };
	hero->width = 320.0f;
	hero->height = 320.0f;
	hero->anchor = engine::UIAnchor::Center;
	hero->GetTransform().position = { -160.0f, -320.0f };

	const engine::Color keepSheet{ 1.0f, 1.0f, 1.0f, 1.0f };
	DrawPixelText(*this, "GameTitle", "DUNGEON FAWLER", 0.0f, -300.0f, 12.0f, keepSheet, engine::UIAnchor::Center,
		nullptr, PixelFont::Title);

	MakePanel(*this, "assets/sprites/ui/panel_empty.png", 98, 101, 0.0f, 70.0f, 3.2f);
	DrawPixelText(*this, "MenuLabel", "MENU", 0.0f, -69.0f, 4.0f, keepSheet, engine::UIAnchor::Center, nullptr,
		PixelFont::Heading);

	auto* start =
		MakeButton(*this, "StartButton", "assets/sprites/ui/button_start.png", 56, 12, 0.0f, -10.0f, 224.0f, 48.0f);
	start->onClick = [this]()
	{
		SaveSlotScene::Open(*GetSceneManager(), SaveSlotMode::NewGame);
	};

	auto* load =
		MakeButton(*this, "LoadButton", "assets/sprites/ui/button_load.png", 56, 12, 0.0f, 54.0f, 224.0f, 48.0f);
	load->onClick = [this]()
	{
		SaveSlotScene::Open(*GetSceneManager(), SaveSlotMode::LoadGame);
	};

	auto* settings = MakeButton(
		*this, "SettingsButton", "assets/sprites/ui/button_settings.png", 56, 12, 0.0f, 118.0f, 224.0f, 48.0f);
	settings->onClick = [this]()
	{
		GetSceneManager()->PushScene("Settings");
	};

	auto* quit =
		MakeButton(*this, "QuitButton", "assets/sprites/ui/button_quit.png", 56, 12, 0.0f, 182.0f, 224.0f, 48.0f);
	quit->onClick = []()
	{
		engine::Input::RequestQuit();
	};

	// T opens the AI test field (US13): 20 guards between 80 rocks.
	CreateGameObject("AiTestKey")->AddComponent<SceneSwitcher>(engine::KeyCode::T, "AiTest");

	// Z opens the physics test field (US14).
	CreateGameObject("PhysicsTestKey")->AddComponent<SceneSwitcher>(engine::KeyCode::Z, "PhysicsDemo");
}
