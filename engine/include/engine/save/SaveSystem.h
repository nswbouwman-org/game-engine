#pragma once

#include <string>

namespace engine
{

	// Save and load data (US11).
	class SaveSystem
	{
		public:
			// TODO(US11): save numbers, strings and lists. Missing file = new empty save.
			[[nodiscard]] static bool Save(const std::string& slot);
			[[nodiscard]] static bool Load(const std::string& slot);
	};

} // namespace engine