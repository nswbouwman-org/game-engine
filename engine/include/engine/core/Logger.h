#pragma once

#include <string_view>

namespace engine
{

	// Messages to the console. Use this instead of std::cout,
	// so all messages look the same.
	class Logger
	{
		public:
			static void Log(std::string_view message);
			static void LogWarning(std::string_view message);
			static void LogError(std::string_view message);
	};

} // namespace engine