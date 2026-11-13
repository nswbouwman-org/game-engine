#include "engine/level/LevelLoader.h"

#include "engine/core/Logger.h"
#include "engine/world/Scene.h"

// nlohmann/json is beschikbaar via vcpkg. Alleen hier includen, nooit in een publieke header.
// #include <nlohmann/json.hpp>

namespace engine
{

	bool LevelLoader::Load(Scene& /*scene*/, const std::string& path)
	{
		// TODO(US01): de werkende versie uit de oude US01-branch (feature/48-USERSTORY-01-Level-Regio) hierheen halen
		//             en aanpassen aan deze opzet (scene.CreateGameObject, AddComponent<Sprite>, ...).
		Logger::LogWarning("LevelLoader is nog niet geïmplementeerd: " + path);
		return false;
	}

} // namespace engine
