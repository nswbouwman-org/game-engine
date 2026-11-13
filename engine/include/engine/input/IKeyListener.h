#pragma once

#include "engine/input/KeyCode.h"

namespace engine
{

	// Implementeer dit om een bericht te krijgen bij een toetsaanslag (US03 Medium).
	// TODO(US03): aanmelden bij de InputFacade.
	class IKeyListener
	{
		public:
			virtual ~IKeyListener() = default;
			virtual void OnKeyPressed(KeyCode key) = 0;
			virtual void OnKeyReleased(KeyCode key) = 0;
	};

} // namespace engine
