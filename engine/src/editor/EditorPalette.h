#pragma once

#include <string>
#include <vector>

#include "editor/EditorUi.h"
#include "engine/core/Point.h"

namespace engine
{

	class IRenderFacade;

	struct PaletteEntry
	{
			std::string label;
			std::string texturePath;
			std::string defaultName;
			std::string tag;
			bool hasCollider = true;
			float colliderWidth = 32.0f;
			float colliderHeight = 32.0f;
			Point colliderOffset{};
	};

	// Sprite list for the level editor (US105).
	class EditorPalette
	{
		public:
			void Refresh();
			void ClampScroll();
			void EnsureSelectionVisible();
			void Select(int index);
			void ScrollBy(int deltaRows);

			bool Empty() const;
			int Index() const;
			int Count() const;
			const PaletteEntry* Current() const;
			const std::vector<PaletteEntry>& Entries() const;

			void Draw(IRenderFacade& renderer, std::vector<HitRect>& hits, float windowHeight) const;

		private:
			int VisibleRows(float windowHeight) const;

			std::vector<PaletteEntry> m_entries;
			int m_index = 0;
			mutable int m_scroll = 0;
	};

} // namespace engine
