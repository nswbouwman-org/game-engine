#pragma once

#include <string>

namespace engine
{

	class Scene;

	// Loads and saves a region as JSON (US01).
	// Versions 0 and 1 are accepted. Version 1 adds settings: music, background and spawn points.
	// A missing or broken file is logged with the file name and the reason, and the scene is left unchanged.
	//
	//     void Level1Scene::OnLoad() { LevelLoader::Load(*this, "assets/levels/level1.json"); }
	//
	// Load adds the file's objects to the scene, so call it on an empty scene.
	// Save writes GameObjects back in the same format and skips UI.
	class LevelLoader
	{
		public:
			static constexpr int SupportedVersion = 1;

			[[nodiscard]] static bool Load(Scene& scene, const std::string& path);
			[[nodiscard]] static bool Save(const Scene& scene, const std::string& path);

			// In-memory round-trip (tests / tooling).
			[[nodiscard]] static bool LoadFromString(Scene& scene, const std::string& jsonText);
			[[nodiscard]] static std::string SaveToString(const Scene& scene);
	};

} // namespace engine
