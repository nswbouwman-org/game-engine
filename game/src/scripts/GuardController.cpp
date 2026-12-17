#include "scripts/GuardController.h"

#include <cmath>

#include <engine/components/Animator.h>
#include <engine/components/Sprite.h>
#include <engine/world/GameObject.h>

void GuardController::OnStart()
{
	m_lastPosition = GetGameObject()->GetWorldPosition();
}

void GuardController::OnUpdate(float /*deltaTime*/)
{
	const engine::Point position = GetGameObject()->GetWorldPosition();
	const engine::Point moved = position - m_lastPosition;
	m_lastPosition = position;

	const bool isMoving = moved.x != 0.0f || moved.y != 0.0f;
	if (engine::Animator* animator = GetGameObject()->GetComponent<engine::Animator>())
		animator->SetBool("moving", isMoving);

	if (isMoving)
	{
		if (std::abs(moved.x) > std::abs(moved.y))
			m_facingRow = moved.x > 0.0f ? 2 : 1;
		else
			m_facingRow = moved.y > 0.0f ? 0 : 3;
	}

	if (engine::Sprite* sprite = GetGameObject()->GetComponent<engine::Sprite>())
		sprite->sourceRect.y = m_facingRow * 64;
}
