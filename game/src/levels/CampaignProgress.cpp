#include "levels/CampaignProgress.h"

#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

#include <engine/save/SaveData.h>
#include <engine/save/SaveSystem.h>

namespace
{

	int g_count = 0;
	std::vector<char> g_visited;
	std::vector<char> g_completed;
	std::string g_slot;
	engine::SaveData g_data;

	constexpr std::size_t IdPrefixLen = sizeof(CampaignProgress::IdPrefix) - 1;

	bool InRange(int number)
	{
		return number >= 1 && number <= g_count;
	}

	void ClearFlags()
	{
		std::fill(g_visited.begin(), g_visited.end(), 0);
		std::fill(g_completed.begin(), g_completed.end(), 0);
	}

	std::vector<int> Collect(const std::vector<char>& flags)
	{
		std::vector<int> numbers;
		for (int number = 1; number <= g_count; ++number)
		{
			if (flags[static_cast<std::size_t>(number)] != 0)
				numbers.push_back(number);
		}
		return numbers;
	}

	void Apply(const std::vector<int>& numbers, std::vector<char>& flags)
	{
		std::fill(flags.begin(), flags.end(), 0);
		for (const int number : numbers)
		{
			if (InRange(number))
				flags[static_cast<std::size_t>(number)] = 1;
		}
	}

	bool Unlocked(int number, const std::vector<char>& visited, const std::vector<char>& completed)
	{
		if (!InRange(number))
			return false;
		if (number == 1)
			return true;
		return visited[static_cast<std::size_t>(number)] != 0 ||
			   completed[static_cast<std::size_t>(number - 1)] != 0;
	}

	int HighestUnlocked(const std::vector<char>& visited, const std::vector<char>& completed)
	{
		int best = 1;
		for (int number = 1; number <= g_count; ++number)
		{
			if (Unlocked(number, visited, completed))
				best = number;
		}
		return best;
	}

	int ClearedCount(const std::vector<char>& completed)
	{
		int count = 0;
		for (int number = 1; number <= g_count; ++number)
		{
			if (completed[static_cast<std::size_t>(number)] != 0)
				++count;
		}
		return count;
	}

	bool Occupied(const std::vector<char>& visited, const std::vector<char>& completed)
	{
		for (int number = 1; number <= g_count; ++number)
		{
			if (visited[static_cast<std::size_t>(number)] != 0 || completed[static_cast<std::size_t>(number)] != 0)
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

void CampaignProgress::SetLevelCount(int count)
{
	if (count < 0)
		count = 0;
	g_count = count;
	g_visited.resize(static_cast<std::size_t>(count) + 1, 0);
	g_completed.resize(static_cast<std::size_t>(count) + 1, 0);
}

int CampaignProgress::Count()
{
	return g_count;
}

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

	std::vector<char> visited(static_cast<std::size_t>(g_count) + 1, 0);
	std::vector<char> completed(static_cast<std::size_t>(g_count) + 1, 0);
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

	std::vector<char> visited(static_cast<std::size_t>(g_count) + 1, 0);
	std::vector<char> completed(static_cast<std::size_t>(g_count) + 1, 0);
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

std::string CampaignProgress::NameFromNumber(int number)
{
	return std::string(IdPrefix) + std::to_string(number);
}

int CampaignProgress::NumberFromName(const std::string& levelName)
{
	if (levelName.size() <= IdPrefixLen || levelName.compare(0, IdPrefixLen, IdPrefix) != 0)
		return 0;

	char* end = nullptr;
	const long number = std::strtol(levelName.c_str() + IdPrefixLen, &end, 10);
	if (end == levelName.c_str() + IdPrefixLen || *end != '\0' || number < 1)
		return 0;
	return static_cast<int>(number);
}

void CampaignProgress::Visit(int number)
{
	if (!InRange(number))
		return;
	g_visited[static_cast<std::size_t>(number)] = 1;
	Store();
}

void CampaignProgress::Complete(int number)
{
	if (!InRange(number))
		return;
	g_completed[static_cast<std::size_t>(number)] = 1;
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
	return InRange(number) && g_visited[static_cast<std::size_t>(number)] != 0;
}

bool CampaignProgress::IsCompleted(int number)
{
	return InRange(number) && g_completed[static_cast<std::size_t>(number)] != 0;
}

bool CampaignProgress::IsUnlocked(int number)
{
	return Unlocked(number, g_visited, g_completed);
}
