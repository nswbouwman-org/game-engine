#pragma once

namespace engine
{

	// All event kinds. Adding a new kind? Add a value here
	// and create a class that inherits from Event (see CollisionEvent).
	enum class EventType
	{
		Collision,
		AnimationFrame,
	};

	class Event
	{
		public:
			virtual ~Event() = default;
			virtual EventType GetType() const = 0;
	};

} // namespace engine
