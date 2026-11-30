#pragma once

#include <string>

#include "engine/events/Event.h"

namespace engine
{

	class GameObject;

	// Fired by Animator when a clip reaches a frame that has a named event (US09).
	class AnimationEvent : public Event
	{
		public:
			AnimationEvent(GameObject* eventSource, std::string eventName, int eventFrame)
				: source(eventSource)
				, name(std::move(eventName))
				, frame(eventFrame)
			{
			}

			EventType GetType() const override { return EventType::AnimationFrame; }

			GameObject* source = nullptr;
			std::string name;
			int frame = 0;
	};

} // namespace engine
