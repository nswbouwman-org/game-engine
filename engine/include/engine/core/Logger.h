#pragma once

#include <string_view>

namespace engine
{

	// Meldingen naar de console. Gebruik dit in plaats van std::cout,
	// zodat alle meldingen er hetzelfde uitzien.
	class Logger
	{
		public:
			static void Log(std::string_view message);
			static void LogWarning(std::string_view message);
			static void LogError(std::string_view message);
	};

} // namespace engine
