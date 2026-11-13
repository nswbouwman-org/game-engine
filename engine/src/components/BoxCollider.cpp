// Copyright (c) 2026 Team F
#include "engine/components/BoxCollider.h"

#include <cmath>

#include "engine/core/Math.h"
#include "engine/world/GameObject.h"

namespace engine
{

Rect BoxCollider::GetWorldBounds() const
{
	const GameObject* object = GetGameObject();
	if (object == nullptr)
		return {};

	const Point scale = object->GetWorldScale();
	const float scaled_offset_x = offset.x * scale.x;
	const float scaled_offset_y = offset.y * scale.y;
	const Point rotated_offset = RotateClockwise(Point{ scaled_offset_x, scaled_offset_y }, object->GetWorldRotation());
	const Point center = object->GetWorldPosition();

	const float radians = object->GetWorldRotation() * kDegreesToRadians;
	const float cosine = std::abs(std::cos(radians));
	const float sine = std::abs(std::sin(radians));
	const float scaled_width = width * std::abs(scale.x);
	const float scaled_height = height * std::abs(scale.y);
	const float bounds_width = scaled_width * cosine + scaled_height * sine;
	const float bounds_height = scaled_width * sine + scaled_height * cosine;

	return Rect{
		center.x + rotated_offset.x - bounds_width * 0.5f,
		center.y + rotated_offset.y - bounds_height * 0.5f,
		bounds_width,
		bounds_height
	};
}

}
