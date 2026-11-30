#include "facades/JsonFacade.h"

#include <fstream>

namespace engine
{

	bool JsonFacade::ReadFile(const std::string& path)
	{
		std::ifstream file(path);
		if (!file)
			return false;

		try
		{
			file >> m_document;
			return true;
		}
		catch (const nlohmann::json::exception&)
		{
			m_document = nlohmann::json::object();
			return false;
		}
	}

	bool JsonFacade::WriteFile(const std::string& path) const
	{
		std::ofstream file(path);
		if (!file)
			return false;

		file << m_document.dump(2);
		return static_cast<bool>(file);
	}

} // namespace engine
