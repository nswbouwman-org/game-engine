#include "levels/CampaignProgress.h"

#include <vector>

#include <engine/save/SaveData.h>
#include <engine/save/SaveSystem.h>

namespace
{

	bool g_visited[CampaignProgress::Count + 1] = {};
	bool g_completed[CampaignProgress::Count + 1] = {};
	std::string g_slot;
	engine::SaveData g_data;

	bool InRange(int number)
	{
		return number >= 1 && number <= CampaignProgress::Count;
	}

	void ClearFlags()
	{
		for (int number = 1; number <= CampaignProgress::Count; ++number)
		{
			g_visited[number] = false;
			g_completed[number] = false;
		}
	}

	std::vector<int> Collect(const bool* flags)
	{
		std::vector<int> numbers;
		for (int number = 1; number <= CampaignProgress::Count; ++number)
		{
			if (flags[number])
				numbers.push_back(number);
		}
		return numbers;
	}

	void Apply(const std::vector<int>& numbers, bool* flags)
	{
		for (int number = 1; number <= CampaignProgress::Count; ++number)
			flags[number] = false;
		for (const int number : numbers)
		{
			if (InRange(number))
				flags[number] = true;
		}
	}

	bool Unlocked(int number, const bool* visited, const bool* completed)
	{
		if (!CampaignProgress::IsEnabled(number))
			return false;
		if (number == 1)
			return true;
		return visited[number] || completed[number - 1];
	}

	int HighestUnlocked(const bool* visited, const bool* completed)
	{
		int best = 1;
		for (int number = 1; number <= CampaignProgress::Count; ++number)
		{
			if (Unlocked(number, visited, completed))
				best = number;
		}
		return best;
	}

	int ClearedCount(const bool* completed)
	{
		int count = 0;
		for (int number = 1; number <= CampaignProgress::Count; ++number)
		{
			if (CampaignProgress::IsEnabled(number) && completed[number])
				++count;
		}
		return count;
	}

	bool Occupied(const bool* visited, const bool* completed)
	{
		for (int number = 1; number <= CampaignProgress::Count; ++number)
		{
			if (visited[number] || completed[number])
				return true;
		}
		return false;
	}

	void ReadFlags()
	{
		Apply(g_data.GetIntList("visitedLevels"), g_visited);
		Apply(g_data.GetIntList("completedLevels"), g_completed);
	}

	void WriteFlags()
	{
		g_data.SetIntList("visitedLevels", Collect(g_visited));
		g_data.SetIntList("completedLevels", Collect(g_completed));
	}

	bool Store()
	{
		if (g_slot.empty())
			return false;
		WriteFlags();
		return engine::SaveSystem::Save(g_slot, g_data);
	}

} // namespace

std::string CampaignProgress::SlotName(int index)
{
	return "slot" + std::to_string(index);
}

CampaignProgress::SlotPreview CampaignProgress::Preview(const std::string& slot)
{
	SlotPreview preview;
	engine::SaveData data;
	if (!engine::SaveSystem::Load(slot, data))
	{
		preview.readable = false;
		return preview;
	}

	bool visited[Count + 1] = {};
	bool completed[Count + 1] = {};
	Apply(data.GetIntList("visitedLevels"), visited);
	Apply(data.GetIntList("completedLevels"), completed);
	preview.occupied = Occupied(visited, completed);
	preview.continueLevel = HighestUnlocked(visited, completed);
	preview.cleared = ClearedCount(completed);
	return preview;
}

bool CampaignProgress::BeginNewGame(const std::string& slot)
{
	g_slot = slot;
	ClearFlags();
	g_data.Clear();
	return Store();
}

bool CampaignProgress::ContinueSlot(const std::string& slot)
{
	engine::SaveData loaded;
	if (!engine::SaveSystem::Load(slot, loaded))
		return false;

	bool visited[Count + 1] = {};
	bool completed[Count + 1] = {};
	Apply(loaded.GetIntList("visitedLevels"), visited);
	Apply(loaded.GetIntList("completedLevels"), completed);
	if (!Occupied(visited, completed))
		return false;

	g_data = std::move(loaded);
	g_slot = slot;
	ReadFlags();
	return true;
}

bool CampaignProgress::SaveToSlot(const std::string& slot)
{
	g_slot = slot;
	return Store();
}

int CampaignProgress::ContinueLevel()
{
	return HighestUnlocked(g_visited, g_completed);
}

int CampaignProgress::NumberFromName(const std::string& levelName)
{
	if (levelName.rfind("Level", 0) != 0)
		return 0;

	int number = 0;
	for (std::size_t index = 5; index < levelName.size(); ++index)
	{
		const char digit = levelName[index];
		if (digit < '0' || digit > '9')
			return 0;
		number = number * 10 + (digit - '0');
	}
	return number;
}

bool CampaignProgress::IsEnabled(int number)
{
	return InRange(number) && Enabled[number];
}

int CampaignProgress::LastListed()
{
	int last = 0;
	for (int number = 1; number <= Count; ++number)
	{
		if (Enabled[number])
			last = number;
	}
	return last;
}

void CampaignProgress::Visit(int number)
{
	if (!InRange(number))
		return;
	g_visited[number] = true;
	Store();
}

void CampaignProgress::Complete(int number)
{
	if (!InRange(number))
		return;
	g_completed[number] = true;
	Store();
}

void CampaignProgress::Reset()
{
	ClearFlags();
	g_data.Clear();
	Store();
}

bool CampaignProgress::IsVisited(int number)
{
	return InRange(number) && g_visited[number];
}

bool CampaignProgress::IsCompleted(int number)
{
	return InRange(number) && g_completed[number];
}

bool CampaignProgress::IsUnlocked(int number)
{
	return Unlocked(number, g_visited, g_completed);
}
