#include "engine/ai/NavigationAgent.h"

#include <cmath>

#include "engine/ai/Navigation.h"
#include "engine/core/Color.h"
#include "engine/core/DebugDraw.h"
#include "engine/world/GameObject.h"

namespace engine
{

	void NavigationAgent::SetDestination(Point destination)
	{
		// Same cell as before: keep walking the route we already have.
		if (m_hasDestination && Navigation::IsSameCell(destination, m_destination))
			return;

		m_destination = destination;
		m_hasDestination = true;
		m_path = Navigation::FindPath(GetGameObject()->GetWorldPosition(), destination);
		m_nextPoint = 0;
	}

	void NavigationAgent::Stop()
	{
		m_path.clear();
		m_nextPoint = 0;
		m_hasDestination = false;
	}

	bool NavigationAgent::HasPath() const
	{
		return m_nextPoint < m_path.size();
	}

	const std::vector<Point>& NavigationAgent::GetPath() const
	{
		return m_path;
	}

	void NavigationAgent::OnUpdate(float deltaTime)
	{
		if (!HasPath())
			return;

		// TODO(US14): move via the Rigidbody once physics has bodies. The route already goes around walls.
		Point& position = GetTransform().position;
		float stepLeft = speed * deltaTime;

		// Walk toward the next point of the route. Reached it? Then on to the one after.
		while (HasPath() && stepLeft > 0.0f)
		{
			const Point target = m_path[m_nextPoint];
			const Point toTarget = target - position;
			const float distance = std::sqrt(toTarget.x * toTarget.x + toTarget.y * toTarget.y);
			if (distance <= stepLeft)
			{
				position = target;
				stepLeft -= distance;
				++m_nextPoint;
			}
			else
			{
				position += toTarget * (stepLeft / distance);
				stepLeft = 0.0f;
			}
		}

		// Debug view (US13 Medium): the rest of the route as a line.
		if (DebugDraw::IsEnabled())
		{
			Point from = position;
			for (std::size_t index = m_nextPoint; index < m_path.size(); ++index)
			{
				DebugDraw::DrawLine(from, m_path[index], Color{ 1.0f, 0.9f, 0.2f, 1.0f });
				from = m_path[index];
			}
		}
	}

} // namespace engine
