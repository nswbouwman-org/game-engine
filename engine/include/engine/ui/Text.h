#pragma once

#include <string>

#include "engine/core/Color.h"
#include "engine/ui/UIObject.h"

namespace engine
{

	class Text : public UIObject
	{
		public:
			std::string text;
			std::string fontPath = "assets/fonts/default.ttf";
			unsigned size = 24;
			Color color{ 1.0f, 1.0f, 1.0f, 1.0f };

		protected:
			void RenderSelf() override; // TODO(US08): tekenen via IRenderFacade (DrawText toevoegen)
	};

} // namespace engine
