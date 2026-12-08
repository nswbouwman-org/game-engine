#pragma once

// The grass field is 48 by 30 tiles of 64 pixels. The camera stays inside that field, and the
// player stops at the bush and rock border that sits just inside the edge.
namespace LevelBounds
{

	constexpr float Tile = 64.0f;
	constexpr int TilesX = 48;
	constexpr int TilesY = 30;
	constexpr float MapWidth = TilesX * Tile;
	constexpr float MapHeight = TilesY * Tile;
	constexpr float Zoom = 1.15f;
	constexpr float ViewHalfX = 1280.0f / (2.0f * Zoom);
	constexpr float ViewHalfY = 720.0f / (2.0f * Zoom);
	constexpr float MinX = 200.0f;
	constexpr float MaxX = MapWidth - 200.0f;
	constexpr float MinY = 180.0f;
	constexpr float MaxY = MapHeight - 180.0f;

} // namespace LevelBounds
