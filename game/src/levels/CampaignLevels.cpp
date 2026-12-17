#include "levels/CampaignLevels.h"

#include <memory>

#include <engine/level/LevelRegistry.h>
#include <engine/world/SceneManager.h>

#include "levels/CampaignProgress.h"
#include "scenes/CampaignLevelScene.h"

void RegisterCampaignLevels(engine::SceneManager& scenes, const engine::LevelRegistry& registry)
{
	CampaignProgress::SetLevelCount(static_cast<int>(registry.Count()));
	registry.ApplyTo(scenes,
		[](engine::SceneManager& manager, const engine::LevelEntry& entry)
		{
			manager.RegisterLevel(entry.id,
				[entry]() { return std::make_unique<CampaignLevelScene>(entry.id, entry.path); });
		});
}
