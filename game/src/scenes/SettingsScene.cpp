#include "scenes/SettingsScene.h"

#include <string>

#include <engine/core/Color.h>
#include <engine/input/Input.h>
#include <engine/input/KeyCode.h>
#include <engine/world/SceneManager.h>

#include "ui/PixelText.h"
#include "ui/Widgets.h"

void SettingsScene::OnLoad()
{
	MakePanel(*this, "assets/sprites/ui/panel_empty.png", 98, 101, 0.0f, 0.0f, 4.0f);

	const engine::Color keepSheet{ 1.0f, 1.0f, 1.0f, 1.0f };
	DrawPixelText(*this, "SettingsTitle", "SETTINGS", 0.0f, -174.0f, 4.0f, keepSheet, engine::UIAnchor::Center, nullptr,
		PixelFont::Heading);

	const char* labels[] = { "MOVE WASD OR ARROWS", "SPRINT SHIFT", "RESTART R", "FINISH N", "PAUSE ESC" };
	const char* names[] = { "SettingsMove", "SettingsSprint", "SettingsRestart", "SettingsFinish", "SettingsPause" };
	const float lineY[] = { -96.0f, -54.0f, -12.0f, 30.0f, 72.0f };
	for (int index = 0; index < 5; ++index)
	{
		auto* line = MakeButton(*this, names[index], "assets/sprites/ui/button_wide.png", 128, 12, 0.0f, lineY[index],
			320.0f, 30.0f);
		line->interactable = false;
		line->hoverColor = keepSheet;
		DrawPixelText(*this, std::string(names[index]) + "Text", labels[index], 0.0f, lineY[index], 3.0f, keepSheet,
			engine::UIAnchor::Center, nullptr, PixelFont::White);
	}

	auto* back = MakeButton(*this, "SettingsBack", "assets/sprites/ui/button_back.png", 56, 12, 0.0f, 125.0f, 200.0f, 42.0f);
	back->onClick = [this]()
	{
		GetSceneManager()->PopScene();
	};
}

void SettingsScene::OnUpdate(float /*deltaTime*/)
{
	if (engine::Input::GetKeyDown(engine::KeyCode::Escape))
		GetSceneManager()->PopScene();
}
