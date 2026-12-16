#include "editor/EditorLevelCrud.h"

#include <format>

#include "engine/core/Logger.h"
#include "engine/world/Scene.h"
#include "engine/world/SceneManager.h"

namespace engine
{

	namespace
	{
		std::string MakeEmptyLevelJson(const std::string& name)
		{
			return std::format(R"({{
  "version": 1,
  "name": "{}",
  "settings": {{
    "music": "",
    "background": {{ "r": 0.2, "g": 0.2, "b": 0.25, "a": 1 }},
    "spawnPoints": [ {{ "name": "player", "x": 200, "y": 360 }} ]
  }},
  "objects": []
}}
)",
				name);
		}
	} // namespace

	void EditorLevelCrud::Bind(
		SceneManager* scenes, LevelRegistry* registry, const std::string& manifestPath, RebindLevelsFn rebindLevels)
	{
		m_scenes = scenes;
		m_registry = registry;
		m_manifestPath = manifestPath;
		m_rebindLevels = std::move(rebindLevels);
	}

	void EditorLevelCrud::ReapplyRegistry()
	{
		if (m_registry == nullptr)
			return;
		m_registry->Save(m_manifestPath);
		if (m_rebindLevels)
			m_rebindLevels();
	}

	void EditorLevelCrud::CreateNewLevel(Scene& scene)
	{
		if (m_registry == nullptr || m_scenes == nullptr)
			return;

		const int next = static_cast<int>(m_registry->Count()) + 1;
		const std::string id = "Level" + std::to_string(next);
		const std::string path = "assets/levels/level" + std::to_string(next) + ".json";
		if (!m_registry->CreateLevel(id, path, MakeEmptyLevelJson(id)))
		{
			Logger::LogWarning("LevelEditor: could not create level " + id);
			return;
		}
		ReapplyRegistry();
		Logger::Log("LevelEditor: created " + id);
		(void)scene;
	}

	void EditorLevelCrud::DeleteCurrentLevel(Scene& scene)
	{
		if (m_registry == nullptr || m_scenes == nullptr)
			return;
		const std::string id = m_scenes->GetCurrentLevelName();
		if (id.empty() || m_registry->Count() <= 1)
		{
			Logger::LogWarning("LevelEditor: cannot delete the only / unknown level");
			return;
		}
		m_registry->DeleteLevel(id);
		ReapplyRegistry();
		Logger::Log("LevelEditor: removed " + id + " from manifest");
		(void)scene;
	}

	void EditorLevelCrud::ReorderCurrentLevel(Scene& scene, int delta)
	{
		if (m_registry == nullptr || m_scenes == nullptr)
			return;
		const std::string id = m_scenes->GetCurrentLevelName();
		if (id.empty())
			return;
		if (!m_registry->MoveLevel(id, delta))
			return;
		ReapplyRegistry();
		Logger::Log("LevelEditor: reordered " + id + " in manifest");
		(void)scene;
	}

} // namespace engine
