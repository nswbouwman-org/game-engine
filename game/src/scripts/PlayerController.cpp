#include "scripts/PlayerController.h"

#include <cmath>

#include <engine/input/Input.h>
#include <engine/world/Transform.h>

using engine::Input;

void PlayerController::OnUpdate(float deltaTime)
{
	// Actions instead of fixed keys: the keys for each action are in assets/input.json (US03).
	engine::Point direction;
	if (Input::GetAction("MoveLeft"))
		direction.x -= 1.0f;
	if (Input::GetAction("MoveRight"))
		direction.x += 1.0f;
	if (Input::GetAction("MoveUp"))
		direction.y -= 1.0f; // y increases downward
	if (Input::GetAction("MoveDown"))
		direction.y += 1.0f;

	const float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
	if (length > 0.0f)
	{
		direction.x /= length;
		direction.y /= length;
	}

	engine::Transform& transform = GetTransform();
	transform.position.x += direction.x * speed * deltaTime;
	transform.position.y += direction.y * speed * deltaTime;
}
