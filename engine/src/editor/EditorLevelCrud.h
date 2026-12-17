#pragma once

#include <functional>
#include <string>

#include "engine/level/LevelRegistry.h"

namespace engine
{

	class Scene;
	class SceneManager;

	// Create / delete / reorder levels in levels.json (US105).
	class EditorLevelCrud
	{
		public:
			using RebindLevelsFn = std::function<void()>;

			void Bind(SceneManager* scenes, LevelRegistry* registry, const std::string& manifestPath,
				RebindLevelsFn rebindLevels);

			void CreateNewLevel(Scene& scene);
			void DeleteCurrentLevel(Scene& scene);
			void ReorderCurrentLevel(Scene& scene, int delta);

		private:
			void ReapplyRegistry();

			SceneManager* m_scenes = nullptr;
			LevelRegistry* m_registry = nullptr;
			std::string m_manifestPath;
			RebindLevelsFn m_rebindLevels;
	};

} // namespace engine
