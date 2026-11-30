#include "engine/level/LevelLoader.h"

#include "engine/core/Logger.h"
#include "engine/world/Scene.h"

namespace engine
{

	bool LevelLoader::Load(Scene& /*scene*/, const std::string& path)
	{
		// TODO(US01): read the file through IJsonFacade, then create GameObjects.
		//             Port the working version from feature/48-USERSTORY-01-Level-Regio.
		Logger::LogWarning("LevelLoader is not implemented yet: " + path);
		return false;
	}

} // namespace engine