#include "editor/EditorPalette.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <system_error>

#include "engine/core/Logger.h"
#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{
		constexpr const char* SpritesRoot = "assets/sprites";

		std::string NormalizePath(std::filesystem::path path)
		{
			return path.generic_string();
		}

		bool IsExcludedSprite(const std::filesystem::path& relative)
		{
			std::string text = relative.generic_string();
			std::transform(text.begin(), text.end(), text.begin(),
				[](unsigned char c) { return static_cast<char>(std::tolower(c)); });
			if (text == "logo.png" || text == "logo.bmp")
				return true;
			if (text.rfind("ui/", 0) == 0 || text.rfind("player/", 0) == 0)
				return true;
			return false;
		}

		bool IsImageExtension(const std::filesystem::path& path)
		{
			std::string ext = path.extension().string();
			std::transform(ext.begin(), ext.end(), ext.begin(),
				[](unsigned char c) { return static_cast<char>(std::tolower(c)); });
			return ext == ".png" || ext == ".bmp";
		}
	} // namespace

	void EditorPalette::Refresh()
	{
		std::vector<PaletteEntry> scanned;
		const std::filesystem::path root(SpritesRoot);
		std::error_code error;
		if (std::filesystem::exists(root, error))
		{
			for (const std::filesystem::directory_entry& entry :
				std::filesystem::recursive_directory_iterator(root, error))
			{
				if (error || !entry.is_regular_file(error))
					continue;
				const std::filesystem::path relative = std::filesystem::relative(entry.path(), root, error);
				if (error || relative.empty() || IsExcludedSprite(relative) || !IsImageExtension(relative))
					continue;

				PaletteEntry item;
				item.texturePath = NormalizePath(root / relative);
				item.label = relative.stem().string();
				if (relative.has_parent_path() && relative.parent_path() != ".")
					item.label = relative.parent_path().generic_string() + "/" + item.label;
				item.defaultName = relative.stem().string();
				item.tag = "Obstacle";
				item.hasCollider = true;
				item.colliderWidth = 32.0f;
				item.colliderHeight = 32.0f;
				scanned.push_back(std::move(item));
			}
		}

		std::sort(scanned.begin(), scanned.end(),
			[](const PaletteEntry& left, const PaletteEntry& right) { return left.label < right.label; });

		m_entries = std::move(scanned);
		if (m_index >= static_cast<int>(m_entries.size()))
			m_index = m_entries.empty() ? 0 : static_cast<int>(m_entries.size()) - 1;
		ClampScroll();
		Logger::Log("LevelEditor: palette loaded " + std::to_string(m_entries.size()) + " sprites");
	}

	int EditorPalette::VisibleRows(float windowHeight) const
	{
		const float available = windowHeight - editor_ui::PaletteListTop - 16.0f;
		return std::max(1, static_cast<int>(available / editor_ui::PaletteRowHeight));
	}

	void EditorPalette::ClampScroll()
	{
		float windowHeight = 720.0f;
		if (const IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>())
			windowHeight = renderer->GetWindowSize().y;
		const int visible = VisibleRows(windowHeight);
		const int maxScroll = std::max(0, static_cast<int>(m_entries.size()) - visible);
		m_scroll = std::clamp(m_scroll, 0, maxScroll);
	}

	void EditorPalette::EnsureSelectionVisible()
	{
		float windowHeight = 720.0f;
		if (const IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>())
			windowHeight = renderer->GetWindowSize().y;
		const int visible = VisibleRows(windowHeight);
		if (m_index < m_scroll)
			m_scroll = m_index;
		else if (m_index >= m_scroll + visible)
			m_scroll = m_index - visible + 1;
		ClampScroll();
	}

	void EditorPalette::Select(int index)
	{
		if (m_entries.empty())
			return;
		m_index = std::clamp(index, 0, static_cast<int>(m_entries.size()) - 1);
		EnsureSelectionVisible();
	}

	void EditorPalette::ScrollBy(int deltaRows)
	{
		m_scroll += deltaRows;
		ClampScroll();
	}

	bool EditorPalette::Empty() const
	{
		return m_entries.empty();
	}

	int EditorPalette::Index() const
	{
		return m_index;
	}

	int EditorPalette::Count() const
	{
		return static_cast<int>(m_entries.size());
	}

	const PaletteEntry* EditorPalette::Current() const
	{
		if (m_entries.empty())
			return nullptr;
		return &m_entries[static_cast<std::size_t>(m_index) % m_entries.size()];
	}

	const std::vector<PaletteEntry>& EditorPalette::Entries() const
	{
		return m_entries;
	}

	void EditorPalette::Draw(IRenderFacade& renderer, std::vector<HitRect>& hits, float windowHeight) const
	{
		using namespace editor_ui;

		renderer.DrawText("Palette (" + std::to_string(m_entries.size()) + ")", FontPath, 18,
			{ 16.0f, PaletteListTop - 28.0f }, Accent);

		const int visible = VisibleRows(windowHeight);
		const int maxScroll = std::max(0, static_cast<int>(m_entries.size()) - visible);
		const int scroll = std::clamp(m_scroll, 0, maxScroll);
		m_scroll = scroll;
		const int end = std::min(static_cast<int>(m_entries.size()), scroll + visible);

		float y = PaletteListTop;
		for (int i = scroll; i < end; ++i)
		{
			const bool selected = i == m_index;
			if (selected)
				renderer.DrawRect({ 8.0f, y - 2.0f }, { LeftPanelWidth - 16.0f, PaletteRowHeight - 2.0f },
					Color{ 0.12f, 0.22f, 0.34f, 1.0f });

			const PaletteEntry& entry = m_entries[static_cast<std::size_t>(i)];
			const float thumbCenterX = 24.0f;
			const float thumbCenterY = y + PaletteThumbSize * 0.5f;
			const float thumbScale = PaletteThumbSize / 64.0f;
			renderer.DrawSprite(entry.texturePath, { thumbCenterX, thumbCenterY }, 0.0f, { thumbScale, thumbScale },
				Color{ 1.0f, 1.0f, 1.0f, 1.0f }, {});

			renderer.DrawText(entry.label, FontPath, 14, { 42.0f, y + 2.0f }, selected ? Accent : PanelFg);
			hits.push_back(HitRect{ 8.0f, y - 2.0f, LeftPanelWidth - 16.0f, PaletteRowHeight - 2.0f,
				PaletteHitBase + i });
			y += PaletteRowHeight;
		}
	}

} // namespace engine
