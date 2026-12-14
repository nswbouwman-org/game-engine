#include "scenes/PauseScene.h"

#include <engine/input/Input.h>
#include <engine/input/KeyCode.h>
#include <engine/world/SceneManager.h>

#include "scenes/SaveSlotScene.h"
#include "ui/PixelText.h"
#include "ui/Widgets.h"

void PauseScene::OnLoad()
{
	MakePanel(*this, "assets/sprites/ui/panel_empty.png", 98, 101, 0.0f, 0.0f, 4.4f);
	DrawPixelText(*this, "PauseLabel", "PAUSED", 0.0f, -190.0f, 4.0f, { 1.0f, 1.0f, 1.0f, 1.0f },
		engine::UIAnchor::Center, nullptr, PixelFont::Heading);

	auto* resume =
		MakeButton(*this, "ResumeButton", "assets/sprites/ui/button_resume.png", 56, 12, 0.0f, -136.0f, 200.0f, 36.0f);
	resume->onClick = [this]()
	{
		GetSceneManager()->PopScene();
	};

	auto* restart =
		MakeButton(*this, "RestartButton", "assets/sprites/ui/button_restart.png", 56, 12, 0.0f, -84.0f, 200.0f, 36.0f);
	restart->onClick = [this]()
	{
		GetSceneManager()->ReloadLevel();
	};

	auto* save =
		MakeButton(*this, "SaveButton", "assets/sprites/ui/button_wide.png", 128, 12, 0.0f, -32.0f, 200.0f, 36.0f);
	DrawPixelText(*this, "SaveButtonText", "SAVE", 0.0f, -32.0f, 3.0f, { 1.0f, 1.0f, 1.0f, 1.0f },
		engine::UIAnchor::Center, nullptr, PixelFont::White);
	save->onClick = [this]()
	{
		SaveSlotScene::Open(*GetSceneManager(), SaveSlotMode::SaveGame);
	};

	auto* levels =
		MakeButton(*this, "LevelsButton", "assets/sprites/ui/button_levels.png", 56, 12, 0.0f, 20.0f, 200.0f, 36.0f);
	levels->onClick = [this]()
	{
		GetSceneManager()->PushScene("Levels");
	};

	auto* settings = MakeButton(
		*this, "SettingsButton", "assets/sprites/ui/button_settings.png", 56, 12, 0.0f, 72.0f, 200.0f, 36.0f);
	settings->onClick = [this]()
	{
		GetSceneManager()->PushScene("Settings");
	};

	auto* quit =
		MakeButton(*this, "MenuButton", "assets/sprites/ui/button_menu.png", 56, 12, 0.0f, 124.0f, 200.0f, 36.0f);
	quit->onClick = [this]()
	{
		GetSceneManager()->LoadScene("Menu");
	};
}

void PauseScene::OnUpdate(float /*deltaTime*/)
{
	// This scene is started at the end of the frame that pressed Escape, while that press is still
	// counted as "down". Closing on it would remove the pause menu on the next frame.
	if (!m_opened)
	{
		m_opened = true;
		return;
	}

	if (engine::Input::GetKeyDown(engine::KeyCode::Escape))
		GetSceneManager()->PopScene();
}
