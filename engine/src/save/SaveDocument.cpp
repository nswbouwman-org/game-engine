#include "save/SaveDocument.h"

#include <utility>

#include "engine/save/SaveSystem.h"

namespace engine
{

	namespace
	{

		const char* TypeName(SaveKind kind)
		{
			switch (kind)
			{
			case SaveKind::Int: return "int";
			case SaveKind::Number: return "number";
			case SaveKind::String: return "string";
			case SaveKind::Bool: return "bool";
			case SaveKind::IntList: return "intList";
			case SaveKind::NumberList: return "numberList";
			case SaveKind::StringList: return "stringList";
			}
			return "";
		}

		bool ParseKind(const std::string& name, SaveKind& kind)
		{
			if (name == "int")
				kind = SaveKind::Int;
			else if (name == "number")
				kind = SaveKind::Number;
			else if (name == "string")
				kind = SaveKind::String;
			else if (name == "bool")
				kind = SaveKind::Bool;
			else if (name == "intList")
				kind = SaveKind::IntList;
			else if (name == "numberList")
				kind = SaveKind::NumberList;
			else if (name == "stringList")
				kind = SaveKind::StringList;
			else
				return false;
			return true;
		}

		bool ReadIntList(
			IJsonFacade& json, JsonNode node, const std::string& key, SaveRecord& record, std::string& reason)
		{
			if (!json.IsArray(node))
			{
				reason = "the value for '" + key + "' is not a list";
				return false;
			}

			const std::size_t count = json.GetSize(node);
			record.integers.clear();
			record.integers.reserve(count);
			for (std::size_t index = 0; index < count; ++index)
			{
				const JsonNode item = json.GetAt(node, index);
				if (!json.IsInteger(item))
				{
					reason = "the value for '" + key + "' is not a list of integers";
					return false;
				}
				record.integers.push_back(json.GetInteger(item));
			}
			return true;
		}

		bool ReadNumberList(
			IJsonFacade& json, JsonNode node, const std::string& key, SaveRecord& record, std::string& reason)
		{
			if (!json.IsArray(node))
			{
				reason = "the value for '" + key + "' is not a list";
				return false;
			}

			const std::size_t count = json.GetSize(node);
			record.numbers.clear();
			record.numbers.reserve(count);
			for (std::size_t index = 0; index < count; ++index)
			{
				const JsonNode item = json.GetAt(node, index);
				if (!json.IsNumber(item))
				{
					reason = "the value for '" + key + "' is not a list of numbers";
					return false;
				}
				record.numbers.push_back(json.GetNumber(item));
			}
			return true;
		}

		bool ReadStringList(
			IJsonFacade& json, JsonNode node, const std::string& key, SaveRecord& record, std::string& reason)
		{
			if (!json.IsArray(node))
			{
				reason = "the value for '" + key + "' is not a list";
				return false;
			}

			const std::size_t count = json.GetSize(node);
			record.texts.clear();
			record.texts.reserve(count);
			for (std::size_t index = 0; index < count; ++index)
			{
				const JsonNode item = json.GetAt(node, index);
				if (!json.IsString(item))
				{
					reason = "the value for '" + key + "' is not a list of strings";
					return false;
				}
				record.texts.push_back(json.GetString(item));
			}
			return true;
		}

		bool ReadValue(
			IJsonFacade& json, JsonNode node, const std::string& key, SaveRecord& record, std::string& reason)
		{
			switch (record.kind)
			{
			case SaveKind::Int:
				if (!json.IsInteger(node))
				{
					reason = "the value for '" + key + "' is not an integer";
					return false;
				}
				record.integer = json.GetInteger(node);
				return true;
			case SaveKind::Number:
				if (!json.IsNumber(node))
				{
					reason = "the value for '" + key + "' is not a number";
					return false;
				}
				record.number = json.GetNumber(node);
				return true;
			case SaveKind::String:
				if (!json.IsString(node))
				{
					reason = "the value for '" + key + "' is not a string";
					return false;
				}
				record.text = json.GetString(node);
				return true;
			case SaveKind::Bool:
				if (!json.IsBool(node))
				{
					reason = "the value for '" + key + "' is not a bool";
					return false;
				}
				record.boolean = json.GetBool(node);
				return true;
			case SaveKind::IntList: return ReadIntList(json, node, key, record, reason);
			case SaveKind::NumberList: return ReadNumberList(json, node, key, record, reason);
			case SaveKind::StringList: return ReadStringList(json, node, key, record, reason);
			}
			reason = "the key '" + key + "' has an unknown type";
			return false;
		}

		JsonNode WriteList(IJsonFacade& json, const SaveRecord& record)
		{
			const JsonNode array = json.CreateArray();
			switch (record.kind)
			{
			case SaveKind::IntList:
				for (const int item : record.integers)
					json.Push(array, json.CreateInteger(item));
				break;
			case SaveKind::NumberList:
				for (const double item : record.numbers)
					json.Push(array, json.CreateNumber(item));
				break;
			case SaveKind::StringList:
				for (const std::string& item : record.texts)
					json.Push(array, json.CreateString(item));
				break;
			default: break;
			}
			return array;
		}

		JsonNode WriteValue(IJsonFacade& json, const SaveRecord& record)
		{
			switch (record.kind)
			{
			case SaveKind::Int: return json.CreateInteger(record.integer);
			case SaveKind::Number: return json.CreateNumber(record.number);
			case SaveKind::String: return json.CreateString(record.text);
			case SaveKind::Bool: return json.CreateBool(record.boolean);
			case SaveKind::IntList:
			case SaveKind::NumberList:
			case SaveKind::StringList: return WriteList(json, record);
			}
			return json.CreateObject();
		}

	} // namespace

	bool ReadSaveDocument(IJsonFacade& json, std::map<std::string, SaveRecord>& values, std::string& reason)
	{
		const JsonNode root = json.GetRoot();
		if (!json.IsObject(root))
		{
			reason = "the save is not an object";
			return false;
		}

		if (!json.HasKey(root, "version"))
		{
			reason = "the version is missing";
			return false;
		}
		const JsonNode versionNode = json.GetKey(root, "version");
		if (!json.IsInteger(versionNode))
		{
			reason = "the version is not an integer";
			return false;
		}
		const int version = json.GetInteger(versionNode);
		if (version != SaveSystem::SupportedVersion)
		{
			reason = "version " + std::to_string(version) + " is not supported";
			return false;
		}

		if (!json.HasKey(root, "entries") || !json.IsArray(json.GetKey(root, "entries")))
		{
			reason = "entries is missing";
			return false;
		}

		const JsonNode entries = json.GetKey(root, "entries");
		const std::size_t count = json.GetSize(entries);
		for (std::size_t index = 0; index < count; ++index)
		{
			const JsonNode entry = json.GetAt(entries, index);
			if (!json.IsObject(entry))
			{
				reason = "an entry is not an object";
				return false;
			}

			if (!json.HasKey(entry, "key") || !json.IsString(json.GetKey(entry, "key")))
			{
				reason = "an entry has no key";
				return false;
			}
			const std::string key = json.GetString(json.GetKey(entry, "key"));
			if (key.empty())
			{
				reason = "an entry has an empty key";
				return false;
			}
			if (values.contains(key))
			{
				reason = "the key '" + key + "' is listed twice";
				return false;
			}

			if (!json.HasKey(entry, "type") || !json.IsString(json.GetKey(entry, "type")))
			{
				reason = "the key '" + key + "' has no type";
				return false;
			}
			SaveRecord record;
			if (!ParseKind(json.GetString(json.GetKey(entry, "type")), record.kind))
			{
				reason = "the key '" + key + "' has an unknown type";
				return false;
			}
			if (!json.HasKey(entry, "value"))
			{
				reason = "the key '" + key + "' has no value";
				return false;
			}
			if (!ReadValue(json, json.GetKey(entry, "value"), key, record, reason))
				return false;
			values.emplace(key, std::move(record));
		}
		return true;
	}

	void WriteSaveDocument(IJsonFacade& json, const std::map<std::string, SaveRecord>& values)
	{
		const JsonNode root = json.CreateObject();
		json.SetKey(root, "version", json.CreateInteger(SaveSystem::SupportedVersion));

		const JsonNode entries = json.CreateArray();
		for (const auto& [key, record] : values)
		{
			const JsonNode entry = json.CreateObject();
			json.SetKey(entry, "key", json.CreateString(key));
			json.SetKey(entry, "type", json.CreateString(TypeName(record.kind)));
			json.SetKey(entry, "value", WriteValue(json, record));
			json.Push(entries, entry);
		}
		json.SetKey(root, "entries", entries);
		json.SetRoot(root);
	}

} // namespace engine
