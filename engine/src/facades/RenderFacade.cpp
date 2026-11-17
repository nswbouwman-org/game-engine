#include "facades/RenderFacade.h"

#include <algorithm>
#include <cstdint>

#include "engine/core/Logger.h"

namespace engine
{

	RenderFacade::RenderFacade(unsigned width, unsigned height, const std::string& title)
		: m_window(sf::VideoMode({ width, height }), title)
	{
		m_window.setVerticalSyncEnabled(true);
	}

	void RenderFacade::BeginFrame(Color clearColor)
	{
		m_window.clear(ToSfml(clearColor));
	}

	void RenderFacade::EndFrame()
	{
		m_window.display();
	}

	bool RenderFacade::IsOpen() const
	{
		return m_window.isOpen();
	}

	void RenderFacade::SetWorldView(Point center, float zoom)
	{
		const float safeZoom = zoom > 0.0f ? zoom : 1.0f;
		const sf::Vector2f size = sf::Vector2f(m_window.getSize()) / safeZoom;
		m_window.setView(sf::View({ center.x, center.y }, size));
	}

	void RenderFacade::SetScreenView()
	{
		// TODO(US08 Medium): view aanpassen als het venster van grootte verandert.
		m_window.setView(m_window.getDefaultView());
	}

	void RenderFacade::DrawSprite(
		const std::string& texturePath, Point position, float rotation, Point scale, Color tint)
	{
		const sf::Texture* texture = GetTexture(texturePath);
		if (texture == nullptr)
			return;

		sf::Sprite sprite(*texture);                               // SFML 3: een sprite heeft altijd een texture
		sprite.setOrigin(sf::Vector2f(texture->getSize()) / 2.0f); // draaien om het midden
		sprite.setPosition({ position.x, position.y });
		sprite.setRotation(sf::degrees(rotation));
		sprite.setScale({ scale.x, scale.y });
		sprite.setColor(ToSfml(tint));
		m_window.draw(sprite);
	}

	void RenderFacade::DrawText(
		const std::string& text, const std::string& fontPath, unsigned size, Point position, Color color)
	{
		const sf::Font* font = GetFont(fontPath);
		if (font == nullptr)
			return;

		sf::Text drawable(*font, text, size);
		drawable.setPosition({ position.x, position.y });
		drawable.setFillColor(ToSfml(color));
		m_window.draw(drawable);
	}

	sf::RenderWindow& RenderFacade::GetWindow()
	{
		return m_window;
	}

	const sf::Texture* RenderFacade::GetTexture(const std::string& path)
	{
		// Een texture wordt één keer geladen en daarna uit de cache gehaald.
		if (auto found = m_textures.find(path); found != m_textures.end())
			return &found->second;

		if (m_missingTextures.contains(path))
			return nullptr;

		sf::Texture texture;
		if (!texture.loadFromFile(path))
		{
			Logger::LogError("Texture niet gevonden: " + path);
			m_missingTextures.insert(path);
			return nullptr;
		}

		auto inserted = m_textures.emplace(path, std::move(texture));
		return &inserted.first->second;
	}

	const sf::Font* RenderFacade::GetFont(const std::string& path)
	{
		if (auto found = m_fonts.find(path); found != m_fonts.end())
			return &found->second;

		if (m_missingFonts.contains(path))
			return nullptr;

		sf::Font font;
		if (!font.openFromFile(path))
		{
			Logger::LogError("Font niet gevonden: " + path);
			m_missingFonts.insert(path);
			return nullptr;
		}

		auto inserted = m_fonts.emplace(path, std::move(font));
		return &inserted.first->second;
	}

	sf::Color RenderFacade::ToSfml(Color color)
	{
		const auto toByte = [](float value)
		{
			return static_cast<std::uint8_t>(std::clamp(value, 0.0f, 1.0f) * 255.0f);
		};
		return sf::Color(toByte(color.r), toByte(color.g), toByte(color.b), toByte(color.a));
	}

} // namespace engine
