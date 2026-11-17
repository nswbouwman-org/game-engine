#include "engine/save/SaveSystem.h"

#include "engine/core/Logger.h"

namespace engine
{

	bool SaveSystem::Save(const std::string& slot)
	{
		// TODO(US11)
		Logger::LogWarning("SaveSystem::Save is nog niet geïmplementeerd: " + slot);
		return false;
	}

	bool SaveSystem::Load(const std::string& slot)
	{
		// TODO(US11)
		Logger::LogWarning("SaveSystem::Load is nog niet geïmplementeerd: " + slot);
		return false;
	}

} // namespace engine
