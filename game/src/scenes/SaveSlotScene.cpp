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
	const engine::Color LevelDone{ 0.25f, 0.68f, 0.36f, 1.0f };
	const engine::Color LevelLeft{ 0.76f, 0.24f, 0.20f, 1.0f };
	const engine::Color BarFrame{ 0.0f, 0.0f, 0.0f, 1.0f };

	const char* ActionTexture(SaveSlotMode mode, bool occupied)
	{
		if (mode == SaveSlotMode::LoadGame)
			return "assets/sprites/ui/button_load.png";
		if (mode == SaveSlotMode::SaveGame)
			return occupied ? "assets/sprites/ui/button_replace.png" : "assets/sprites/ui/button_save.png";
		return occupied ? "assets/sprites/ui/button_replace.png" : "assets/sprites/ui/button_start.png";
	}

	const char* TitleFor(SaveSlotMode mode)
	{
		if (mode == SaveSlotMode::SaveGame)
			return "SAVE GAME";
		if (mode == SaveSlotMode::NewGame)
			return "NEW GAME";
		return "LOAD GAME";
	}

	int ListedLevelCount()
	{
		int count = 0;
		for (int number = 1; number <= CampaignProgress::Count; ++number)
		{
			if (CampaignProgress::IsEnabled(number))
				++count;
		}
		return count;
	}

	void MakeSolid(engine::Scene& scene, const std::string& name, float centerX, float centerY, float width,
		float height, engine::Color tint)
	{
		auto* block = scene.CreateGameObject<engine::Image>(name);
		block->texturePath = "assets/sprites/ui/pixel.png";
		block->textureSize = { 1.0f, 1.0f };
		block->width = width;
		block->height = height;
		block->tint = tint;
		block->anchor = engine::UIAnchor::Center;
		block->GetTransform().position = { centerX - width * 0.5f, centerY - height * 0.5f };
	}

	// The white font has no percent sign. The mark uses the same white face and grey shadow.
	void DrawPercent(engine::Scene& scene, const std::string& name, int percent, float centerX, float centerY)
	{
		constexpr float Scale = 2.0f;
		const std::string text = std::to_string(percent);
		float textWidth = 0.0f;
		for (char character : text)
			textWidth += PixelAdvance(character, Scale, PixelFont::White);

		// The sheet is 5 wide and 6 tall. The same scale as the digits keeps the slash taller than it is wide.
		constexpr float MarkWidth = 5.0f;
		constexpr float MarkHeight = 6.0f;
		constexpr float MarkAdvance = 6.0f;
		const float markAdvance = MarkAdvance * Scale;
		const float total = textWidth + markAdvance;
		const float origin = centerX - total * 0.5f;
		DrawPixelText(scene, name, text, origin + textWidth * 0.5f, centerY, Scale, Sheet, engine::UIAnchor::Center,
			nullptr, PixelFont::White);

		auto* mark = scene.CreateGameObject<engine::Image>(name + "Mark");
		mark->texturePath = "assets/sprites/ui/percent.png";
		mark->sourceRect = { 0, 0, static_cast<int>(MarkWidth), static_cast<int>(MarkHeight) };
		mark->textureSize = { MarkWidth, MarkHeight };
		mark->width = MarkWidth * Scale;
		mark->height = MarkHeight * Scale;
		mark->anchor = engine::UIAnchor::Center;
		const float cursor = origin + textWidth;
		mark->GetTransform().position = { cursor + (markAdvance - mark->width) * 0.5f, centerY - mark->height * 0.5f };
	}

	// One stripe per listed level. Finished levels are green from the left, the rest are red.
	void DrawLevelBar(engine::Scene& scene, int slotIndex, float centerX, float centerY, int cleared, int total)
	{
		if (total <= 0)
			return;

		constexpr float Width = 172.0f;
		constexpr float Height = 16.0f;
		constexpr float Gap = 3.0f;
		constexpr float Border = 2.0f;
		const float segment = (Width - Gap * static_cast<float>(total - 1)) / static_cast<float>(total);
		int done = cleared;
		if (done < 0)
			done = 0;
		if (done > total)
			done = total;

		MakeSolid(scene, "SlotBarBack" + std::to_string(slotIndex), centerX, centerY, Width + Border * 2.0f,
			Height + Border * 2.0f, BarFrame);

		float left = centerX - Width * 0.5f;
		for (int part = 0; part < total; ++part)
		{
			const float x = left + segment * 0.5f;
			MakeSolid(scene, "SlotBar" + std::to_string(slotIndex) + std::to_string(part), x, centerY, segment, Height,
				part < done ? LevelDone : LevelLeft);
			left += segment + Gap;
		}

		DrawPercent(scene, "SlotPercent" + std::to_string(slotIndex), (done * 100) / total, centerX, centerY);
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

	DrawPixelText(*this, "SaveTitle", TitleFor(mode), 0.0f, -220.0f, 8.0f, keepSheet, engine::UIAnchor::Center, nullptr,
		PixelFont::Title);

	// MENU's label sits 7.06 panel pixels down the same sheet, on the bottom of the green bar.
	const float panelTop = CardY - static_cast<float>(PanelHeight) * CardScale * 0.5f;
	const float nameY = panelTop + 7.06f * CardScale;
	const int levels = ListedLevelCount();

	for (int index = 1; index <= CampaignProgress::SlotCount; ++index)
	{
		const float centerX = CardX[index - 1];
		const std::string slot = CampaignProgress::SlotName(index);
		const CampaignProgress::SlotPreview preview = CampaignProgress::Preview(slot);
		const bool canUse = mode == SaveSlotMode::LoadGame ? preview.readable && preview.occupied : preview.readable;

		MakePanel(*this, "assets/sprites/ui/panel_empty.png", PanelWidth, PanelHeight, centerX, CardY, CardScale);
		DrawPixelText(*this, "SlotName" + std::to_string(index), "SLOT " + std::to_string(index), centerX, nameY, 3.2f,
			keepSheet, engine::UIAnchor::Center, nullptr, PixelFont::Heading);

		std::string status = "EMPTY";
		if (!preview.readable)
			status = "BROKEN";
		else if (preview.occupied)
			status = "LEVEL " + std::to_string(preview.continueLevel);
		DrawPixelText(*this, "SlotStatus" + std::to_string(index), status, centerX, CardY - 36.0f, 3.0f, keepSheet,
			engine::UIAnchor::Center, nullptr, PixelFont::Title);

		if (preview.readable)
			DrawLevelBar(*this, index, centerX, CardY + 8.0f, preview.cleared, levels);

		auto* action = MakeButton(*this, "SlotAction" + std::to_string(index), ActionTexture(mode, preview.occupied),
			56, 12, centerX, CardY + 70.0f, 168.0f, 36.0f);
		action->interactable = canUse;
		if (!canUse)
		{
			action->normalColor = Dim;
			action->hoverColor = Dim;
		}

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

	// The bottom row of the sheet is the drop shadow. This screen leaves it out.
	auto* back =
		MakeButton(*this, "SaveBack", "assets/sprites/ui/button_back.png", 56, 11, 0.0f, 248.0f, 200.0f, 38.5f);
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
