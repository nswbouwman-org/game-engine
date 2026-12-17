#pragma once

#include <map>
#include <string>
#include <vector>

namespace engine
{

	enum class SaveKind
	{
		Int,
		Number,
		String,
		Bool,
		IntList,
		NumberList,
		StringList
	};

	// One stored value. SaveData owns these. SaveDocument turns them into JSON.
	struct SaveRecord
	{
			SaveKind kind = SaveKind::Int;
			int integer = 0;
			double number = 0.0;
			std::string text;
			bool boolean = false;
			std::vector<int> integers;
			std::vector<double> numbers;
			std::vector<std::string> texts;
	};

	struct SaveRecords
	{
			std::map<std::string, SaveRecord> values;
	};

} // namespace engine
