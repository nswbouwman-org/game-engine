#include "engine/level/LevelRegistry.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <utility>

#include "engine/core/Logger.h"
#include "engine/world/SceneManager.h"
#include "facades/JsonFacade.h"

namespace engine
{

	bool LevelRegistry::Load(const std::string& manifestPath)
	{
		m_levels.clear();
		JsonFacade json;
		if (!json.ReadFile(manifestPath))
		{
			Logger::LogError("LevelRegistry: cannot read " + manifestPath + " (" + json.GetLastError() + ")");
			return false;
		}

		const JsonNode root = json.GetRoot();
		if (!json.IsObject(root) || !json.HasKey(root, "levels"))
		{
			Logger::LogError("LevelRegistry: " + manifestPath + " needs a 'levels' array");
			return false;
		}

		const JsonNode levels = json.GetKey(root, "levels");
		if (!json.IsArray(levels))
		{
			Logger::LogError("LevelRegistry: 'levels' must be an array");
			return false;
		}

		const std::size_t count = json.GetSize(levels);
		for (std::size_t i = 0; i < count; ++i)
		{
			const JsonNode node = json.GetAt(levels, i);
			if (!json.IsObject(node) || !json.HasKey(node, "id") || !json.HasKey(node, "path"))
				continue;
			LevelEntry entry;
			entry.id = json.GetString(json.GetKey(node, "id"));
			entry.path = json.GetString(json.GetKey(node, "path"));
			if (!entry.id.empty() && !entry.path.empty())
				m_levels.push_back(std::move(entry));
		}
		return true;
	}

	bool LevelRegistry::Save(const std::string& manifestPath) const
	{
		JsonFacade json;
		const JsonNode root = json.CreateObject();
		const JsonNode levels = json.CreateArray();
		for (const LevelEntry& entry : m_levels)
		{
			const JsonNode node = json.CreateObject();
			json.SetKey(node, "id", json.CreateString(entry.id));
			json.SetKey(node, "path", json.CreateString(entry.path));
			json.Push(levels, node);
		}
		json.SetKey(root, "levels", levels);
		json.SetRoot(root);
		if (!json.WriteFile(manifestPath))
		{
			Logger::LogError("LevelRegistry: cannot write " + manifestPath + " (" + json.GetLastError() + ")");
			return false;
		}
		return true;
	}

	const std::vector<LevelEntry>& LevelRegistry::GetLevels() const
	{
		return m_levels;
	}

	const LevelEntry* LevelRegistry::Find(const std::string& id) const
	{
		for (const LevelEntry& entry : m_levels)
		{
			if (entry.id == id)
				return &entry;
		}
		return nullptr;
	}

	std::size_t LevelRegistry::Count() const
	{
		return m_levels.size();
	}

	bool LevelRegistry::CreateLevel(const std::string& id, const std::string& path, const std::string& templateJson)
	{
		if (id.empty() || path.empty() || Find(id) != nullptr)
			return false;

		const std::filesystem::path file(path);
		std::filesystem::create_directories(file.parent_path());
		{
			std::ofstream stream(file, std::ios::binary);
			if (!stream)
				return false;
			stream << templateJson;
		}

		m_levels.push_back(LevelEntry{ id, path });
		return true;
	}

	bool LevelRegistry::DeleteLevel(const std::string& id)
	{
		const auto found = std::find_if(m_levels.begin(), m_levels.end(),
			[&id](const LevelEntry& entry) { return entry.id == id; });
		if (found == m_levels.end())
			return false;
		m_levels.erase(found);
		return true;
	}

	bool LevelRegistry::MoveLevel(const std::string& id, int delta)
	{
		const auto found = std::find_if(m_levels.begin(), m_levels.end(),
			[&id](const LevelEntry& entry) { return entry.id == id; });
		if (found == m_levels.end())
			return false;

		const std::ptrdiff_t index = found - m_levels.begin();
		const std::ptrdiff_t target = index + delta;
		if (target < 0 || target >= static_cast<std::ptrdiff_t>(m_levels.size()))
			return false;

		std::swap(m_levels[static_cast<std::size_t>(index)], m_levels[static_cast<std::size_t>(target)]);
		return true;
	}

	bool LevelRegistry::AddImported(const std::string& id, const std::string& path)
	{
		if (id.empty() || path.empty() || Find(id) != nullptr)
			return false;
		m_levels.push_back(LevelEntry{ id, path });
		return true;
	}

	void LevelRegistry::ApplyTo(SceneManager& scenes, const LevelFactory& factory) const
	{
		scenes.ClearLevelRegistrations();
		for (const LevelEntry& entry : m_levels)
			factory(scenes, entry);
	}

} // namespace engine
