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
	if (!InRange(number))
		return false;
	if (number == 1)
		return true;
	return g_visited[number] || g_completed[number - 1];
}
