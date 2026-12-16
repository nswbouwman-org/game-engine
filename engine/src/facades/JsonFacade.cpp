#include "facades/JsonFacade.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <utility>

namespace engine
{

	namespace
	{

		std::string ReadText(const std::filesystem::path& file, std::string& error)
		{
			std::ifstream stream(file, std::ios::binary);
			if (!stream)
			{
				error = "the file could not be opened";
				return {};
			}

			std::ostringstream buffer;
			buffer << stream.rdbuf();
			std::string text = buffer.str();
			if (text.size() >= 3 && static_cast<unsigned char>(text[0]) == 0xEF &&
				static_cast<unsigned char>(text[1]) == 0xBB && static_cast<unsigned char>(text[2]) == 0xBF)
			{
				text.erase(0, 3);
			}
			return text;
		}

	} // namespace

	JsonFacade::JsonFacade()
	{
		Reset();
	}

	void JsonFacade::Reset()
	{
		m_nodes.clear();
		m_nodes.emplace_back(nullptr);
		m_document = nlohmann::json::object();
		m_root = JsonInvalid;
		m_lastError.clear();
	}

	JsonNode JsonFacade::AddNode(nlohmann::json value) const
	{
		m_nodes.push_back(std::move(value));
		return static_cast<JsonNode>(m_nodes.size() - 1);
	}

	const nlohmann::json* JsonFacade::FindNode(JsonNode node) const
	{
		if (node == JsonInvalid || node >= m_nodes.size())
			return nullptr;
		return &m_nodes[node];
	}

	nlohmann::json* JsonFacade::FindNode(JsonNode node)
	{
		if (node == JsonInvalid || node >= m_nodes.size())
			return nullptr;
		return &m_nodes[node];
	}

	bool JsonFacade::ReadFile(const std::string& path)
	{
		Reset();

		std::string error;
		const std::string text = ReadText(std::filesystem::path(path), error);
		if (!error.empty())
		{
			m_lastError = error;
			return false;
		}

		return ParseString(text);
	}

	bool JsonFacade::ParseString(const std::string& text)
	{
		Reset();

		const nlohmann::json parsed = nlohmann::json::parse(text, nullptr, false);
		if (parsed.is_discarded())
		{
			m_lastError = "the file is not valid JSON";
			return false;
		}

		m_root = AddNode(parsed);
		m_document = *FindNode(m_root);
		return true;
	}

	bool JsonFacade::WriteFile(const std::string& path) const
	{
		m_lastError.clear();
		std::ofstream stream(std::filesystem::path(path), std::ios::binary);
		if (!stream)
		{
			m_lastError = "the file could not be written";
			return false;
		}

		stream << DumpString(2) << '\n';
		if (!stream)
		{
			m_lastError = "the file could not be written";
			return false;
		}
		return true;
	}

	std::string JsonFacade::DumpString(int indent) const
	{
		return m_document.dump(indent);
	}

	const std::string& JsonFacade::GetLastError() const
	{
		return m_lastError;
	}

	JsonNode JsonFacade::GetRoot() const
	{
		return m_root;
	}

	void JsonFacade::SetRoot(JsonNode node)
	{
		const nlohmann::json* value = FindNode(node);
		if (value == nullptr)
			return;

		m_root = node;
		m_document = *value;
	}

	bool JsonFacade::IsObject(JsonNode node) const
	{
		const nlohmann::json* value = FindNode(node);
		return value != nullptr && value->is_object();
	}

	bool JsonFacade::IsArray(JsonNode node) const
	{
		const nlohmann::json* value = FindNode(node);
		return value != nullptr && value->is_array();
	}

	bool JsonFacade::IsString(JsonNode node) const
	{
		const nlohmann::json* value = FindNode(node);
		return value != nullptr && value->is_string();
	}

	bool JsonFacade::IsBool(JsonNode node) const
	{
		const nlohmann::json* value = FindNode(node);
		return value != nullptr && value->is_boolean();
	}

	bool JsonFacade::IsNumber(JsonNode node) const
	{
		const nlohmann::json* value = FindNode(node);
		return value != nullptr && value->is_number();
	}

	bool JsonFacade::IsInteger(JsonNode node) const
	{
		const nlohmann::json* value = FindNode(node);
		return value != nullptr && value->is_number_integer();
	}

	bool JsonFacade::HasKey(JsonNode object, const std::string& key) const
	{
		const nlohmann::json* value = FindNode(object);
		return value != nullptr && value->is_object() && value->contains(key);
	}

	JsonNode JsonFacade::GetKey(JsonNode object, const std::string& key) const
	{
		const nlohmann::json* value = FindNode(object);
		if (value == nullptr || !value->is_object() || !value->contains(key))
			return JsonInvalid;

		nlohmann::json child = (*value)[key];
		return AddNode(std::move(child));
	}

	std::size_t JsonFacade::GetSize(JsonNode array) const
	{
		const nlohmann::json* value = FindNode(array);
		if (value == nullptr || !value->is_array())
			return 0;
		return value->size();
	}

	JsonNode JsonFacade::GetAt(JsonNode array, std::size_t index) const
	{
		const nlohmann::json* value = FindNode(array);
		if (value == nullptr || !value->is_array() || index >= value->size())
			return JsonInvalid;

		nlohmann::json child = (*value)[index];
		return AddNode(std::move(child));
	}

	std::string JsonFacade::GetString(JsonNode node) const
	{
		const nlohmann::json* value = FindNode(node);
		if (value == nullptr || !value->is_string())
			return {};
		return value->get<std::string>();
	}

	bool JsonFacade::GetBool(JsonNode node) const
	{
		const nlohmann::json* value = FindNode(node);
		if (value == nullptr || !value->is_boolean())
			return false;
		return value->get<bool>();
	}

	double JsonFacade::GetNumber(JsonNode node) const
	{
		const nlohmann::json* value = FindNode(node);
		if (value == nullptr || !value->is_number())
			return 0.0;
		return value->get<double>();
	}

	int JsonFacade::GetInteger(JsonNode node) const
	{
		const nlohmann::json* value = FindNode(node);
		if (value == nullptr || !value->is_number_integer())
			return 0;
		return value->get<int>();
	}

	JsonNode JsonFacade::CreateObject()
	{
		return AddNode(nlohmann::json::object());
	}

	JsonNode JsonFacade::CreateArray()
	{
		return AddNode(nlohmann::json::array());
	}

	JsonNode JsonFacade::CreateString(const std::string& value)
	{
		return AddNode(nlohmann::json(value));
	}

	JsonNode JsonFacade::CreateNumber(double value)
	{
		return AddNode(nlohmann::json(value));
	}

	JsonNode JsonFacade::CreateInteger(int value)
	{
		return AddNode(nlohmann::json(value));
	}

	JsonNode JsonFacade::CreateBool(bool value)
	{
		return AddNode(nlohmann::json(value));
	}

	void JsonFacade::SetKey(JsonNode object, const std::string& key, JsonNode value)
	{
		nlohmann::json* target = FindNode(object);
		const nlohmann::json* child = FindNode(value);
		if (target == nullptr || child == nullptr || !target->is_object())
			return;

		(*target)[key] = *child;
	}

	void JsonFacade::Push(JsonNode array, JsonNode value)
	{
		nlohmann::json* target = FindNode(array);
		const nlohmann::json* child = FindNode(value);
		if (target == nullptr || child == nullptr || !target->is_array())
			return;

		target->push_back(*child);
	}

} // namespace engine
