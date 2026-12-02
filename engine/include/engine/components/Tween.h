#pragma once

#include "engine/components/Component.h"

namespace engine
{

	// Tweened animation: changes position, rotation or scale from a start value
	// to an end value over a given time (US10).
	class Tween : public Component
	{
		public:
			// TODO(US10): MoveTo / RotateTo / ScaleTo with duration and easing (linear, ease-in-out).
			// TODO(US10 Medium): in sequence, parallel, delay, repeat, callback on completion.
			void OnUpdate(float deltaTime) override;
	};

} // namespace engine