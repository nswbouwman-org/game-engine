#include "scripts/PlayerController.h"

#include <engine/input/Input.h>
#include <engine/world/Transform.h>

using engine::Input;
using engine::KeyCode;

void PlayerController::OnUpdate(float deltaTime)
{
	engine::Point direction;
	if (Input::GetKey(KeyCode::Left) || Input::GetKey(KeyCode::A))
		direction.x -= 1.0f;
	if (Input::GetKey(KeyCode::Right) || Input::GetKey(KeyCode::D))
		direction.x += 1.0f;
	if (Input::GetKey(KeyCode::Up) || Input::GetKey(KeyCode::W))
		direction.y -= 1.0f; // y increases downward
	if (Input::GetKey(KeyCode::Down) || Input::GetKey(KeyCode::S))
		direction.y += 1.0f;

	// TODO(US14): via Rigidbody::SetVelocity, so the player cannot walk through walls.
	GetTransform().position += direction * (speed * deltaTime);
}
