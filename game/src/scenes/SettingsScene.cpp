#include "scenes/SettingsScene.h"

#include <cmath>
#include <string>

#include <engine/audio/Audio.h>
#include <engine/core/Color.h>
#include <engine/input/Input.h>
#include <engine/input/KeyCode.h>
#include <engine/world/SceneManager.h>

#include "ui/PixelText.h"
#include "ui/Widgets.h"

namespace
{

	constexpr float VolumeStep = 0.1f;
	constexpr float MusicRowY = 60.0f;
	constexpr float EffectsRowY = 96.0f;

	std::string Percent(float volume)
	{
		return std::to_string(static_cast<int>(std::lround(volume * 100.0f)));
	}

} // namespace

void SettingsScene::OnLoad()
{
	MakePanel(*this, "assets/sprites/ui/panel_empty.png", 98, 101, 0.0f, 0.0f, 4.0f);

	const engine::Color keepSheet{ 1.0f, 1.0f, 1.0f, 1.0f };
	DrawPixelText(*this, "SettingsTitle", "SETTINGS", 0.0f, -174.0f, 4.0f, keepSheet, engine::UIAnchor::Center, nullptr,
		PixelFont::Heading);

	const char* labels[] = { "MOVE WASD OR ARROWS", "SPRINT SHIFT", "RESTART R", "FINISH N", "PAUSE ESC" };
	const char* names[] = { "SettingsMove", "SettingsSprint", "SettingsRestart", "SettingsFinish", "SettingsPause" };
	const float lineY[] = { -120.0f, -84.0f, -48.0f, -12.0f, 24.0f };
	for (int index = 0; index < 5; ++index)
	{
		auto* line = MakeButton(*this, names[index], "assets/sprites/ui/button_wide.png", 128, 12, 0.0f, lineY[index],
			320.0f, 30.0f);
		line->interactable = false;
		line->hoverColor = keepSheet;
		DrawPixelText(*this, std::string(names[index]) + "Text", labels[index], 0.0f, lineY[index], 3.0f, keepSheet,
			engine::UIAnchor::Center, nullptr, PixelFont::White);
	}

	// Two volume rows (US12): music and sound effects each have their own volume.
	const float rowY[] = { MusicRowY, EffectsRowY };
	const char* rowNames[] = { "SettingsMusic", "SettingsSound" };
	for (int index = 0; index < 2; ++index)
	{
		auto* line = MakeButton(
			*this, rowNames[index], "assets/sprites/ui/button_wide.png", 128, 12, 0.0f, rowY[index], 320.0f, 30.0f);
		line->interactable = false;
		line->hoverColor = keepSheet;
	}

	auto* musicDown =
		MakeButton(*this, "MusicDown", "assets/sprites/ui/arrow_prev.png", 9, 14, -140.0f, MusicRowY, 18.0f, 28.0f);
	musicDown->onClick = [this]()
	{
		ChangeMusicVolume(-VolumeStep);
	};
	auto* musicUp =
		MakeButton(*this, "MusicUp", "assets/sprites/ui/arrow_next.png", 9, 14, 140.0f, MusicRowY, 18.0f, 28.0f);
	musicUp->onClick = [this]()
	{
		ChangeMusicVolume(VolumeStep);
	};

	auto* soundDown =
		MakeButton(*this, "SoundDown", "assets/sprites/ui/arrow_prev.png", 9, 14, -140.0f, EffectsRowY, 18.0f, 28.0f);
	soundDown->onClick = [this]()
	{
		ChangeEffectsVolume(-VolumeStep);
	};
	auto* soundUp =
		MakeButton(*this, "SoundUp", "assets/sprites/ui/arrow_next.png", 9, 14, 140.0f, EffectsRowY, 18.0f, 28.0f);
	soundUp->onClick = [this]()
	{
		ChangeEffectsVolume(VolumeStep);
	};

	m_preview = CreateGameObject("VolumePreview")->AddComponent<engine::AudioSource>();
	m_preview->clip = "assets/audio/slash.wav";
	ShowVolumes();

	auto* back =
		MakeButton(*this, "SettingsBack", "assets/sprites/ui/button_back.png", 56, 12, 0.0f, 145.0f, 200.0f, 42.0f);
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

void SettingsScene::ChangeMusicVolume(float change)
{
	engine::Audio::SetMusicVolume(engine::Audio::GetMusicVolume() + change);
	ShowVolumes();
}

void SettingsScene::ChangeEffectsVolume(float change)
{
	engine::Audio::SetEffectsVolume(engine::Audio::GetEffectsVolume() + change);
	ShowVolumes();
	m_preview->Play();
}

void SettingsScene::ShowVolumes()
{
	for (engine::GameObject* glyph : m_volumeText)
		Destroy(glyph);
	m_volumeText.clear();

	const engine::Color keepSheet{ 1.0f, 1.0f, 1.0f, 1.0f };
	DrawPixelText(*this, "MusicVolumeText", "MUSIC " + Percent(engine::Audio::GetMusicVolume()), 0.0f, MusicRowY, 3.0f,
		keepSheet, engine::UIAnchor::Center, &m_volumeText, PixelFont::White);
	DrawPixelText(*this, "SoundVolumeText", "SOUND " + Percent(engine::Audio::GetEffectsVolume()), 0.0f, EffectsRowY,
		3.0f, keepSheet, engine::UIAnchor::Center, &m_volumeText, PixelFont::White);
}
