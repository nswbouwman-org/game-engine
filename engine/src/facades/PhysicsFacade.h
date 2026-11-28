#pragma once

#include <box2d/box2d.h> // allowed: this file lives in engine/src

#include "facades/IPhysicsFacade.h"

namespace engine
{

	class EventQueue;

	// Physics with Box2D 3. Box2D uses meters; the engine uses pixels.
	// Only this class converts between them (1 meter = 32 pixels).
	class PhysicsFacade : public IPhysicsFacade
	{
		public:
			static constexpr float PixelsPerMeter = 32.0f;

			explicit PhysicsFacade(EventQueue& eventQueue);
			~PhysicsFacade() override;

			PhysicsFacade(const PhysicsFacade&) = delete;
			PhysicsFacade& operator=(const PhysicsFacade&) = delete;

			void Step(float fixedDeltaTime) override;

		private:
			EventQueue& m_eventQueue; // CollisionEvents are queued here (US14)
			b2WorldId m_world{};
	};

} // namespace engine