#include "engine/components/Collider.h"

#include <algorithm>
#include <cmath>

#include "engine/components/Rigidbody.h"
#include "engine/core/Color.h"
#include "engine/core/DebugDraw.h"
#include "engine/world/Camera.h"
#include "engine/world/GameObject.h"
#include "engine/world/Scene.h"
#include "facades/IPhysicsFacade.h"
#include "facades/IRenderFacade.h"
#include "physics/BodyBuilder.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		constexpr float Pi = 3.14159265358979f;
		constexpr int CircleSegments = 24;

		Point Rotate(Point point, float degrees)
		{
			const float radians = degrees * Pi / 180.0f;
			const float cosine = std::cos(radians);
			const float sine = std::sin(radians);
			return { point.x * cosine - point.y * sine, point.x * sine + point.y * cosine };
		}

		Color DebugColor(bool isTrigger, const Rigidbody* body)
		{
			if (isTrigger)
				return Color{ 1.0f, 0.9f, 0.2f, 1.0f }; // yellow
			if (body == nullptr || body->bodyType == BodyType::Static)
				return Color{ 0.2f, 0.9f, 0.3f, 1.0f }; // green
			if (body->bodyType == BodyType::Kinematic)
				return Color{ 0.3f, 0.9f, 0.9f, 1.0f }; // cyan
			return Color{ 0.3f, 0.6f, 1.0f, 1.0f };     // blue
		}

		// A level has hundreds of colliders. Only the ones near the camera are drawn, with a wide margin.
		bool IsNearCamera(const Component& component, Point center, float size)
		{
			const Scene* scene = component.GetScene();
			const Camera* camera = scene != nullptr ? scene->GetMainCamera() : nullptr;
			const IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
			if (camera == nullptr || renderer == nullptr)
				return true;

			const Point window = renderer->GetWindowSize();
			const float zoom = camera->zoom > 0.0f ? camera->zoom : 1.0f;
			const float reach = std::max(window.x, window.y) * std::max(zoom, 1.0f / zoom) + size;
			const Point cameraPosition = camera->GetWorldPosition();
			return std::abs(center.x - cameraPosition.x) <= reach && std::abs(center.y - cameraPosition.y) <= reach;
		}

	} // namespace

	void Collider::OnStart()
	{
		GameObject* owner = GetGameObject();
		if (owner == nullptr)
			return;

		// With a Rigidbody the Rigidbody makes the body. It does that for us, because it may start later.
		if (Rigidbody* body = owner->GetComponent<Rigidbody>())
		{
			body->CreateBody();
			return;
		}

		// Without a Rigidbody the collider is a static obstacle, like a wall.
		IPhysicsFacade* physics = ServiceLocator::Get<IPhysicsFacade>();
		if (physics == nullptr || m_staticBody != NoBody)
			return;

		BodyDescription description;
		description.owner = owner;
		description.type = BodyType::Static;
		description.shape = DescribeShape(*this);
		m_staticBody = physics->CreateBody(description);
	}

	void Collider::OnDestroy()
	{
		ReleaseStaticBody();
	}

	void Collider::ReleaseStaticBody()
	{
		if (m_staticBody == NoBody)
			return;

		if (IPhysicsFacade* physics = ServiceLocator::Get<IPhysicsFacade>())
			physics->DestroyBody(m_staticBody);
		m_staticBody = NoBody;
	}

	void Collider::OnRender()
	{
		if (!DebugDraw::IsEnabled())
			return;

		const GameObject* owner = GetGameObject();
		if (owner == nullptr)
			return;

		// The collider turns with its object, like the shape in the physics world.
		const float rotation = owner->GetTransform().rotation;
		const Point center = owner->GetWorldPosition() + Rotate(offset, rotation);
		const Color color = DebugColor(isTrigger, owner->GetComponent<Rigidbody>());

		if (GetShape() == ColliderShape::Circle)
		{
			const auto* circle = dynamic_cast<const CircleCollider*>(this);
			const float radius = circle != nullptr ? circle->radius : 16.0f;
			if (!IsNearCamera(*this, center, radius))
				return;

			Point previous = center + Point{ radius, 0.0f };
			for (int segment = 1; segment <= CircleSegments; ++segment)
			{
				const float angle = 2.0f * Pi * static_cast<float>(segment) / static_cast<float>(CircleSegments);
				const Point next = center + Point{ std::cos(angle) * radius, std::sin(angle) * radius };
				DebugDraw::DrawLine(previous, next, color);
				previous = next;
			}
			// A line from the center to the edge shows how the circle is turned.
			DebugDraw::DrawLine(center, center + Rotate(Point{ radius, 0.0f }, rotation), color);
			return;
		}

		const auto* box = dynamic_cast<const BoxCollider*>(this);
		const float halfWidth = (box != nullptr ? box->width : 32.0f) * 0.5f;
		const float halfHeight = (box != nullptr ? box->height : 32.0f) * 0.5f;
		if (!IsNearCamera(*this, center, std::max(halfWidth, halfHeight) * 1.5f))
			return;

		const Point corners[4] = {
			center + Rotate(Point{ -halfWidth, -halfHeight }, rotation),
			center + Rotate(Point{ halfWidth, -halfHeight }, rotation),
			center + Rotate(Point{ halfWidth, halfHeight }, rotation),
			center + Rotate(Point{ -halfWidth, halfHeight }, rotation),
		};
		for (int corner = 0; corner < 4; ++corner)
			DebugDraw::DrawLine(corners[corner], corners[(corner + 1) % 4], color);
	}

} // namespace engine
