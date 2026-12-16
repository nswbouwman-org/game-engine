#include "facades/RenderFacade.h"

#include "facades/LogicalScreen.h"

#include <algorithm>
#include <cstdint>
#include <string>

#include "engine/core/Logger.h"

namespace engine
{

	RenderFacade::RenderFacade(unsigned width, unsigned height, const std::string& title)
		: m_window((WindowIcon::PrepareProcess(), sf::VideoMode({ width, height })), title)
	{
		m_window.setVerticalSyncEnabled(true);
		WindowIcon::PublishTaskbar(m_window.getNativeHandle());
	}

	void RenderFacade::SetIcon(const std::string& path)
	{
#ifdef _WIN32
		m_windowIcon.Apply(m_window.getNativeHandle(), path);
#else
		if (path.empty())
			return;

		sf::Image icon;
		if (!icon.loadFromFile(path))
		{
			Logger::LogWarning("Window icon not found: " + path);
			return;
		}

		m_window.setIcon(icon);
#endif
	}

	void RenderFacade::BeginFrame(Color clearColor)
	{
		// Black outside the 16:9 picture. The logical screen is then filled with the scene color.
		m_window.clear(sf::Color::Black);
		SetScreenView();
		DrawRect({ 0.0f, 0.0f }, { LogicalWidth, LogicalHeight }, clearColor);
	}

	void RenderFacade::EndFrame()
	{
		m_window.display();
	}

	bool RenderFacade::IsOpen() const
	{
		return m_window.isOpen();
	}

	sf::FloatRect RenderFacade::LogicalViewportRect() const
	{
		const sf::Vector2u window = m_window.getSize();
		float x = 0.0f;
		float y = 0.0f;
		float width = 1.0f;
		float height = 1.0f;
		LogicalViewport(static_cast<float>(window.x), static_cast<float>(window.y), x, y, width, height);
		return sf::FloatRect({ x, y }, { width, height });
	}

	void RenderFacade::SetWorldView(Point center, float zoom)
	{
		const float safeZoom = zoom > 0.0f ? zoom : 1.0f;
		const sf::Vector2f size{ LogicalWidth / safeZoom, LogicalHeight / safeZoom };
		sf::View view({ center.x, center.y }, size);
		view.setViewport(LogicalViewportRect());
		m_window.setView(view);
	}

	void RenderFacade::SetScreenView()
	{
		sf::View view(sf::FloatRect({ 0.0f, 0.0f }, { LogicalWidth, LogicalHeight }));
		view.setViewport(LogicalViewportRect());
		m_window.setView(view);
	}

	Point RenderFacade::GetWindowSize() const
	{
		return { LogicalWidth, LogicalHeight };
	}

	void RenderFacade::DrawSprite(const std::string& texturePath, Point position, float rotation, Point scale,
		Color tint, IntRect sourceRect)
	{
		const sf::Texture* texture = GetTexture(texturePath);
		if (texture == nullptr)
			return;

		sf::Sprite sprite(*texture); // SFML 3: a sprite always has a texture

		sf::Vector2f originSize = sf::Vector2f(texture->getSize());
		if (!sourceRect.IsEmpty())
		{
			const sf::IntRect rect({ sourceRect.x, sourceRect.y }, { sourceRect.width, sourceRect.height });
			sprite.setTextureRect(rect);
			originSize = { static_cast<float>(sourceRect.width), static_cast<float>(sourceRect.height) };
		}

		sprite.setOrigin(originSize / 2.0f); // rotate about the center of the drawn region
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

	float RenderFacade::MeasureTextWidth(const std::string& text, const std::string& fontPath, unsigned size)
	{
		const sf::Font* font = GetFont(fontPath);
		if (font == nullptr)
			return 0.0f;

		const sf::Text drawable(*font, text, size);
		return drawable.getLocalBounds().size.x;
	}

	void RenderFacade::DrawRect(Point position, Point size, Color color)
	{
		sf::RectangleShape rect({ size.x, size.y });
		rect.setPosition({ position.x, position.y });
		rect.setFillColor(ToSfml(color));
		m_window.draw(rect);
	}

	void RenderFacade::DrawLine(Point from, Point to, Color color)
	{
		const sf::Vertex line[] = { { { from.x, from.y }, ToSfml(color) }, { { to.x, to.y }, ToSfml(color) } };
		m_window.draw(line, 2, sf::PrimitiveType::Lines);
	}

	sf::RenderWindow& RenderFacade::GetWindow()
	{
		return m_window;
	}

	namespace
	{

		// BMP has no alpha channel. The placeholder sprites use pure magenta as the empty backdrop.
		void MakeMagentaTransparent(sf::Image& image)
		{
			const sf::Vector2u size = image.getSize();
			for (unsigned y = 0; y < size.y; ++y)
			{
				for (unsigned x = 0; x < size.x; ++x)
				{
					const sf::Vector2u coords{ x, y };
					sf::Color color = image.getPixel(coords);
					if (color.r == 255 && color.g == 0 && color.b == 255)
					{
						color.a = 0;
						image.setPixel(coords, color);
					}
				}
			}
		}

	} // namespace

	const sf::Texture* RenderFacade::GetTexture(const std::string& path)
	{
		// Each texture is loaded once, then served from the cache.
		if (auto found = m_textures.find(path); found != m_textures.end())
			return &found->second;

		if (m_missingTextures.contains(path))
			return nullptr;

		sf::Image image;
		if (!image.loadFromFile(path))
		{
			Logger::LogError("Texture not found: " + path);
			m_missingTextures.insert(path);
			return nullptr;
		}

		MakeMagentaTransparent(image);

		sf::Texture texture;
		if (!texture.loadFromImage(image))
		{
			Logger::LogError("Texture could not be created: " + path);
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
			Logger::LogError("Font not found: " + path);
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