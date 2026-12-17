#include "engine/save/SaveSystem.h"

#include <exception>
#include <filesystem>
#include <map>
#include <string>
#include <utility>

#include "engine/core/Logger.h"
#include "engine/save/SaveData.h"
#include "facades/JsonFacade.h"
#include "save/SaveDocument.h"
#include "save/SaveRecords.h"

namespace engine
{

	namespace
	{

		struct State
		{
				std::string directory = "saves";
		};

		State& Data()
		{
			static State state;
			return state;
		}

		bool Report(const std::string& target, const std::string& reason, bool saving)
		{
			const char* prefix = saving ? "Save file could not be saved: " : "Save file is invalid: ";
			Logger::LogError(std::string(prefix) + target + " (" + reason + ")");
			return false;
		}

		bool IsReservedName(const std::string& slot)
		{
			std::string upper;
			upper.reserve(slot.size());
			for (const unsigned char character : slot)
			{
				if (character >= 'a' && character <= 'z')
					upper.push_back(static_cast<char>(character - 'a' + 'A'));
				else
					upper.push_back(static_cast<char>(character));
			}

			if (upper == "CON" || upper == "PRN" || upper == "AUX" || upper == "NUL")
				return true;

			if (upper.size() == 4 && (upper.compare(0, 3, "COM") == 0 || upper.compare(0, 3, "LPT") == 0))
			{
				const char digit = upper[3];
				return digit >= '1' && digit <= '9';
			}
			return false;
		}

		bool IsSlotName(const std::string& slot, std::string& reason)
		{
			if (slot.empty() || slot.size() > 64)
			{
				reason = "the slot name must be 1 to 64 letters, digits, '_' or '-'";
				return false;
			}

			for (const unsigned char character : slot)
			{
				const bool digit = character >= '0' && character <= '9';
				const bool letter = (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z');
				if (!digit && !letter && character != '_' && character != '-')
				{
					reason = "the slot name must be 1 to 64 letters, digits, '_' or '-'";
					return false;
				}
			}

			if (IsReservedName(slot))
			{
				reason = "the slot name is reserved by Windows";
				return false;
			}
			return true;
		}

		std::filesystem::path SlotPath(const std::string& slot, std::string& reason)
		{
			if (!IsSlotName(slot, reason))
				return {};
			return std::filesystem::path(Data().directory) / (slot + ".json");
		}

	} // namespace

	void SaveSystem::SetDirectory(const std::string& directory)
	{
		if (directory.empty())
		{
			Logger::LogWarning("SaveSystem directory is empty; using saves");
			Data().directory = "saves";
			return;
		}
		Data().directory = directory;
	}

	const std::string& SaveSystem::GetDirectory()
	{
		return Data().directory;
	}

	bool SaveSystem::Load(const std::string& slot, SaveData& data)
	{
		try
		{
			std::string reason;
			const std::filesystem::path file = SlotPath(slot, reason);
			if (!reason.empty())
				return Report(slot, reason, false);

			if (!std::filesystem::exists(file))
			{
				data.Clear();
				return true;
			}
			if (std::filesystem::is_directory(file))
				return Report(file.string(), "the path is a directory, not a file", false);

			JsonFacade json;
			if (!json.ReadFile(file.string()))
			{
				std::string error = json.GetLastError();
				if (error.empty())
					error = "the file could not be opened";
				return Report(file.string(), error, false);
			}

			std::map<std::string, SaveRecord> loaded;
			if (!ReadSaveDocument(json, loaded, reason))
				return Report(file.string(), reason, false);

			data.m_records->values = std::move(loaded);
			Logger::Log("Loaded save '" + slot + "' from " + file.string());
			return true;
		}
		catch (const std::exception& exception)
		{
			return Report(slot, exception.what(), false);
		}
	}

	bool SaveSystem::Save(const std::string& slot, const SaveData& data)
	{
		try
		{
			std::string reason;
			const std::filesystem::path file = SlotPath(slot, reason);
			if (!reason.empty())
				return Report(slot, reason, true);

			if (std::filesystem::exists(file) && std::filesystem::is_directory(file))
				return Report(file.string(), "the path is a directory, not a file", true);

			const std::filesystem::path parent = file.parent_path();
			if (!parent.empty())
				std::filesystem::create_directories(parent);

			JsonFacade json;
			WriteSaveDocument(json, data.m_records->values);
			if (!json.WriteFile(file.string()))
			{
				std::string error = json.GetLastError();
				if (error.empty())
					error = "the file could not be written";
				return Report(file.string(), error, true);
			}

			Logger::Log("Saved '" + slot + "' to " + file.string());
			return true;
		}
		catch (const std::exception& exception)
		{
			return Report(slot, exception.what(), true);
		}
	}

} // namespace engine
