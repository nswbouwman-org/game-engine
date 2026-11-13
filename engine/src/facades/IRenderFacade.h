// Copyright (c) 2026 Team F
#pragma once

#include <string>

#include "engine/core/Color.h"
#include "engine/core/Point.h"

namespace engine
{

/**
 * Drawing operations the engine needs. No library types cross this header.
 */
class IRenderFacade
{
public:
	virtual ~IRenderFacade() = default;

	virtual void BeginFrame(const Color& background) = 0;
	virtual void SetCamera(Point center, float rotation, float zoom, float aspect_width, float aspect_height) = 0;
	virtual void DrawSprite(const std::string& texture_path, Point position, float rotation, Point scale, const Color& tint) = 0;
	virtual void EndFrame() = 0;
	virtual bool IsOpen() const = 0;
};

}
