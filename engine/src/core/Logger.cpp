#include "engine/core/Logger.h"

#include <iostream>

namespace engine
{

	void Logger::Log(std::string_view message)
	{
		std::cout << "[info] " << message << '\n';
	}

	void Logger::LogWarning(std::string_view message)
	{
		std::cout << "[warning] " << message << '\n';
	}

	void Logger::LogError(std::string_view message)
	{
		std::cerr << "[error] " << message << '\n';
	}

} // namespace engine