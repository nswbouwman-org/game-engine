#pragma once

// Which levels are open, and which of those have been finished.
// Level 1 is always open. The next level opens when the one before it is finished,
// and a level stays open once the player has been inside it. Reset locks everything again.
class CampaignProgress
{
	public:
		static constexpr int Count = 10;

		static void Visit(int number);
		static void Complete(int number);
		static void Reset();

		static bool IsVisited(int number);
		static bool IsCompleted(int number);
		static bool IsUnlocked(int number);
};
