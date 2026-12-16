#pragma once

#include <unordered_map>

#include <box2d/box2d.h>

#include "facades/IPhysicsFacade.h"

namespace engine
{

	class EventQueue;

	// Physics with Box2D 3. Box2D uses meters; the engine uses pixels.
	// Only this class converts between them (1 meter = 32 pixels).
	//
	// - A body is created from a Rigidbody (or a lone Collider) and gets the GameObject as user data,
	//   so a contact can be traced back to the two objects that touch.
	// - Step also moves a body to the Transform when the Transform was changed from code, and writes the result of the
	//   simulation back to the Transform.
	class PhysicsFacade : public IPhysicsFacade
	{
		public:
			static constexpr float PixelsPerMeter = 32.0f;

			explicit PhysicsFacade(EventQueue& eventQueue);
			~PhysicsFacade() override;

			PhysicsFacade(const PhysicsFacade&) = delete;
			PhysicsFacade& operator=(const PhysicsFacade&) = delete;

			void Step(float fixedDeltaTime) override;

			BodyHandle CreateBody(const BodyDescription& description) override;
			void DestroyBody(BodyHandle body) override;

			void SetVelocity(BodyHandle body, Point velocity) override;
			Point GetVelocity(BodyHandle body) const override;
			void SetMass(BodyHandle body, float mass) override;
			void SetBodyType(BodyHandle body, BodyType type) override;
			void ApplyImpulse(BodyHandle body, Point impulse) override;

			void SetGravity(Point gravity) override;

			bool Raycast(Point origin, Point direction, float maxDistance, std::uint32_t layerMask,
				const GameObject* ignore, RaycastResult& result) const override;

			std::size_t GetBodyCount() const override;

		private:
			struct BodyRecord
			{
					b2BodyId body{};
					b2ShapeId shape{};
					GameObject* owner = nullptr;
					BodyType type = BodyType::Dynamic;
					float shapeArea = 1.0f; // square meters, to turn a mass into a density
					Point lastPosition;     // where the Transform was after the previous step, in world pixels
					float lastRotation = 0.0f;
			};

			void MoveBodiesToTransforms();
			void PublishEvents();
			void MoveTransformsToBodies();

			EventQueue& m_eventQueue; // CollisionEvents are queued here (US14)
			b2WorldId m_world{};
			std::unordered_map<BodyHandle, BodyRecord> m_bodies;
			BodyHandle m_nextHandle = 1;
	};

} // namespace engine
