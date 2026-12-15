#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

namespace engine
{

	class SceneManager;

	struct LevelEntry
	{
			std::string id;
			std::string path;
	};

	// Ordered list of editable levels (US105), stored as levels.json.
	class LevelRegistry
	{
		public:
			using LevelFactory = std::function<void(SceneManager& scenes, const LevelEntry& entry)>;

			bool Load(const std::string& manifestPath);
			bool Save(const std::string& manifestPath) const;

			const std::vector<LevelEntry>& GetLevels() const;
			const LevelEntry* Find(const std::string& id) const;
			std::size_t Count() const;

			bool CreateLevel(const std::string& id, const std::string& path, const std::string& templateJson);
			bool DeleteLevel(const std::string& id);
			bool MoveLevel(const std::string& id, int delta);
			bool AddImported(const std::string& id, const std::string& path);

			// Clears level registrations and registers one factory per entry.
			void ApplyTo(SceneManager& scenes, const LevelFactory& factory) const;

		private:
			std::vector<LevelEntry> m_levels;
	};

} // namespace engine
