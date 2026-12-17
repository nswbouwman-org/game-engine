#include "scenes/CampaignLevelScene.h"

#include <string>

#include <engine/components/ParticleEmitter.h>
#include <engine/components/Sprite.h>
#include <engine/world/Camera.h>
#include <engine/world/SceneManager.h>

#include "levels/CampaignProgress.h"
#include "levels/LevelBounds.h"
#include "scripts/ScreenTopFollow.h"

namespace
{

	// Fire and smoke just to the right of wherever this level spawns the player.
	void AddCampfire(engine::Scene& scene, engine::Point spawn)
	{
		auto* campfire = scene.CreateGameObject("Campfire");
		campfire->GetTransform().position = { spawn.x + 180.0f, spawn.y + 30.0f };
		// No picture. The sprite only pulls this object behind the player (sorting order 0).
		campfire->AddComponent<engine::Sprite>()->sortingOrder = -1;

		auto* fire = campfire->AddComponent<engine::ParticleEmitter>();
		fire->SetPreset(engine::ParticlePreset::Fire);
		fire->playOnStart = true;

		auto* smoke = campfire->AddComponent<engine::ParticleEmitter>();
		smoke->SetPreset(engine::ParticlePreset::Smoke);
		smoke->playOnStart = true;
	}

	// Rain stuck to the top of the view. Local particles follow this object as it tracks the camera.
	void AddStartRain(engine::Scene& scene, engine::Camera* camera)
	{
		auto* rain = scene.CreateGameObject("StartRain");
		// Drawn after the world, so the streaks sit on top of the field and the player.
		rain->AddComponent<engine::Sprite>()->sortingOrder = 50;
		rain->AddComponent<ScreenTopFollow>();

		auto* drops = rain->AddComponent<engine::ParticleEmitter>();
		drops->SetPreset(engine::ParticlePreset::Rain);
		drops->worldSpace = false;
		// Long enough to cross the screen from the top edge. The preset dies halfway.
		drops->lifetime = 2.6f;
		drops->lifetimeVariance = 0.0f;
		drops->maxParticles = 260;
		drops->playOnStart = true;

		if (camera != nullptr && camera->zoom > 0.0f)
		{
			const engine::Point center = camera->GetWorldPosition();
			rain->GetTransform().position = { center.x, center.y - LevelBounds::ViewHalfY };
			drops->shapeWidth = LevelBounds::ViewHalfX * 2.0f + 48.0f;
		}
	}

} // namespace

CampaignLevelScene::CampaignLevelScene(std::string levelId, std::string levelPath)
	: m_levelId(std::move(levelId)), m_levelPath(std::move(levelPath)),
	  m_number(CampaignProgress::NumberFromName(m_levelId))
{
}

void CampaignLevelScene::OnLoad()
{
	if (m_number > 0)
		CampaignProgress::Visit(m_number);

	engine::GameObject* player = SpawnPlayer();
	LoadLevelFile(m_levelPath);
	SetLevelPath(m_levelPath);
	OrderSprites();

	// The level file has just moved the player to its spawn point.
	if (player != nullptr)
	{
		AddCampfire(*this, player->GetWorldPosition());
		if (m_number == 1)
			AddStartRain(*this, GetMainCamera());
	}

	BindGoalAndHud();
}

void CampaignLevelScene::BindGoalAndHud()
{
	if (engine::LevelTrigger* goal = MakeGoal())
	{
		goal->onReached = [this]()
		{
			if (m_number > 0)
				CampaignProgress::Complete(m_number);
			GetSceneManager()->PushScene("Win");
		};
	}

	const std::string title = m_number > 0 ? ("LEVEL " + std::to_string(m_number)) : m_levelId;
	CreateTitle(title);
	CreateVitals();
	CreateControls();
}

void CampaignLevelScene::OnStart()
{
	// OnLoad runs on a background thread while the loading screen shows. The grid and the guards are made
	// here, on the main thread, once every object of the level exists (US13).
	BuildNavigationGrid();

	if (const engine::GameObject* goal = FindByName("Goal"))
	{
		const engine::Point position = goal->GetWorldPosition();
		SpawnGuard({ position.x - 160.0f, position.y + 96.0f });
		SpawnGuard({ position.x + 160.0f, position.y - 96.0f });
	}
}
