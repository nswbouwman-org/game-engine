#pragma once

namespace engine
{
	class LevelRegistry;
	class SceneManager;
} // namespace engine

constexpr const char* CampaignLevelsManifest = "assets/levels/levels.json";

void RegisterCampaignLevels(engine::SceneManager& scenes, const engine::LevelRegistry& registry);
