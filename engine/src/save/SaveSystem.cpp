#include "engine/save/SaveSystem.h"

#include "engine/core/Logger.h"

namespace engine
{

	bool SaveSystem::Save(const std::string& slot)
	{
		// TODO(US11): write numbers, strings and lists through IJsonFacade.
		Logger::LogWarning("SaveSystem::Save is not implemented yet: " + slot);
		return false;
	}

	bool SaveSystem::Load(const std::string& slot)
	{
		// TODO(US11): read the slot through IJsonFacade. Missing file = new empty save.
		Logger::LogWarning("SaveSystem::Load is not implemented yet: " + slot);
		return false;
	}

} // namespace engine