#include "levels/CampaignProgress.h"

namespace
{

	bool g_visited[CampaignProgress::Count + 1] = {};
	bool g_completed[CampaignProgress::Count + 1] = {};

	bool InRange(int number)
	{
		return number >= 1 && number <= CampaignProgress::Count;
	}

} // namespace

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
	if (InRange(number))
		g_visited[number] = true;
}

void CampaignProgress::Complete(int number)
{
	if (InRange(number))
		g_completed[number] = true;
}

void CampaignProgress::Reset()
{
	for (int number = 1; number <= Count; ++number)
	{
		g_visited[number] = false;
		g_completed[number] = false;
	}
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
	if (!IsEnabled(number))
		return false;
	if (number == 1)
		return true;
	return g_visited[number] || g_completed[number - 1];
}
