#include "engine/level/LevelLoader.h"

#include "engine/core/Logger.h"
#include "engine/world/Scene.h"

// nlohmann/json is available via vcpkg. Include it only here, never in a public header.
// #include <nlohmann/json.hpp>

namespace engine
{

	bool LevelLoader::Load(Scene& /*scene*/, const std::string& path)
	{
		// TODO(US01): port the working version from the old US01 branch (feature/48-USERSTORY-01-Level-Regio)
		//             and adapt it to this setup (scene.CreateGameObject, AddComponent<Sprite>, ...).
		Logger::LogWarning("LevelLoader is not implemented yet: " + path);
		return false;
	}

} // namespace engine