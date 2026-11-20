#pragma once

#include <string>

namespace engine
{

	class Scene;

	// Fills a scene with GameObjects from a JSON level file (US01).
	// For a missing or corrupt file: error message with file name and reason, no crash.
	//
	//     void Level1Scene::OnLoad() { LevelLoader::Load(*this, "assets/levels/level1.json"); }
	class LevelLoader
	{
		public:
			[[nodiscard]] static bool Load(Scene& scene, const std::string& path);
	};

} // namespace engine