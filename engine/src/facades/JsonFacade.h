#pragma once

#include <nlohmann/json.hpp>

#include "facades/IJsonFacade.h"

namespace engine
{

	// JSON files with nlohmann-json. This is the only place that library is included.
	class JsonFacade : public IJsonFacade
	{
		public:
			bool ReadFile(const std::string& path) override;
			bool WriteFile(const std::string& path) const override;

		private:
			nlohmann::json m_document;
	};

} // namespace engine
