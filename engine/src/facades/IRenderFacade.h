#pragma once

#include <string>

#include "engine/core/Color.h"
#include "engine/core/Point.h"

namespace engine
{

	// Everything the engine needs to draw. No SFML types here so components do not
	// depend on SFML (Dependency Inversion).
	class IRenderFacade
	{
		public:
			virtual ~IRenderFacade() = default;

			virtual void BeginFrame(Color clearColor) = 0;
			virtual void EndFrame() = 0;
			virtual bool IsOpen() const = 0;

			// Draw the world from the camera, or draw UI in screen pixels (US08).
			virtual void SetWorldView(Point center, float zoom) = 0;
			virtual void SetScreenView() = 0;

			virtual void DrawSprite(
				const std::string& texturePath, Point position, float rotation, Point scale, Color tint) = 0;

			// Position is the top-left corner of the text.
			virtual void DrawText(
				const std::string& text, const std::string& fontPath, unsigned size, Point position, Color color) = 0;

			// TODO(US13/US14): DrawLine and DrawRect for DebugDraw.
	};

} // namespace engine