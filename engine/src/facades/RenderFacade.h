// Copyright (c) 2026 Team F
#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>

#include <SFML/Graphics.hpp>

#include "facades/IRenderFacade.h"

namespace engine
{

class RenderFacade : public IRenderFacade
{
public:
	RenderFacade(unsigned width, unsigned height, const std::string& title);

	void BeginFrame(const Color& background) override;
	void SetCamera(Point center, float rotation, float zoom, float aspect_width, float aspect_height) override;
	void DrawSprite(const std::string& texture_path, Point position, float rotation, Point scale, const Color& tint) override;
	void EndFrame() override;
	bool IsOpen() const override;

	sf::RenderWindow& GetWindow();

private:
	const sf::Texture* GetTexture(const std::string& path);
	static sf::Color ToSfml(const Color& color);

	sf::RenderWindow window_;
	std::unordered_map<std::string, sf::Texture> textures_;
	std::unordered_set<std::string> failed_textures_;
};

}
