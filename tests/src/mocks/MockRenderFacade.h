#pragma once

#include <string>
#include <vector>

#include "engine/core/Color.h"
#include "engine/core/IntRect.h"
#include "engine/core/Point.h"
#include "facades/IRenderFacade.h"

namespace test
{

	struct DrawnRect
	{
			engine::Point position;
			engine::Point size;
			engine::Color color;
	};

	// Minimal fake renderer for unit tests: no SFML, records draw calls.
	class MockRenderFacade : public engine::IRenderFacade
	{
		public:
			engine::Point windowSize{ 1280.0f, 720.0f };
			std::vector<DrawnRect> rects;
			std::vector<std::string> texts;
			std::vector<std::string> sprites;
			int lineCount = 0;

			void BeginFrame(engine::Color /*clearColor*/) override {}
			void EndFrame() override {}
			bool IsOpen() const override { return true; }
			void SetWorldView(engine::Point /*center*/, float /*zoom*/) override {}
			void SetScreenView() override {}

			engine::Point GetWindowSize() const override { return windowSize; }

			void DrawSprite(const std::string& texturePath, engine::Point /*position*/, float /*rotation*/,
				engine::Point /*scale*/, engine::Color /*tint*/, engine::IntRect /*sourceRect*/) override
			{
				sprites.push_back(texturePath);
			}

			void DrawText(const std::string& text, const std::string& /*fontPath*/, unsigned /*size*/,
				engine::Point /*position*/, engine::Color /*color*/) override
			{
				texts.push_back(text);
			}

			float MeasureTextWidth(const std::string& text, const std::string& /*fontPath*/, unsigned /*size*/) override
			{
				return static_cast<float>(text.size()) * 10.0f;
			}

			void DrawRect(engine::Point position, engine::Point size, engine::Color color) override
			{
				rects.push_back({ position, size, color });
			}

			void DrawLine(engine::Point /*from*/, engine::Point /*to*/, engine::Color /*color*/) override
			{
				++lineCount;
			}
	};

} // namespace test
