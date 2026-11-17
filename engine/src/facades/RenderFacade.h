#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>

#include <SFML/Graphics.hpp> // mag: dit bestand staat in engine/src

#include "facades/IRenderFacade.h"

namespace engine
{

	// Tekent met SFML. Eigenaar van het venster en van de texture-cache.
	class RenderFacade : public IRenderFacade
	{
		public:
			RenderFacade(unsigned width, unsigned height, const std::string& title);

			void BeginFrame(Color clearColor) override;
			void EndFrame() override;
			bool IsOpen() const override;

			void SetWorldView(Point center, float zoom) override;
			void SetScreenView() override;

			void DrawSprite(
				const std::string& texturePath, Point position, float rotation, Point scale, Color tint) override;

			// Alleen voor InputFacade: die leest de events van dit venster.
			sf::RenderWindow& GetWindow();

		private:
			const sf::Texture* GetTexture(const std::string& path);
			static sf::Color ToSfml(Color color);

			sf::RenderWindow m_window;
			std::unordered_map<std::string, sf::Texture> m_textures;
			std::unordered_set<std::string> m_missingTextures; // om de fout maar één keer te melden
	};

} // namespace engine
