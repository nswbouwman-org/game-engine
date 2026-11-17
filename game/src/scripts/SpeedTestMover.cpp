#include "scripts/SpeedTestMover.h"

#include <engine/world/Transform.h>

// Testobject voor de gameplay-snelheid (US06).
void SpeedTestMover::OnUpdate(float deltaTime)
{
	engine::Transform& transform = GetTransform();
	transform.position.x += m_direction * speed * deltaTime;
	transform.rotation += rotationSpeed * deltaTime;

	if (transform.position.x > maxX)
	{
		transform.position.x = maxX;
		m_direction = -1.0f;
	}
	else if (transform.position.x < minX)
	{
		transform.position.x = minX;
		m_direction = 1.0f;
	}
}
