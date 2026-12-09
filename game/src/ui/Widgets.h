#pragma once

#include <string>

#include <engine/ui/Button.h>
#include <engine/ui/Image.h>
#include <engine/world/Scene.h>

// Unfinished save and load. Set this to true to show those buttons again.
// Leave their positions alone, so the menu keeps the empty gap.
inline constexpr bool ShowSaveLoadButtons = false;

// Screen-space widgets. offsetX and offsetY are the center of the widget relative to the
// window center, so the group stays in the middle when the window changes size.
inline engine::Button* MakeButton(engine::Scene& scene, const std::string& name, const std::string& texture,
	int sourceWidth, int sourceHeight, float offsetX, float offsetY, float width, float height)
{
	auto* button = scene.CreateGameObject<engine::Button>(name);
	button->texturePath = texture;
	button->sourceRect = { 0, 0, sourceWidth, sourceHeight };
	button->width = width;
	button->height = height;
	button->anchor = engine::UIAnchor::Center;
	button->normalColor = { 1.0f, 1.0f, 1.0f, 1.0f };
	button->hoverColor = { 1.0f, 1.0f, 0.82f, 1.0f };
	button->textColor = { 0.97f, 1.0f, 0.92f, 1.0f };
	button->GetTransform().position = { offsetX - width * 0.5f, offsetY - height * 0.5f };
	return button;
}

inline engine::Image* MakePanel(engine::Scene& scene, const std::string& texture, int sourceWidth, int sourceHeight,
	float offsetX, float offsetY, float scale)
{
	auto* image = scene.CreateGameObject<engine::Image>("Panel");
	image->texturePath = texture;
	image->sourceRect = { 0, 0, sourceWidth, sourceHeight };
	image->textureSize = { static_cast<float>(sourceWidth), static_cast<float>(sourceHeight) };
	image->width = static_cast<float>(sourceWidth) * scale;
	image->height = static_cast<float>(sourceHeight) * scale;
	image->anchor = engine::UIAnchor::Center;
	image->GetTransform().position = { offsetX - image->width * 0.5f, offsetY - image->height * 0.5f };
	return image;
}
