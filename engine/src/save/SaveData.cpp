#include "engine/save/SaveData.h"

#include <utility>

#include "engine/core/Logger.h"
#include "save/SaveRecords.h"

namespace engine
{

	namespace
	{

		const SaveRecord* Find(const SaveRecords& records, const std::string& key)
		{
			const auto found = records.values.find(key);
			if (found == records.values.end())
				return nullptr;
			return &found->second;
		}

		void Put(SaveRecords& records, const std::string& key, SaveRecord record)
		{
			if (key.empty())
			{
				Logger::LogWarning("SaveData ignored an empty key");
				return;
			}
			records.values[key] = std::move(record);
		}

	} // namespace

	SaveData::SaveData()
		: m_records(std::make_unique<SaveRecords>())
	{
	}

	SaveData::~SaveData() = default;

	SaveData::SaveData(const SaveData& other)
		: m_records(std::make_unique<SaveRecords>(*other.m_records))
	{
	}

	SaveData& SaveData::operator=(const SaveData& other)
	{
		if (this != &other)
			*m_records = *other.m_records;
		return *this;
	}

	SaveData::SaveData(SaveData&& other) noexcept = default;

	SaveData& SaveData::operator=(SaveData&& other) noexcept = default;

	void SaveData::Clear()
	{
		m_records->values.clear();
	}

	bool SaveData::Has(const std::string& key) const
	{
		return Find(*m_records, key) != nullptr;
	}

	void SaveData::Remove(const std::string& key)
	{
		m_records->values.erase(key);
	}

	void SaveData::SetInt(const std::string& key, int value)
	{
		SaveRecord record;
		record.kind = SaveKind::Int;
		record.integer = value;
		Put(*m_records, key, std::move(record));
	}

	void SaveData::SetNumber(const std::string& key, double value)
	{
		SaveRecord record;
		record.kind = SaveKind::Number;
		record.number = value;
		Put(*m_records, key, std::move(record));
	}

	void SaveData::SetString(const std::string& key, const std::string& value)
	{
		SaveRecord record;
		record.kind = SaveKind::String;
		record.text = value;
		Put(*m_records, key, std::move(record));
	}

	void SaveData::SetBool(const std::string& key, bool value)
	{
		SaveRecord record;
		record.kind = SaveKind::Bool;
		record.boolean = value;
		Put(*m_records, key, std::move(record));
	}

	void SaveData::SetIntList(const std::string& key, const std::vector<int>& values)
	{
		SaveRecord record;
		record.kind = SaveKind::IntList;
		record.integers = values;
		Put(*m_records, key, std::move(record));
	}

	void SaveData::SetNumberList(const std::string& key, const std::vector<double>& values)
	{
		SaveRecord record;
		record.kind = SaveKind::NumberList;
		record.numbers = values;
		Put(*m_records, key, std::move(record));
	}

	void SaveData::SetStringList(const std::string& key, const std::vector<std::string>& values)
	{
		SaveRecord record;
		record.kind = SaveKind::StringList;
		record.texts = values;
		Put(*m_records, key, std::move(record));
	}

	int SaveData::GetInt(const std::string& key, int fallback) const
	{
		const SaveRecord* record = Find(*m_records, key);
		if (record == nullptr || record->kind != SaveKind::Int)
			return fallback;
		return record->integer;
	}

	double SaveData::GetNumber(const std::string& key, double fallback) const
	{
		const SaveRecord* record = Find(*m_records, key);
		if (record == nullptr || record->kind != SaveKind::Number)
			return fallback;
		return record->number;
	}

	std::string SaveData::GetString(const std::string& key, const std::string& fallback) const
	{
		const SaveRecord* record = Find(*m_records, key);
		if (record == nullptr || record->kind != SaveKind::String)
			return fallback;
		return record->text;
	}

	bool SaveData::GetBool(const std::string& key, bool fallback) const
	{
		const SaveRecord* record = Find(*m_records, key);
		if (record == nullptr || record->kind != SaveKind::Bool)
			return fallback;
		return record->boolean;
	}

	std::vector<int> SaveData::GetIntList(const std::string& key) const
	{
		const SaveRecord* record = Find(*m_records, key);
		if (record == nullptr || record->kind != SaveKind::IntList)
			return {};
		return record->integers;
	}

	std::vector<double> SaveData::GetNumberList(const std::string& key) const
	{
		const SaveRecord* record = Find(*m_records, key);
		if (record == nullptr || record->kind != SaveKind::NumberList)
			return {};
		return record->numbers;
	}

	std::vector<std::string> SaveData::GetStringList(const std::string& key) const
	{
		const SaveRecord* record = Find(*m_records, key);
		if (record == nullptr || record->kind != SaveKind::StringList)
			return {};
		return record->texts;
	}

} // namespace engine
