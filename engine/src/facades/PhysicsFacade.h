#pragma once

#include <box2d/box2d.h> // mag: dit bestand staat in engine/src

#include "facades/IPhysicsFacade.h"

namespace engine
{

	class EventQueue;

	// Physics met Box2D 3. Box2D werkt in meters, de engine in pixels.
	// Alleen deze klasse rekent dat om (1 meter = 32 pixels).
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
			EventQueue& m_eventQueue; // hier komen de CollisionEvents op (US14)
			b2WorldId m_world{};
	};

} // namespace engine
