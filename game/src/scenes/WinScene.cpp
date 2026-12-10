#include "scenes/WinScene.h"

#include <string>

#include <engine/components/AudioSource.h>
#include <engine/components/ParticleEmitter.h>
#include <engine/input/Input.h>
#include <engine/input/KeyCode.h>
#include <engine/world/SceneManager.h>

#include "levels/CampaignProgress.h"
#include "ui/Widgets.h"

namespace
{

	// Invisible click target over a region of the win panel. The panel is drawn at the screen center.
	engine::Button* HitBox(engine::Scene& scene, const std::string& name, float sourceX, float sourceY,
		float sourceWidth, float sourceHeight)
	{
		constexpr float scale = 4.0f;
		constexpr float panelWidth = 90.0f;
		constexpr float panelHeight = 74.0f;
		const float width = sourceWidth * scale;
		const float height = sourceHeight * scale;
		const float offsetX = -panelWidth * scale * 0.5f + sourceX * scale + width * 0.5f;
		const float offsetY = -panelHeight * scale * 0.5f + sourceY * scale + height * 0.5f;
		return MakeButton(scene, name, "", 0, 0, offsetX, offsetY, width, height);
	}

} // namespace

void WinScene::OnLoad()
{
	MakePanel(*this, "assets/sprites/ui/win.png", 90, 74, 0.0f, 0.0f, 4.0f);

	auto* again = HitBox(*this, "AgainButton", 6.0f, 46.0f, 38.0f, 16.0f);
	again->onClick = [this]()
	{
		GetSceneManager()->ReloadLevel();
	};

	auto* next = HitBox(*this, "NextButton", 46.0f, 46.0f, 40.0f, 16.0f);
	next->onClick = [this]()
	{
		engine::SceneManager* scenes = GetSceneManager();
		const int current = CampaignProgress::NumberFromName(scenes->GetCurrentLevelName());
		int nextNumber = current + 1;
		while (nextNumber <= CampaignProgress::Count && !CampaignProgress::IsEnabled(nextNumber))
			++nextNumber;

		// Skip levels that are turned off. When none remain, Next returns to the menu.
		if (current >= 1 && nextNumber <= CampaignProgress::Count)
			scenes->LoadLevel("Level" + std::to_string(nextNumber));
		else
			scenes->LoadScene("Menu");
	};

	auto* close = HitBox(*this, "CloseButton", 74.0f, 2.0f, 14.0f, 12.0f);
	close->onClick = [this]()
	{
		GetSceneManager()->LoadScene("Menu");
	};

	// Screen pixels: this scene has no camera, so the burst sits above the win panel.
	auto* burst = CreateGameObject("WinBurst");
	burst->GetTransform().position = { 640.0f, 120.0f };
	auto* explosion = burst->AddComponent<engine::ParticleEmitter>();
	explosion->SetPreset(engine::ParticlePreset::Explosion);
	explosion->startSize = 18.0f;
	explosion->speed = 220.0f;
	explosion->burstCount = 70;
	explosion->maxParticles = 80;
	explosion->playOnStart = true;
}

void WinScene::OnStart()
{
	auto* audio = CreateGameObject("VictorySound")->AddComponent<engine::AudioSource>();
	audio->clip = "assets/audio/victory.wav";
	audio->Play();
}

void WinScene::OnUpdate(float /*deltaTime*/)
{
	if (!m_opened)
	{
		m_opened = true;
		return;
	}

	if (engine::Input::GetKeyDown(engine::KeyCode::Escape))
		GetSceneManager()->LoadScene("Menu");
}
