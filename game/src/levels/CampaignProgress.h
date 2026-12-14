#pragma once

#include <string>

// Which levels are open, and which of those have been finished.
// Level 1 is always open. The next level opens when the one before it is finished,
// and a level stays open once the player has been inside it.
// Enabled turns a level off the door list. Reset locks everything again.
class CampaignProgress
{
	public:
		static constexpr int Count = 10;

		// Index 0 is unused. false keeps that level off the level list.
		static constexpr bool Enabled[Count + 1] = {
			false,
			true, true, true, true, true,
			false, false, false, false, false,
		};

		static bool IsEnabled(int number);
		static int LastListed();

		static int NumberFromName(const std::string& levelName);

		static void Visit(int number);
		static void Complete(int number);
		static void Reset();

		static bool IsVisited(int number);
		static bool IsCompleted(int number);
		static bool IsUnlocked(int number);
};
