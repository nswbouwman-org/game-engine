#pragma once

#include <string>
#include <vector>

#include <engine/core/Color.h>
#include <engine/ui/Image.h>
#include <engine/ui/UIObject.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>

// The sheets put V before U on the third row. There is no lowercase.
// Small is the plain Text2 set. Soft is the tan face with the grey-green shadow.
// White is the white face with the grey shadow.
// Heading is the shadowed Text1 set used on the green bars (the same colors as the LEVELS label).
// Title is the third Text2 set, the brown face with a dark shadow.
struct PixelGlyph
{
		char character;
		int x;
		int y;
		int width;
};

inline constexpr PixelGlyph SmallGlyphs[] = {
		{ 'A', 1, 1, 4 }, { 'B', 6, 1, 4 },  { 'C', 11, 1, 4 }, { 'D', 16, 1, 4 }, { 'E', 21, 1, 4 },
		{ 'F', 26, 1, 4 }, { 'G', 31, 1, 4 }, { 'H', 36, 1, 4 }, { 'I', 41, 1, 3 }, { 'J', 46, 1, 4 },
		{ 'K', 1, 7, 4 }, { 'L', 6, 7, 4 },  { 'M', 11, 7, 4 }, { 'N', 16, 7, 4 }, { 'O', 21, 7, 4 },
		{ 'P', 26, 7, 4 }, { 'Q', 31, 7, 4 }, { 'R', 36, 7, 4 }, { 'S', 41, 7, 4 }, { 'T', 46, 7, 4 },
		{ 'V', 1, 13, 4 }, { 'U', 6, 13, 4 }, { 'W', 11, 13, 4 }, { 'X', 16, 13, 4 }, { 'Y', 21, 13, 4 },
		{ 'Z', 26, 13, 4 },
		{ '1', 1, 19, 3 }, { '2', 6, 19, 4 }, { '3', 11, 19, 4 }, { '4', 16, 19, 4 }, { '5', 21, 19, 4 },
		{ '6', 26, 19, 4 }, { '7', 31, 19, 4 }, { '8', 36, 19, 4 }, { '9', 41, 19, 4 }, { '0', 46, 19, 4 },
};

inline constexpr PixelGlyph SoftGlyphs[] = {
		{ 'A', 1, 0, 4 }, { 'B', 6, 0, 4 },  { 'C', 11, 0, 4 }, { 'D', 16, 0, 4 }, { 'E', 21, 0, 4 },
		{ 'F', 26, 0, 4 }, { 'G', 31, 0, 4 }, { 'H', 36, 0, 4 }, { 'I', 41, 0, 3 }, { 'J', 46, 0, 4 },
		{ 'K', 1, 6, 4 }, { 'L', 6, 6, 4 },  { 'M', 11, 6, 4 }, { 'N', 16, 6, 4 }, { 'O', 21, 6, 4 },
		{ 'P', 26, 6, 4 }, { 'Q', 31, 6, 4 }, { 'R', 36, 6, 4 }, { 'S', 41, 6, 4 }, { 'T', 46, 6, 4 },
		{ 'V', 1, 12, 4 }, { 'U', 6, 12, 4 }, { 'W', 11, 12, 4 }, { 'X', 16, 12, 4 }, { 'Y', 21, 12, 4 },
		{ 'Z', 26, 12, 4 },
		{ '1', 1, 18, 3 }, { '2', 6, 18, 4 }, { '3', 11, 18, 4 }, { '4', 16, 18, 4 }, { '5', 21, 18, 4 },
		{ '6', 26, 18, 4 }, { '7', 31, 18, 4 }, { '8', 36, 18, 4 }, { '9', 41, 18, 4 }, { '0', 46, 18, 4 },
};

inline constexpr PixelGlyph HeadingGlyphs[] = {
		{ 'A', 1, 0, 5 }, { 'B', 8, 0, 5 }, { 'C', 15, 0, 5 }, { 'D', 22, 0, 5 }, { 'E', 29, 0, 5 },
		{ 'F', 36, 0, 5 }, { 'G', 43, 0, 5 }, { 'H', 50, 0, 5 }, { 'I', 57, 0, 5 }, { 'J', 64, 0, 5 },
		{ 'K', 1, 9, 5 }, { 'L', 8, 9, 5 }, { 'M', 15, 9, 6 }, { 'N', 22, 9, 6 }, { 'O', 29, 9, 5 },
		{ 'P', 36, 9, 5 }, { 'Q', 43, 9, 5 }, { 'R', 50, 9, 5 }, { 'S', 57, 9, 5 }, { 'T', 64, 9, 5 },
		{ 'V', 1, 18, 5 }, { 'U', 8, 18, 5 }, { 'W', 15, 18, 6 }, { 'X', 22, 18, 5 }, { 'Y', 29, 18, 5 },
		{ 'Z', 36, 18, 5 },
		{ '1', 2, 27, 3 }, { '2', 8, 27, 5 }, { '3', 15, 27, 5 }, { '4', 22, 27, 5 }, { '5', 29, 27, 5 },
		{ '6', 36, 27, 5 }, { '7', 43, 27, 5 }, { '8', 50, 27, 5 }, { '9', 57, 27, 5 }, { '0', 64, 27, 5 },
};

inline constexpr PixelGlyph TitleGlyphs[] = {
		{ 'A', 1, 0, 4 }, { 'B', 6, 0, 4 },  { 'C', 11, 0, 4 }, { 'D', 16, 0, 4 }, { 'E', 21, 0, 4 },
		{ 'F', 26, 0, 4 }, { 'G', 31, 0, 4 }, { 'H', 36, 0, 4 }, { 'I', 41, 0, 3 }, { 'J', 46, 0, 4 },
		{ 'K', 1, 6, 4 }, { 'L', 6, 6, 4 },  { 'M', 11, 6, 4 }, { 'N', 16, 6, 4 }, { 'O', 21, 6, 4 },
		{ 'P', 26, 6, 4 }, { 'Q', 31, 6, 4 }, { 'R', 36, 6, 4 }, { 'S', 41, 6, 4 }, { 'T', 46, 6, 4 },
		{ 'V', 1, 12, 4 }, { 'U', 6, 12, 4 }, { 'W', 11, 12, 4 }, { 'X', 16, 12, 4 }, { 'Y', 21, 12, 4 },
		{ 'Z', 26, 12, 4 },
		{ '1', 1, 18, 3 }, { '2', 6, 18, 4 }, { '3', 11, 18, 4 }, { '4', 16, 18, 4 }, { '5', 21, 18, 4 },
		{ '6', 26, 18, 4 }, { '7', 31, 18, 4 }, { '8', 36, 18, 4 }, { '9', 41, 18, 4 }, { '0', 46, 18, 4 },
};

enum class PixelFont
{
	Small,
	Soft,
	White,
	Heading,
	Title,
	Body
};

inline constexpr const char* SmallFontPath = "assets/sprites/ui/font_plain.png";
inline constexpr const char* SoftFontPath = "assets/sprites/ui/font_soft.png";
inline constexpr const char* WhiteFontPath = "assets/sprites/ui/font_white.png";
inline constexpr const char* HeadingFontPath = "assets/sprites/ui/font_heading.png";
inline constexpr const char* TitleFontPath = "assets/sprites/ui/font_title.png";
inline constexpr const char* BodyFontPath = "assets/sprites/ui/font_body.png";

inline char PixelUpper(char character)
{
	if (character >= 'a' && character <= 'z')
		return static_cast<char>(character - 'a' + 'A');
	return character;
}

inline const PixelGlyph* GlyphTable(PixelFont font, int& count)
{
	if (font == PixelFont::Soft || font == PixelFont::White || font == PixelFont::Body)
	{
		count = static_cast<int>(sizeof(SoftGlyphs) / sizeof(SoftGlyphs[0]));
		return SoftGlyphs;
	}
	if (font == PixelFont::Heading)
	{
		count = static_cast<int>(sizeof(HeadingGlyphs) / sizeof(HeadingGlyphs[0]));
		return HeadingGlyphs;
	}
	if (font == PixelFont::Title)
	{
		count = static_cast<int>(sizeof(TitleGlyphs) / sizeof(TitleGlyphs[0]));
		return TitleGlyphs;
	}
	count = static_cast<int>(sizeof(SmallGlyphs) / sizeof(SmallGlyphs[0]));
	return SmallGlyphs;
}

inline const PixelGlyph* FindPixelGlyph(char character, PixelFont font)
{
	int count = 0;
	const PixelGlyph* glyphs = GlyphTable(font, count);
	for (int index = 0; index < count; ++index)
	{
		if (glyphs[index].character == character)
			return &glyphs[index];
	}
	return nullptr;
}

inline int PixelFontHeight(PixelFont font)
{
	if (font == PixelFont::Heading)
		return 8;
	if (font == PixelFont::Soft || font == PixelFont::White || font == PixelFont::Title || font == PixelFont::Body)
		return 6;
	return 5;
}

inline int PixelFontAdvance(PixelFont font)
{
	return font == PixelFont::Heading ? 7 : 5;
}

inline const char* PixelFontFile(PixelFont font)
{
	if (font == PixelFont::Soft)
		return SoftFontPath;
	if (font == PixelFont::White)
		return WhiteFontPath;
	if (font == PixelFont::Heading)
		return HeadingFontPath;
	if (font == PixelFont::Title)
		return TitleFontPath;
	if (font == PixelFont::Body)
		return BodyFontPath;
	return SmallFontPath;
}

inline float PixelAdvance(char character, float scale, PixelFont font)
{
	if (character == ' ')
		return 4.0f * scale;
	if (FindPixelGlyph(character, font) == nullptr)
		return 0.0f;
	return static_cast<float>(PixelFontAdvance(font)) * scale;
}

// centerX and centerY are the middle of the line, as an offset from the anchor.
// Soft, White, Heading, and Title keep the colors baked into the sheet, so pass white for those.
// Tracked objects can be turned off later (the level pages rebuild their numbers).
inline void DrawPixelText(engine::Scene& scene, const std::string& name, const std::string& text, float centerX,
	float centerY, float scale, engine::Color tint, engine::UIAnchor anchor = engine::UIAnchor::Center,
	std::vector<engine::GameObject*>* tracked = nullptr, PixelFont font = PixelFont::Small)
{
	const int glyphHeight = PixelFontHeight(font);
	const char* fontPath = PixelFontFile(font);

	float width = 0.0f;
	for (char raw : text)
		width += PixelAdvance(PixelUpper(raw), scale, font);

	float cursor = centerX - width * 0.5f;
	int index = 0;
	for (char raw : text)
	{
		const char character = PixelUpper(raw);
		const float advance = PixelAdvance(character, scale, font);
		const PixelGlyph* glyph = character == ' ' ? nullptr : FindPixelGlyph(character, font);
		if (glyph != nullptr)
		{
			auto* image = scene.CreateGameObject<engine::Image>(name + std::to_string(index));
			image->texturePath = fontPath;
			image->sourceRect = { glyph->x, glyph->y, glyph->width, glyphHeight };
			image->textureSize = { static_cast<float>(glyph->width), static_cast<float>(glyphHeight) };
			image->width = static_cast<float>(glyph->width) * scale;
			image->height = static_cast<float>(glyphHeight) * scale;
			image->tint = tint;
			image->anchor = anchor;
			image->GetTransform().position = { cursor + (advance - image->width) * 0.5f,
				centerY - image->height * 0.5f };
			if (tracked != nullptr)
				tracked->push_back(image);
		}
		cursor += advance;
		++index;
	}
}
