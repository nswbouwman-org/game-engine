#pragma once

#include <string>

namespace engine
{

	// Reads and writes JSON for levels and saves (US01, US11).
	// JsonFacade implements this with nlohmann-json.
	class IJsonFacade
	{
		public:
			virtual ~IJsonFacade() = default;

			// False when the file is missing or not valid JSON.
			virtual bool ReadFile(const std::string& path) = 0;

			// False when the file cannot be written.
			virtual bool WriteFile(const std::string& path) const = 0;

			// TODO(US01/US11): read and write numbers, strings and lists
			//                  without exposing nlohmann types.
	};

} // namespace engine
