#pragma once

#include <string>

// Which levels are open, and which of those have been finished.
// Level 1 is always open. The next level opens when the one before it is finished,
// and a level stays open once the player has been inside it. Reset clears the current slot.
// Call SetLevelCount from the level manifest size (levels.json) after load / editor CRUD.
// The validation game keeps three slots, slot1 through slot3, under saves/.
class CampaignProgress
{
	public:
		static constexpr int SlotCount = 3;
		static constexpr const char IdPrefix[] = "Level";

		struct SlotPreview
		{
				bool readable = true;
				bool occupied = false;
				int continueLevel = 1;
				int cleared = 0;
		};

		static void SetLevelCount(int count);
		static int Count();

		static std::string SlotName(int index);

		// Reads one slot without changing the game that is currently in memory.
		static SlotPreview Preview(const std::string& slot);

		// Empties that slot and makes it the one further progress is written to.
		static bool BeginNewGame(const std::string& slot);

		// Makes that slot the current game. False when the file is missing, empty or broken.
		static bool ContinueSlot(const std::string& slot);

		// Writes the current progress into that slot and keeps saving there.
		static bool SaveToSlot(const std::string& slot);

		static int ContinueLevel();

		static std::string NameFromNumber(int number);
		static int NumberFromName(const std::string& levelName);

		static void Visit(int number);
		static void Complete(int number);
		static void Reset();

		static bool IsVisited(int number);
		static bool IsCompleted(int number);
		static bool IsUnlocked(int number);
};
