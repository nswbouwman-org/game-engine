// Copyright (c) 2026 Team F
#include "facades/RenderFacade.h"

#include <algorithm>
#include <cstdint>

#include "engine/core/Logger.h"

namespace engine
{
namespace
{

constexpr sf::Color kMagenta(255, 0, 255);

}

RenderFacade::RenderFacade(unsigned width, unsigned height, const std::string& title)
	: window_(sf::VideoMode({ width, height }), title)
{
	window_.setVerticalSyncEnabled(true);
}

void RenderFacade::BeginFrame(const Color& background)
{
	window_.clear(ToSfml(background));
}

void RenderFacade::SetCamera(Point center, float rotation, float zoom, float aspect_width, float aspect_height)
{
	const float safe_zoom = zoom <= 0.f ? 1.f : zoom;
	sf::View view = window_.getDefaultView();
	view.setCenter({ center.x, center.y });
	view.setSize({ aspect_width / safe_zoom, aspect_height / safe_zoom });
	view.setRotation(sf::degrees(rotation));
	window_.setView(view);
}

void RenderFacade::DrawSprite(const std::string& texture_path, Point position, float rotation, Point scale, const Color& tint)
{
	const sf::Texture* texture = GetTexture(texture_path);
	if (texture == nullptr)
		return;

	sf::Sprite sprite(*texture);
	const sf::Vector2u size = texture->getSize();
	sprite.setOrigin({ static_cast<float>(size.x) * 0.5f, static_cast<float>(size.y) * 0.5f });
	sprite.setPosition({ position.x, position.y });
	sprite.setRotation(sf::degrees(rotation));
	sprite.setScale({ scale.x, scale.y });
	sprite.setColor(ToSfml(tint));
	window_.draw(sprite);
}

void RenderFacade::EndFrame()
{
	window_.display();
}

bool RenderFacade::IsOpen() const
{
	return window_.isOpen();
}

sf::RenderWindow& RenderFacade::GetWindow()
{
	return window_;
}

const sf::Texture* RenderFacade::GetTexture(const std::string& path)
{
	if (const auto found = textures_.find(path); found != textures_.end())
		return &found->second;
	if (failed_textures_.contains(path))
		return nullptr;

	sf::Image image;
	if (!image.loadFromFile(path))
	{
		Logger::LogError("Texture not found: " + path);
		failed_textures_.insert(path);
		return nullptr;
	}

	const sf::Vector2u size = image.getSize();
	for (unsigned y = 0; y < size.y; ++y)
	{
		for (unsigned x = 0; x < size.x; ++x)
		{
			if (image.getPixel({ x, y }) == kMagenta)
				image.setPixel({ x, y }, sf::Color(0, 0, 0, 0));
		}
	}

	sf::Texture texture;
	if (!texture.loadFromImage(image))
	{
		Logger::LogError("Texture could not be created: " + path);
		failed_textures_.insert(path);
		return nullptr;
	}

	const auto inserted = textures_.emplace(path, std::move(texture));
	return &inserted.first->second;
}

sf::Color RenderFacade::ToSfml(const Color& color)
{
	const auto channel = [](float value) -> std::uint8_t
	{
		const float clamped = std::clamp(value, 0.f, 1.f);
		return static_cast<std::uint8_t>(clamped * 255.f);
	};
	return sf::Color(channel(color.r), channel(color.g), channel(color.b), channel(color.a));
}

}
