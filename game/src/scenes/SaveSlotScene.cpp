#include "scenes/SaveSlotScene.h"

#include <string>

#include <engine/core/Color.h>
#include <engine/input/Input.h>
#include <engine/input/KeyCode.h>
#include <engine/ui/Image.h>
#include <engine/world/SceneManager.h>

#include "levels/CampaignProgress.h"
#include "ui/PixelText.h"
#include "ui/Widgets.h"

SaveSlotMode SaveSlotScene::s_mode = SaveSlotMode::LoadGame;

namespace
{

	constexpr float CardScale = 2.6f;
	constexpr int PanelWidth = 98;
	constexpr int PanelHeight = 101;
	constexpr float CardY = -16.0f;
	constexpr float CardX[] = { -300.0f, 0.0f, 300.0f };

	const engine::Color Sheet{ 1.0f, 1.0f, 1.0f, 1.0f };
	const engine::Color Dim{ 0.55f, 0.58f, 0.52f, 1.0f };

	std::string ActionLabel(SaveSlotMode mode, bool occupied)
	{
		if (mode == SaveSlotMode::LoadGame)
			return "LOAD";
		if (mode == SaveSlotMode::SaveGame)
			return occupied ? "REPLACE" : "SAVE";
		return occupied ? "REPLACE" : "START";
	}

	const char* TitleFor(SaveSlotMode mode)
	{
		if (mode == SaveSlotMode::SaveGame)
			return "SAVE GAME";
		if (mode == SaveSlotMode::NewGame)
			return "NEW GAME";
		return "LOAD GAME";
	}

} // namespace

void SaveSlotScene::Open(engine::SceneManager& scenes, SaveSlotMode mode)
{
	s_mode = mode;
	scenes.PushScene("Saves");
}

void SaveSlotScene::OnLoad()
{
	const SaveSlotMode mode = s_mode;
	const engine::Color keepSheet = Sheet;

	auto* background = CreateGameObject<engine::Image>("SaveBackground");
	background->texturePath = "assets/sprites/ui/menu_background.png";
	background->textureSize = { 1750.0f, 899.0f };
	background->coverWindow = true;

	DrawPixelText(*this, "SaveTitle", TitleFor(mode), 0.0f, -268.0f, 4.0f, keepSheet, engine::UIAnchor::Center, nullptr,
		PixelFont::Heading);
	DrawPixelText(*this, "SaveHint", "THREE SLOTS", 0.0f, -214.0f, 3.0f, keepSheet, engine::UIAnchor::Center, nullptr,
		PixelFont::White);

	for (int index = 1; index <= CampaignProgress::SlotCount; ++index)
	{
		const float centerX = CardX[index - 1];
		const std::string slot = CampaignProgress::SlotName(index);
		const CampaignProgress::SlotPreview preview = CampaignProgress::Preview(slot);
		const bool canUse = mode == SaveSlotMode::LoadGame ? preview.readable && preview.occupied : preview.readable;

		MakePanel(*this, "assets/sprites/ui/panel_empty.png", PanelWidth, PanelHeight, centerX, CardY, CardScale);
		DrawPixelText(*this, "SlotName" + std::to_string(index), "SLOT " + std::to_string(index), centerX,
			CardY - 72.0f, 3.0f, keepSheet, engine::UIAnchor::Center, nullptr, PixelFont::Title);

		std::string status = "EMPTY";
		if (!preview.readable)
			status = "BROKEN";
		else if (preview.occupied)
			status = "LEVEL " + std::to_string(preview.continueLevel);
		DrawPixelText(*this, "SlotStatus" + std::to_string(index), status, centerX, CardY - 18.0f, 3.0f, keepSheet,
			engine::UIAnchor::Center, nullptr, PixelFont::Title);

		if (preview.occupied && preview.cleared > 0)
		{
			DrawPixelText(*this, "SlotCleared" + std::to_string(index), std::to_string(preview.cleared) + " CLEARED",
				centerX, CardY + 22.0f, 2.5f, keepSheet, engine::UIAnchor::Center, nullptr, PixelFont::Soft);
		}

		auto* action = MakeButton(*this, "SlotAction" + std::to_string(index), "assets/sprites/ui/button_wide.png", 128,
			12, centerX, CardY + 74.0f, 180.0f, 34.0f);
		action->interactable = canUse;
		if (!canUse)
		{
			action->normalColor = Dim;
			action->hoverColor = Dim;
		}
		DrawPixelText(*this, "SlotActionText" + std::to_string(index), ActionLabel(mode, preview.occupied), centerX,
			CardY + 74.0f, 3.0f, canUse ? keepSheet : Dim, engine::UIAnchor::Center, nullptr, PixelFont::White);

		if (!canUse)
			continue;

		action->onClick = [this, slot, mode]()
		{
			if (mode == SaveSlotMode::NewGame)
			{
				if (!CampaignProgress::BeginNewGame(slot))
					return;
				GetSceneManager()->LoadLevel("Level1");
				return;
			}
			if (mode == SaveSlotMode::LoadGame)
			{
				if (!CampaignProgress::ContinueSlot(slot))
					return;
				GetSceneManager()->LoadLevel("Level" + std::to_string(CampaignProgress::ContinueLevel()));
				return;
			}
			if (!CampaignProgress::SaveToSlot(slot))
				return;
			GetSceneManager()->PopScene();
		};
	}

	auto* back =
		MakeButton(*this, "SaveBack", "assets/sprites/ui/button_back.png", 56, 12, 0.0f, 248.0f, 200.0f, 42.0f);
	back->onClick = [this]()
	{
		GetSceneManager()->PopScene();
	};
}

void SaveSlotScene::OnUpdate(float /*deltaTime*/)
{
	if (!m_opened)
	{
		m_opened = true;
		return;
	}

	if (engine::Input::GetKeyDown(engine::KeyCode::Escape))
		GetSceneManager()->PopScene();
}
