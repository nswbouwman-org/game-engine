#include "engine/core/Logger.h"

#include <iostream>
#include <mutex>

namespace engine
{

	namespace
	{

		std::mutex& LogMutex()
		{
			static std::mutex mutex;
			return mutex;
		}

	} // namespace

	void Logger::Log(std::string_view message)
	{
		std::lock_guard lock(LogMutex());
		std::cout << "[info] " << message << '\n';
	}

	void Logger::LogWarning(std::string_view message)
	{
		std::lock_guard lock(LogMutex());
		std::cout << "[warning] " << message << '\n';
	}

	void Logger::LogError(std::string_view message)
	{
		std::lock_guard lock(LogMutex());
		std::cerr << "[error] " << message << '\n';
	}

} // namespace engine