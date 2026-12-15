#pragma once

#include <memory>
#include <string>
#include <vector>

namespace engine
{

	struct SaveRecords;

	// The numbers, strings, bools and lists inside one save (US11).
	// SaveSystem reads and writes a SaveData. It does not keep a copy of its own.
	// A getter returns the fallback when the key is missing or holds another type.
	class SaveData
	{
			friend class SaveSystem;

		public:
			SaveData();
			~SaveData();
			SaveData(const SaveData& other);
			SaveData& operator=(const SaveData& other);
			SaveData(SaveData&& other) noexcept;
			SaveData& operator=(SaveData&& other) noexcept;

			void Clear();
			[[nodiscard]] bool Has(const std::string& key) const;
			void Remove(const std::string& key);

			void SetInt(const std::string& key, int value);
			void SetNumber(const std::string& key, double value);
			void SetString(const std::string& key, const std::string& value);
			void SetBool(const std::string& key, bool value);
			void SetIntList(const std::string& key, const std::vector<int>& values);
			void SetNumberList(const std::string& key, const std::vector<double>& values);
			void SetStringList(const std::string& key, const std::vector<std::string>& values);

			[[nodiscard]] int GetInt(const std::string& key, int fallback = 0) const;
			[[nodiscard]] double GetNumber(const std::string& key, double fallback = 0.0) const;
			[[nodiscard]] std::string GetString(const std::string& key, const std::string& fallback = {}) const;
			[[nodiscard]] bool GetBool(const std::string& key, bool fallback = false) const;
			[[nodiscard]] std::vector<int> GetIntList(const std::string& key) const;
			[[nodiscard]] std::vector<double> GetNumberList(const std::string& key) const;
			[[nodiscard]] std::vector<std::string> GetStringList(const std::string& key) const;

		private:
			std::unique_ptr<SaveRecords> m_records;
	};

} // namespace engine
