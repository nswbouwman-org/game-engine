#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include <SFML/Graphics.hpp>

#include "facades/IRenderFacade.h"

namespace engine
{

	// Renders with SFML. Owns the window and the texture cache.
	class RenderFacade : public IRenderFacade
	{
		public:
			RenderFacade(unsigned width, unsigned height, const std::string& title);
			~RenderFacade();

			// Loads a window icon from an image file. A missing file is logged and ignored.
			void SetIcon(const std::string& path);

			void BeginFrame(Color clearColor) override;
			void EndFrame() override;
			bool IsOpen() const override;

			void SetWorldView(Point center, float zoom) override;
			void SetScreenView() override;

			Point GetWindowSize() const override;

			void DrawSprite(const std::string& texturePath, Point position, float rotation, Point scale, Color tint,
				IntRect sourceRect) override;

			void DrawText(const std::string& text, const std::string& fontPath, unsigned size, Point position,
				Color color) override;

			float MeasureTextWidth(const std::string& text, const std::string& fontPath, unsigned size) override;

			void DrawRect(Point position, Point size, Color color) override;

			// For InputFacade only: it reads events from this window.
			sf::RenderWindow& GetWindow();

		private:
			const sf::Texture* GetTexture(const std::string& path);
			const sf::Font* GetFont(const std::string& path);
			static sf::Color ToSfml(Color color);

			void DestroyWindowIcons();

			sf::RenderWindow m_window;
			// Kept alive for the window. Windows does not copy the icon we hand it.
			std::uintptr_t m_bigIcon = 0;
			std::uintptr_t m_smallIcon = 0;
			std::unordered_map<std::string, sf::Texture> m_textures;
			std::unordered_set<std::string> m_missingTextures; // log each missing texture only once
			std::unordered_map<std::string, sf::Font> m_fonts;
			std::unordered_set<std::string> m_missingFonts;
	};

} // namespace engine