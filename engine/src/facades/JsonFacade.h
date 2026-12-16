#pragma once

#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "facades/IJsonFacade.h"

namespace engine
{

	// JSON files with nlohmann-json. This is the only place that library is included.
	class JsonFacade : public IJsonFacade
	{
		public:
			JsonFacade();

			bool ReadFile(const std::string& path) override;
			bool ParseString(const std::string& text) override;
			bool WriteFile(const std::string& path) const override;
			std::string DumpString(int indent = 2) const override;
			const std::string& GetLastError() const override;

			JsonNode GetRoot() const override;
			void SetRoot(JsonNode node) override;

			bool IsObject(JsonNode node) const override;
			bool IsArray(JsonNode node) const override;
			bool IsString(JsonNode node) const override;
			bool IsBool(JsonNode node) const override;
			bool IsNumber(JsonNode node) const override;
			bool IsInteger(JsonNode node) const override;

			bool HasKey(JsonNode object, const std::string& key) const override;
			JsonNode GetKey(JsonNode object, const std::string& key) const override;
			std::size_t GetSize(JsonNode array) const override;
			JsonNode GetAt(JsonNode array, std::size_t index) const override;

			std::string GetString(JsonNode node) const override;
			bool GetBool(JsonNode node) const override;
			double GetNumber(JsonNode node) const override;
			int GetInteger(JsonNode node) const override;

			JsonNode CreateObject() override;
			JsonNode CreateArray() override;
			JsonNode CreateString(const std::string& value) override;
			JsonNode CreateNumber(double value) override;
			JsonNode CreateInteger(int value) override;
			JsonNode CreateBool(bool value) override;

			void SetKey(JsonNode object, const std::string& key, JsonNode value) override;
			void Push(JsonNode array, JsonNode value) override;

		private:
			void Reset();
			JsonNode AddNode(nlohmann::json value) const;
			const nlohmann::json* FindNode(JsonNode node) const;
			nlohmann::json* FindNode(JsonNode node);

			// Copies made while reading are cached here. The document written to disk is m_document.
			mutable std::vector<nlohmann::json> m_nodes;
			nlohmann::json m_document;
			JsonNode m_root = JsonInvalid;
			mutable std::string m_lastError;
	};

} // namespace engine
