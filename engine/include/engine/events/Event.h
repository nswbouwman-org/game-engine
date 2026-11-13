#pragma once

namespace engine
{

	// Alle soorten events. Een nieuw soort event? Voeg hier een waarde toe
	// en maak een klasse die van Event erft (zie CollisionEvent).
	enum class EventType
	{
		Collision,
	};

	class Event
	{
		public:
			virtual ~Event() = default;
			virtual EventType GetType() const = 0;
	};

} // namespace engine
