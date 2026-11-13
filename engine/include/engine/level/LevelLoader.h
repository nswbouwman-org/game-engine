#pragma once

#include <string>

namespace engine
{

	class Scene;

	// Vult een scene met de GameObjects uit een JSON-levelbestand (US01).
	// Bij een ontbrekend of kapot bestand: foutmelding met bestandsnaam en reden, geen crash.
	//
	//     void Level1Scene::OnLoad() { LevelLoader::Load(*this, "assets/levels/level1.json"); }
	class LevelLoader
	{
		public:
			[[nodiscard]] static bool Load(Scene& scene, const std::string& path);
	};

} // namespace engine
