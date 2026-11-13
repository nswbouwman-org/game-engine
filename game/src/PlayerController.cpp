// Copyright (c) 2026 Team F
#include "PlayerController.h"

#include <cmath>
#include <exception>

#include "engine/components/BoxCollider.h"
#include "engine/core/Logger.h"
#include "engine/input/Keyboard.h"
#include "engine/world/GameObject.h"
#include "engine/world/Scene.h"

namespace game
{

void PlayerController::SetProperty(const std::string& key, const std::string& value)
{
	if (key != "speed")
		return;
	try
	{
		speed_ = std::stof(value);
	}
	catch (const std::exception&)
	{
		engine::Logger::LogWarning("PlayerController speed is not a number: " + value);
	}
}

void PlayerController::OnUpdate(float dt)
{
	engine::Point direction;
	if (engine::Keyboard::GetKey(engine::KeyCode::A) || engine::Keyboard::GetKey(engine::KeyCode::Left))
		direction.x -= 1.f;
	if (engine::Keyboard::GetKey(engine::KeyCode::D) || engine::Keyboard::GetKey(engine::KeyCode::Right))
		direction.x += 1.f;
	if (engine::Keyboard::GetKey(engine::KeyCode::W) || engine::Keyboard::GetKey(engine::KeyCode::Up))
		direction.y -= 1.f;
	if (engine::Keyboard::GetKey(engine::KeyCode::S) || engine::Keyboard::GetKey(engine::KeyCode::Down))
		direction.y += 1.f;

	const float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
	if (length > 0.f)
	{
		direction.x /= length;
		direction.y /= length;
	}

	MoveAxis(direction.x * speed_ * dt, 0.f);
	MoveAxis(0.f, direction.y * speed_ * dt);
}

void PlayerController::MoveAxis(float dx, float dy)
{
	if (dx == 0.f && dy == 0.f)
		return;

	engine::GameObject* object = GetGameObject();
	if (object == nullptr)
		return;

	engine::Transform& transform = object->GetTransform();
	transform.position.x += dx;
	transform.position.y += dy;

	engine::BoxCollider* own = object->GetComponent<engine::BoxCollider>();
	engine::Scene* scene = object->GetScene();
	if (own == nullptr || scene == nullptr)
		return;

	const engine::Rect player_bounds = own->GetWorldBounds();
	bool is_blocked = false;
	scene->Visit([object, &player_bounds, &is_blocked](engine::GameObject& other)
	{
		if (is_blocked || &other == object || !other.IsActiveInWorld())
			return;
		engine::BoxCollider* collider = other.GetComponent<engine::BoxCollider>();
		if (collider == nullptr || !collider->IsActive())
			return;
		if (player_bounds.Intersects(collider->GetWorldBounds()))
			is_blocked = true;
	});

	if (is_blocked)
	{
		transform.position.x -= dx;
		transform.position.y -= dy;
	}
}

}
