#pragma once

#include <string>

#include "engine/core/Color.h"
#include "engine/core/Point.h"

namespace engine
{

	// Alles wat de engine nodig heeft om te tekenen. Hier staat geen enkel SFML-type,
	// zodat componenten niet afhangen van SFML (Dependency Inversion).
	class IRenderFacade
	{
		public:
			virtual ~IRenderFacade() = default;

			virtual void BeginFrame(Color clearColor) = 0;
			virtual void EndFrame() = 0;
			virtual bool IsOpen() const = 0;

			// Wereld tekenen vanuit de camera, of UI tekenen in schermpixels (US08).
			virtual void SetWorldView(Point center, float zoom) = 0;
			virtual void SetScreenView() = 0;

			virtual void DrawSprite(
				const std::string& texturePath, Point position, float rotation, Point scale, Color tint) = 0;

			// Positie is de linkerbovenhoek van de tekst.
			virtual void DrawText(
				const std::string& text, const std::string& fontPath, unsigned size, Point position, Color color) = 0;

			// TODO(US13/US14): DrawLine en DrawRect voor DebugDraw.
	};

} // namespace engine
