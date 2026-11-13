#pragma once

#include <string>

namespace engine
{

	// Gegevens opslaan en terugladen (US11).
	class SaveSystem
	{
		public:
			// TODO(US11): getallen, tekst en lijsten opslaan. Ontbrekend bestand = nieuwe lege save.
			[[nodiscard]] static bool Save(const std::string& slot);
			[[nodiscard]] static bool Load(const std::string& slot);
	};

} // namespace engine
