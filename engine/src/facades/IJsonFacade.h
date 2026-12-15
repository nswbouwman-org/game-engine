#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace engine
{

	// One value inside a JSON document. 0 is never a valid node.
	using JsonNode = std::uint32_t;
	inline constexpr JsonNode JsonInvalid = 0;

	// Reads and writes JSON for levels and saves (US01, US11).
	// JsonFacade implements this with nlohmann-json. Callers never see that library.
	//
	// GetKey and GetAt return a copy. Finish a node, then insert it with SetKey or Push.
	// Changing a node after it has been inserted does not update the parent.
	class IJsonFacade
	{
		public:
			virtual ~IJsonFacade() = default;

			// False when the file is missing or not valid JSON. GetLastError() says which.
			virtual bool ReadFile(const std::string& path) = 0;

			// False when the text is not valid JSON.
			virtual bool ParseString(const std::string& text) = 0;

			// False when the file cannot be written.
			virtual bool WriteFile(const std::string& path) const = 0;

			virtual std::string DumpString(int indent = 2) const = 0;

			virtual const std::string& GetLastError() const = 0;

			virtual JsonNode GetRoot() const = 0;
			virtual void SetRoot(JsonNode node) = 0;

			virtual bool IsObject(JsonNode node) const = 0;
			virtual bool IsArray(JsonNode node) const = 0;
			virtual bool IsString(JsonNode node) const = 0;
			virtual bool IsBool(JsonNode node) const = 0;
			virtual bool IsNumber(JsonNode node) const = 0;
			virtual bool IsInteger(JsonNode node) const = 0;

			virtual bool HasKey(JsonNode object, const std::string& key) const = 0;
			virtual JsonNode GetKey(JsonNode object, const std::string& key) const = 0;
			virtual std::size_t GetSize(JsonNode array) const = 0;
			virtual JsonNode GetAt(JsonNode array, std::size_t index) const = 0;

			virtual std::string GetString(JsonNode node) const = 0;
			virtual bool GetBool(JsonNode node) const = 0;
			virtual double GetNumber(JsonNode node) const = 0;
			virtual int GetInteger(JsonNode node) const = 0;

			virtual JsonNode CreateObject() = 0;
			virtual JsonNode CreateArray() = 0;
			virtual JsonNode CreateString(const std::string& value) = 0;
			virtual JsonNode CreateNumber(double value) = 0;
			virtual JsonNode CreateInteger(int value) = 0;
			virtual JsonNode CreateBool(bool value) = 0;

			virtual void SetKey(JsonNode object, const std::string& key, JsonNode value) = 0;
			virtual void Push(JsonNode array, JsonNode value) = 0;
	};

} // namespace engine
