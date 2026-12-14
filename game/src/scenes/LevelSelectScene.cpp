#include "scenes/LevelSelectScene.h"

#include <string>

#include <engine/core/Color.h>
#include <engine/input/Input.h>
#include <engine/input/KeyCode.h>
#include <engine/ui/Button.h>
#include <engine/ui/Image.h>
#include <engine/world/SceneManager.h>

#include "levels/CampaignProgress.h"
#include "ui/PixelText.h"
#include "ui/Widgets.h"

namespace
{

	constexpr float PanelScale = 4.0f;
	constexpr float PanelWidth = 114.0f;
	constexpr float PanelHeight = 133.0f;
	constexpr float PanelOffsetY = 0.0f;

	constexpr float ColumnX[] = { 24.5f, 56.5f, 88.5f };
	constexpr float RowY[] = { 31.0f, 63.0f, 95.0f };
	constexpr int SlotsPerPage = 9;

	float OffsetX(float sourceX)
	{
		return (sourceX - PanelWidth * 0.5f) * PanelScale;
	}

	float OffsetY(float sourceY)
	{
		return (sourceY - PanelHeight * 0.5f) * PanelScale + PanelOffsetY;
	}

	engine::Image* Sprite(engine::Scene& scene, const std::string& name, const std::string& texture, int sourceWidth,
		int sourceHeight, float centerX, float centerY, float scale)
	{
		auto* image = scene.CreateGameObject<engine::Image>(name);
		image->texturePath = texture;
		image->sourceRect = { 0, 0, sourceWidth, sourceHeight };
		image->textureSize = { static_cast<float>(sourceWidth), static_cast<float>(sourceHeight) };
		image->width = static_cast<float>(sourceWidth) * scale;
		image->height = static_cast<float>(sourceHeight) * scale;
		image->anchor = engine::UIAnchor::Center;
		image->GetTransform().position = { centerX - image->width * 0.5f, centerY - image->height * 0.5f };
		return image;
	}

} // namespace

void LevelSelectScene::OnLoad()
{
	MakePanel(*this, "assets/sprites/ui/level_panel.png", static_cast<int>(PanelWidth), static_cast<int>(PanelHeight),
		0.0f, PanelOffsetY, PanelScale);

	for (int slot = 0; slot < SlotsPerPage; ++slot)
	{
		const int column = slot % 3;
		const int row = slot / 3;
		const float centerX = OffsetX(ColumnX[column]);
		const float centerY = OffsetY(RowY[row]);
		const std::string index = std::to_string(slot);

		Slot& entry = m_slots[slot];
		entry.centerX = centerX;
		entry.centerY = centerY;
		entry.dark = Sprite(*this, "DarkCircle" + index, "assets/sprites/ui/circle_dark.png", 30, 31, centerX, centerY,
			PanelScale);
		entry.door = Sprite(*this, "Door" + index, "assets/sprites/ui/door.png", 17, 19, centerX, centerY, PanelScale);
		entry.stars = Sprite(*this, "Stars" + index, "assets/sprites/ui/door_stars.png", 23, 7, centerX, centerY + 22.0f,
			PanelScale);
		entry.arrow = Sprite(*this, "DoorArrow" + index, "assets/sprites/ui/door_arrow.png", 9, 6, centerX,
			centerY + 16.0f, PanelScale);
		entry.lock = Sprite(*this, "Lock" + index, "assets/sprites/ui/door_lock.png", 9, 13, centerX, centerY + 22.0f,
			PanelScale);

		entry.hit = MakeButton(*this, "LevelHit" + index, "", 0, 0, centerX, centerY, 120.0f, 120.0f);
	}

	const float backY = OffsetY(120.0f);
	auto* back = MakeButton(*this, "LevelsBack", "assets/sprites/ui/button_back.png", 56, 12, 0.0f, backY, 200.0f, 42.0f);
	back->onClick = [this]()
	{
		GetSceneManager()->PopScene();
	};

	m_previous = MakeButton(*this, "LevelsPrevious", "assets/sprites/ui/arrow_prev.png", 9, 14, OffsetX(16.0f), backY, 40.0f,
		60.0f);
	m_next = MakeButton(*this, "LevelsNext", "assets/sprites/ui/arrow_next.png", 9, 14, OffsetX(98.0f), backY, 40.0f, 60.0f);

	ShowPage(0);
}

void LevelSelectScene::ShowPage(int page)
{
	m_page = page;

	const int listed = CampaignProgress::LastListed();
	const int pageCount = listed <= 0 ? 1 : (listed + SlotsPerPage - 1) / SlotsPerPage;
	const bool canGoBack = page > 0;
	const bool canGoForward = page + 1 < pageCount;
	const engine::Color steady{ 1.0f, 1.0f, 1.0f, 1.0f };
	const engine::Color warm{ 1.0f, 1.0f, 0.82f, 1.0f };

	m_previous->texturePath = canGoBack ? "assets/sprites/ui/arrow_prev.png" : "assets/sprites/ui/arrow_prev_disabled.png";
	m_previous->interactable = canGoBack;
	m_previous->hoverColor = canGoBack ? warm : steady;
	if (canGoBack)
		m_previous->onClick = [this]() { ShowPage(m_page - 1); };
	else
		m_previous->onClick = nullptr;

	m_next->texturePath = canGoForward ? "assets/sprites/ui/arrow_next.png" : "assets/sprites/ui/arrow_next_disabled.png";
	m_next->interactable = canGoForward;
	m_next->hoverColor = canGoForward ? warm : steady;
	if (canGoForward)
		m_next->onClick = [this]() { ShowPage(m_page + 1); };
	else
		m_next->onClick = nullptr;

	for (engine::GameObject* digit : m_digits)
	{
		digit->active = false;
		Destroy(digit);
	}
	m_digits.clear();

	for (int slot = 0; slot < SlotsPerPage; ++slot)
	{
		const int number = page * SlotsPerPage + slot + 1;
		const bool exists = CampaignProgress::IsEnabled(number);
		const bool unlocked = exists && CampaignProgress::IsUnlocked(number);
		const bool completed = exists && CampaignProgress::IsCompleted(number);
		Slot& entry = m_slots[slot];

		entry.dark->active = !exists;
		entry.door->active = exists;
		entry.stars->active = completed;
		entry.arrow->active = unlocked && !completed;
		entry.lock->active = exists && !unlocked;
		entry.hit->active = unlocked;

		if (!exists)
			continue;

		entry.door->texturePath = unlocked ? "assets/sprites/ui/door.png" : "assets/sprites/ui/door_locked.png";
		if (unlocked)
		{
			entry.hit->onClick = [this, number]()
			{
				GetSceneManager()->LoadLevel("Level" + std::to_string(number));
			};
		}

		const engine::Color keepSheet{ 1.0f, 1.0f, 1.0f, 1.0f };
		DrawPixelText(*this, "LevelDigit" + std::to_string(number) + "_", std::to_string(number), entry.centerX,
			entry.centerY - 16.0f, 3.0f, keepSheet, engine::UIAnchor::Center, &m_digits, PixelFont::White);
	}
}

void LevelSelectScene::OnUpdate(float /*deltaTime*/)
{
	if (engine::Input::GetKeyDown(engine::KeyCode::Escape))
		GetSceneManager()->PopScene();
}
