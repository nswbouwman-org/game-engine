#pragma once

#include <string>

namespace engine
{

	class SaveData;

	// Reads and writes one slot file (US11). The values live in a SaveData.
	// A missing file starts a new empty SaveData and returns true. It does not create the file.
	// A broken file is logged and the SaveData you passed stays as it was.
	//
	//     SaveData progress;
	//     SaveSystem::Load("slot1", progress);
	//     progress.SetInt("level", 3);
	//     SaveSystem::Save("slot1", progress);
	//
	// The file is saves/<slot>.json unless SetDirectory chooses another folder.
	// A slot name is 1 to 64 letters, digits, '_' or '-'.
	class SaveSystem
	{
		public:
			static constexpr int SupportedVersion = 1;

			static void SetDirectory(const std::string& directory);
			[[nodiscard]] static const std::string& GetDirectory();

			[[nodiscard]] static bool Load(const std::string& slot, SaveData& data);
			[[nodiscard]] static bool Save(const std::string& slot, const SaveData& data);
	};

} // namespace engine
