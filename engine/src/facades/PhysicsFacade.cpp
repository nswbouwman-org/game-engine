#include "facades/PhysicsFacade.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>

#include "engine/events/CollisionEvent.h"
#include "engine/world/GameObject.h"
#include "services/EventQueue.h"

namespace engine
{

	namespace
	{

		constexpr float Pi = 3.14159265358979f;
		constexpr float MinSize = 1.0f; // pixels: a shape of size 0 is not a shape

		// A Transform is only treated as "moved from code" when it differs by more than this.
		constexpr float MovedPixels = 0.001f;
		constexpr float MovedDegrees = 0.001f;

		b2Vec2 ToMeters(Point pixels)
		{
			return b2Vec2{ pixels.x / PhysicsFacade::PixelsPerMeter, pixels.y / PhysicsFacade::PixelsPerMeter };
		}

		Point ToPixels(b2Vec2 meters)
		{
			return Point{ meters.x * PhysicsFacade::PixelsPerMeter, meters.y * PhysicsFacade::PixelsPerMeter };
		}

		float DegreesToRadians(float degrees)
		{
			return degrees * Pi / 180.0f;
		}

		float RadiansToDegrees(float radians)
		{
			return radians * 180.0f / Pi;
		}

		// b2MakeRot and b2Rot_GetAngle are fast approximations. A turn of 30 degrees would come back as 30.03,
		// so a frozen rotation would still drift. The exact functions cost nothing noticeable here.
		b2Rot MakeRotation(float degrees)
		{
			const float radians = DegreesToRadians(degrees);
			return b2Rot{ std::cos(radians), std::sin(radians) };
		}

		float RotationToDegrees(b2Rot rotation)
		{
			return RadiansToDegrees(std::atan2(rotation.s, rotation.c));
		}

		// Box2D reports an angle from -180 to 180. The Transform may hold another turn of the same angle,
		// so only the difference is applied.
		float WrapDegrees(float degrees)
		{
			while (degrees > 180.0f)
				degrees -= 360.0f;
			while (degrees <= -180.0f)
				degrees += 360.0f;
			return degrees;
		}

		b2BodyType ToBox2D(BodyType type)
		{
			switch (type)
			{
			case BodyType::Static: return b2_staticBody;
			case BodyType::Kinematic: return b2_kinematicBody;
			case BodyType::Dynamic: break;
			}
			return b2_dynamicBody;
		}

		GameObject* OwnerOf(b2ShapeId shape)
		{
			return static_cast<GameObject*>(b2Body_GetUserData(b2Shape_GetBody(shape)));
		}

		float ShapeAreaInSquareMeters(const ShapeDescription& shape)
		{
			const float pixelsPerMeter = PhysicsFacade::PixelsPerMeter;
			if (shape.kind == ColliderShape::Circle)
			{
				const float radius = std::max(shape.radius, MinSize * 0.5f) / pixelsPerMeter;
				return Pi * radius * radius;
			}
			return (std::max(shape.width, MinSize) / pixelsPerMeter) *
				   (std::max(shape.height, MinSize) / pixelsPerMeter);
		}

		// What the ray cast callback needs to know and what it found.
		struct RayContext
		{
				const GameObject* ignore = nullptr;
				std::uint32_t layerMask = 0;
				bool hit = false;
				float fraction = std::numeric_limits<float>::max();
				b2Vec2 point{};
				b2Vec2 normal{};
				b2ShapeId shape{};
		};

		float CollectRayHit(b2ShapeId shape, b2Pos point, b2Vec2 normal, float fraction, void* context)
		{
			RayContext& ray = *static_cast<RayContext*>(context);

			// -1 tells Box2D to skip this shape and keep looking.
			if (b2Shape_IsSensor(shape))
				return -1.0f;
			if ((b2Shape_GetFilter(shape).categoryBits & ray.layerMask) == 0)
				return -1.0f;
			const GameObject* owner = OwnerOf(shape);
			if (owner == nullptr || owner == ray.ignore)
				return -1.0f;

			if (fraction < ray.fraction)
			{
				ray.hit = true;
				ray.fraction = fraction;
				ray.point = b2Vec2{ point.x, point.y };
				ray.normal = normal;
				ray.shape = shape;
			}
			return fraction; // clip the ray here: only a closer hit is interesting now
		}

	} // namespace

	PhysicsFacade::PhysicsFacade(EventQueue& eventQueue)
		: m_eventQueue(eventQueue)
	{
		b2WorldDef worldDef = b2DefaultWorldDef();
		worldDef.gravity = b2Vec2{ 0.0f, 0.0f }; // top-down: no gravity
		m_world = b2CreateWorld(&worldDef);
	}

	PhysicsFacade::~PhysicsFacade()
	{
		b2DestroyWorld(m_world);
	}

	void PhysicsFacade::Step(float fixedDeltaTime)
	{
		MoveBodiesToTransforms();

		b2World_Step(m_world, fixedDeltaTime, 4); // 4 substeps, as Box2D recommends

		PublishEvents();
		MoveTransformsToBodies();
	}

	BodyHandle PhysicsFacade::CreateBody(const BodyDescription& description)
	{
		if (description.owner == nullptr)
			return NoBody;

		GameObject& owner = *description.owner;
		const ShapeDescription& shape = description.shape;

		b2BodyDef bodyDef = b2DefaultBodyDef();
		bodyDef.type = ToBox2D(description.type);
		bodyDef.position = ToMeters(owner.GetWorldPosition());
		bodyDef.rotation = MakeRotation(owner.GetTransform().rotation);
		bodyDef.linearVelocity = ToMeters(description.velocity);
		bodyDef.linearDamping = std::max(description.linearDamping, 0.0f);
		bodyDef.angularDamping = std::max(description.angularDamping, 0.0f);
		bodyDef.gravityScale = description.gravityScale;
		bodyDef.motionLocks.angularZ = description.freezeRotation;
		bodyDef.isBullet = description.isBullet;
		bodyDef.userData = &owner; // a contact gives a shape; this leads back to the GameObject
		const b2BodyId body = b2CreateBody(m_world, &bodyDef);

		// Mass and density: Box2D works with a density, so the mass is spread over the area of the shape.
		const float area = ShapeAreaInSquareMeters(shape);
		const float mass = description.mass > 0.0f ? description.mass : 1.0f;

		b2ShapeDef shapeDef = b2DefaultShapeDef();
		shapeDef.material.friction = std::max(shape.friction, 0.0f);
		shapeDef.material.restitution = std::max(shape.restitution, 0.0f);
		shapeDef.density = mass / area;
		shapeDef.filter.categoryBits = shape.layer;
		shapeDef.filter.maskBits = shape.collidesWith;
		shapeDef.isSensor = shape.isTrigger;
		shapeDef.enableSensorEvents = true;              // both the trigger and what enters it need this
		shapeDef.enableContactEvents = !shape.isTrigger; // without this flag Box2D sends no begin and end events
		// A level has hundreds of walls. Looking for contacts for every new static shape is slow,
		// and a moving body finds the wall by itself.
		shapeDef.invokeContactCreation = description.type != BodyType::Static;

		const b2Vec2 offset = ToMeters(shape.offset);
		b2ShapeId shapeId{};
		if (shape.kind == ColliderShape::Circle)
		{
			const b2Circle circle{ offset, std::max(shape.radius, MinSize * 0.5f) / PixelsPerMeter };
			shapeId = b2CreateCircleShape(body, &shapeDef, &circle);
		}
		else
		{
			// b2MakeOffsetBox wants the HALF width and the HALF height.
			const float halfWidth = std::max(shape.width, MinSize) * 0.5f / PixelsPerMeter;
			const float halfHeight = std::max(shape.height, MinSize) * 0.5f / PixelsPerMeter;
			const b2Polygon box = b2MakeOffsetBox(halfWidth, halfHeight, offset, b2Rot_identity);
			shapeId = b2CreatePolygonShape(body, &shapeDef, &box);
		}

		BodyRecord record;
		record.body = body;
		record.shape = shapeId;
		record.owner = &owner;
		record.type = description.type;
		record.shapeArea = area;
		record.lastPosition = owner.GetWorldPosition();
		record.lastRotation = owner.GetTransform().rotation;

		const BodyHandle handle = m_nextHandle++;
		m_bodies.emplace(handle, record);
		return handle;
	}

	void PhysicsFacade::DestroyBody(BodyHandle body)
	{
		const auto found = m_bodies.find(body);
		if (found == m_bodies.end())
			return;

		b2DestroyBody(found->second.body);
		m_bodies.erase(found);
	}

	void PhysicsFacade::SetVelocity(BodyHandle body, Point velocity)
	{
		const auto found = m_bodies.find(body);
		if (found != m_bodies.end())
			b2Body_SetLinearVelocity(found->second.body, ToMeters(velocity));
	}

	Point PhysicsFacade::GetVelocity(BodyHandle body) const
	{
		const auto found = m_bodies.find(body);
		if (found == m_bodies.end())
			return Point{};
		return ToPixels(b2Body_GetLinearVelocity(found->second.body));
	}

	void PhysicsFacade::SetMass(BodyHandle body, float mass)
	{
		const auto found = m_bodies.find(body);
		if (found == m_bodies.end() || mass <= 0.0f)
			return;
		b2Shape_SetDensity(found->second.shape, mass / found->second.shapeArea, true);
	}

	void PhysicsFacade::SetBodyType(BodyHandle body, BodyType type)
	{
		const auto found = m_bodies.find(body);
		if (found == m_bodies.end())
			return;
		found->second.type = type;
		b2Body_SetType(found->second.body, ToBox2D(type));
	}

	void PhysicsFacade::ApplyImpulse(BodyHandle body, Point impulse)
	{
		const auto found = m_bodies.find(body);
		if (found != m_bodies.end())
			b2Body_ApplyLinearImpulseToCenter(found->second.body, ToMeters(impulse), true);
	}

	void PhysicsFacade::SetGravity(Point gravity)
	{
		b2World_SetGravity(m_world, ToMeters(gravity));
	}

	bool PhysicsFacade::Raycast(Point origin, Point direction, float maxDistance, std::uint32_t layerMask,
		const GameObject* ignore, RaycastResult& result) const
	{
		const float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
		if (length <= 0.0f || maxDistance <= 0.0f)
			return false;

		const Point translation{ direction.x / length * maxDistance, direction.y / length * maxDistance };

		// Every shape has a category and a mask. A query also has them; with all bits set the query only
		// looks at the layerMask that the callback checks.
		b2QueryFilter filter = b2DefaultQueryFilter();
		filter.categoryBits = std::numeric_limits<std::uint64_t>::max();
		filter.maskBits = std::numeric_limits<std::uint64_t>::max();

		RayContext ray;
		ray.ignore = ignore;
		ray.layerMask = layerMask;
		b2World_CastRay(m_world, ToMeters(origin), ToMeters(translation), filter, CollectRayHit, &ray);

		if (!ray.hit)
			return false;

		result.object = OwnerOf(ray.shape);
		result.point = ToPixels(ray.point);
		result.normal = Point{ ray.normal.x, ray.normal.y };
		result.distance = ray.fraction * maxDistance;
		return true;
	}

	std::size_t PhysicsFacade::GetBodyCount() const
	{
		return m_bodies.size();
	}

	void PhysicsFacade::MoveBodiesToTransforms()
	{
		// Code that sets a Transform (a respawn, a teleport, the level editor) must move the body too.
		for (auto& entry : m_bodies)
		{
			BodyRecord& record = entry.second;
			const Point position = record.owner->GetWorldPosition();
			const float rotation = record.owner->GetTransform().rotation;

			const bool hasMoved = std::abs(position.x - record.lastPosition.x) > MovedPixels ||
								  std::abs(position.y - record.lastPosition.y) > MovedPixels;
			const bool hasTurned = std::abs(rotation - record.lastRotation) > MovedDegrees;
			if (!hasMoved && !hasTurned)
				continue;

			b2Body_SetTransform(record.body, ToMeters(position), MakeRotation(rotation));
			record.lastPosition = position;
			record.lastRotation = rotation;
		}
	}

	void PhysicsFacade::PublishEvents()
	{
		const b2ContactEvents contacts = b2World_GetContactEvents(m_world);
		for (int index = 0; index < contacts.beginCount; ++index)
		{
			const b2ContactBeginTouchEvent& touch = contacts.beginEvents[index];
			GameObject* first = OwnerOf(touch.shapeIdA);
			GameObject* second = OwnerOf(touch.shapeIdB);
			if (first != nullptr && second != nullptr)
				m_eventQueue.Push(std::make_unique<CollisionEvent>(first, second, CollisionEvent::Phase::Enter));
		}
		for (int index = 0; index < contacts.endCount; ++index)
		{
			const b2ContactEndTouchEvent& touch = contacts.endEvents[index];
			// A shape that was destroyed while it touched something has no GameObject any more.
			if (!b2Shape_IsValid(touch.shapeIdA) || !b2Shape_IsValid(touch.shapeIdB))
				continue;
			GameObject* first = OwnerOf(touch.shapeIdA);
			GameObject* second = OwnerOf(touch.shapeIdB);
			if (first != nullptr && second != nullptr)
				m_eventQueue.Push(std::make_unique<CollisionEvent>(first, second, CollisionEvent::Phase::Exit));
		}

		// Triggers: the sensor is object a, what overlaps it is object b.
		const b2SensorEvents sensors = b2World_GetSensorEvents(m_world);
		for (int index = 0; index < sensors.beginCount; ++index)
		{
			const b2SensorBeginTouchEvent& touch = sensors.beginEvents[index];
			if (b2Shape_IsSensor(touch.visitorShapeId)) // two triggers do not trigger each other
				continue;
			GameObject* trigger = OwnerOf(touch.sensorShapeId);
			GameObject* visitor = OwnerOf(touch.visitorShapeId);
			if (trigger != nullptr && visitor != nullptr)
				m_eventQueue.Push(
					std::make_unique<CollisionEvent>(trigger, visitor, CollisionEvent::Phase::Enter, true));
		}
		for (int index = 0; index < sensors.endCount; ++index)
		{
			const b2SensorEndTouchEvent& touch = sensors.endEvents[index];
			if (!b2Shape_IsValid(touch.sensorShapeId) || !b2Shape_IsValid(touch.visitorShapeId))
				continue;
			if (b2Shape_IsSensor(touch.visitorShapeId))
				continue;
			GameObject* trigger = OwnerOf(touch.sensorShapeId);
			GameObject* visitor = OwnerOf(touch.visitorShapeId);
			if (trigger != nullptr && visitor != nullptr)
				m_eventQueue.Push(
					std::make_unique<CollisionEvent>(trigger, visitor, CollisionEvent::Phase::Exit, true));
		}
	}

	void PhysicsFacade::MoveTransformsToBodies()
	{
		for (auto& entry : m_bodies)
		{
			BodyRecord& record = entry.second;
			if (record.type == BodyType::Static || !b2Body_IsAwake(record.body))
				continue; // nothing moved

			GameObject& owner = *record.owner;
			const Point world = ToPixels(b2Body_GetPosition(record.body));

			// The Transform is relative to the parent. Position only, like GameObject::GetWorldPosition.
			const GameObject* parent = owner.GetParent();
			owner.GetTransform().position = parent != nullptr ? world - parent->GetWorldPosition() : world;

			const float angle = RotationToDegrees(b2Body_GetRotation(record.body));
			const float turn = WrapDegrees(angle - record.lastRotation);
			if (std::abs(turn) > 0.0001f)
				owner.GetTransform().rotation = record.lastRotation + turn;

			record.lastPosition = owner.GetWorldPosition();
			record.lastRotation = owner.GetTransform().rotation;
		}
	}

} // namespace engine
