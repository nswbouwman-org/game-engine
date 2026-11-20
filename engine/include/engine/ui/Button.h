#pragma once

#include <functional>

#include "engine/ui/Text.h"

namespace engine
{

	class Button : public Text
	{
		public:
			bool interactable = true;
			std::function<void()> onClick;

			// TODO(US08 Medium): handle hover and click via Input.
	};

} // namespace engine