#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <vector>

#include "facades/IPhysicsFacade.h"

namespace test
{

	// Fake physics for unit tests of the components: no Box2D. It remembers what the components asked for.
	class MockPhysicsFacade : public engine::IPhysicsFacade
	{
		public:
			struct Body
			{
					engine::BodyDescription description;
					engine::Point velocity;
					float mass = 1.0f;
					engine::BodyType type = engine::BodyType::Dynamic;
					engine::Point impulse; // the sum of all impulses
					bool isAlive = true;
			};

			std::map<engine::BodyHandle, Body> bodies;
			int stepCount = 0;
			float lastStepTime = 0.0f;
			engine::Point gravity;
			bool raycastResult = false;
			engine::RaycastResult raycastToReturn;
			// What the last Raycast call was asked.
			engine::Point lastRayOrigin;
			engine::Point lastRayDirection;
			float lastRayDistance = 0.0f;
			std::uint32_t lastRayMask = 0;
			const engine::GameObject* lastRayIgnore = nullptr;
			int destroyCount = 0;

			void Step(float fixedDeltaTime) override
			{
				++stepCount;
				lastStepTime = fixedDeltaTime;
			}

			engine::BodyHandle CreateBody(const engine::BodyDescription& description) override
			{
				const engine::BodyHandle handle = m_next++;
				Body body;
				body.description = description;
				body.velocity = description.velocity;
				body.mass = description.mass;
				body.type = description.type;
				bodies[handle] = body;
				return handle;
			}

			void DestroyBody(engine::BodyHandle body) override
			{
				const auto found = bodies.find(body);
				if (found == bodies.end() || !found->second.isAlive)
					return;
				found->second.isAlive = false;
				++destroyCount;
			}

			void SetVelocity(engine::BodyHandle body, engine::Point velocity) override
			{
				bodies[body].velocity = velocity;
			}
			engine::Point GetVelocity(engine::BodyHandle body) const override { return bodies.at(body).velocity; }
			void SetMass(engine::BodyHandle body, float mass) override { bodies[body].mass = mass; }
			void SetBodyType(engine::BodyHandle body, engine::BodyType type) override { bodies[body].type = type; }

			void ApplyImpulse(engine::BodyHandle body, engine::Point impulse) override
			{
				bodies[body].impulse = bodies[body].impulse + impulse;
			}

			void SetGravity(engine::Point newGravity) override { gravity = newGravity; }

			bool Raycast(engine::Point origin, engine::Point direction, float maxDistance, std::uint32_t layerMask,
				const engine::GameObject* ignore, engine::RaycastResult& result) const override
			{
				// A mock may remember the call; the interface itself is const.
				auto* self = const_cast<MockPhysicsFacade*>(this);
				self->lastRayOrigin = origin;
				self->lastRayDirection = direction;
				self->lastRayDistance = maxDistance;
				self->lastRayMask = layerMask;
				self->lastRayIgnore = ignore;
				if (raycastResult)
					result = raycastToReturn;
				return raycastResult;
			}

			std::size_t GetBodyCount() const override
			{
				std::size_t count = 0;
				for (const auto& entry : bodies)
				{
					if (entry.second.isAlive)
						++count;
				}
				return count;
			}

		private:
			engine::BodyHandle m_next = 1;
	};

} // namespace test
