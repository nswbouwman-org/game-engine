#include "facades/RenderFacade.h"

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <shlobj.h>
#include <propkey.h>
#include <propvarutil.h>
#undef DrawText
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "propsys.lib")
#endif

#include "engine/core/Logger.h"

namespace engine
{

	namespace
	{

#ifdef _WIN32

		constexpr const wchar_t* AppUserModelId = L"CodedFun.GameEngine.Game";

		// A process started from a terminal inherits the terminal's taskbar icon.
		// This has to run before the game window is created.
		sf::VideoMode MakeVideoMode(unsigned width, unsigned height)
		{
			SetCurrentProcessExplicitAppUserModelID(AppUserModelId);
			return sf::VideoMode({ width, height });
		}

		// An explicit AppUserModelID makes the taskbar ignore the window icon.
		// It uses the icon named here: index 0 is the icon embedded in the exe.
		void PublishTaskbarIcon(HWND window)
		{
			if (window == nullptr)
				return;

			const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

			IPropertyStore* store = nullptr;
			if (SUCCEEDED(SHGetPropertyStoreForWindow(window, IID_PPV_ARGS(&store))) && store != nullptr)
			{
				wchar_t modulePath[MAX_PATH];
				const DWORD length = GetModuleFileNameW(nullptr, modulePath, MAX_PATH);
				if (length > 0 && length < MAX_PATH)
				{
					const std::wstring iconResource = std::wstring(modulePath) + L",0";
					const std::wstring command = L"\"" + std::wstring(modulePath) + L"\"";

					PROPVARIANT value;
					if (SUCCEEDED(InitPropVariantFromString(iconResource.c_str(), &value)))
					{
						store->SetValue(PKEY_AppUserModel_RelaunchIconResource, value);
						PropVariantClear(&value);
					}
					if (SUCCEEDED(InitPropVariantFromString(command.c_str(), &value)))
					{
						store->SetValue(PKEY_AppUserModel_RelaunchCommand, value);
						PropVariantClear(&value);
					}
				}

				store->Commit();
				store->Release();
			}

			if (SUCCEEDED(com))
				CoUninitialize();
		}

		// Area average. One Windows stretch from the full image smears the picture.
		std::vector<std::uint8_t> Downscale(const std::uint8_t* source, unsigned sourceWidth, unsigned sourceHeight,
			unsigned width, unsigned height)
		{
			std::vector<std::uint8_t> pixels(static_cast<std::size_t>(width) * height * 4);
			for (unsigned y = 0; y < height; ++y)
			{
				unsigned y0 = static_cast<unsigned>(static_cast<std::uint64_t>(y) * sourceHeight / height);
				unsigned y1 = static_cast<unsigned>(static_cast<std::uint64_t>(y + 1) * sourceHeight / height);
				if (y1 <= y0)
					y1 = std::min(sourceHeight, y0 + 1);

				for (unsigned x = 0; x < width; ++x)
				{
					unsigned x0 = static_cast<unsigned>(static_cast<std::uint64_t>(x) * sourceWidth / width);
					unsigned x1 = static_cast<unsigned>(static_cast<std::uint64_t>(x + 1) * sourceWidth / width);
					if (x1 <= x0)
						x1 = std::min(sourceWidth, x0 + 1);

					std::uint64_t red = 0;
					std::uint64_t green = 0;
					std::uint64_t blue = 0;
					std::uint64_t alpha = 0;
					std::uint64_t count = 0;
					for (unsigned sampleY = y0; sampleY < y1; ++sampleY)
					{
						for (unsigned sampleX = x0; sampleX < x1; ++sampleX)
						{
							const std::uint8_t* pixel = source + (static_cast<std::size_t>(sampleY) * sourceWidth + sampleX) * 4;
							const std::uint64_t sampleAlpha = pixel[3];
							red += static_cast<std::uint64_t>(pixel[0]) * sampleAlpha;
							green += static_cast<std::uint64_t>(pixel[1]) * sampleAlpha;
							blue += static_cast<std::uint64_t>(pixel[2]) * sampleAlpha;
							alpha += sampleAlpha;
							++count;
						}
					}

					std::uint8_t* out = pixels.data() + (static_cast<std::size_t>(y) * width + x) * 4;
					if (alpha == 0 || count == 0)
						continue;

					out[0] = static_cast<std::uint8_t>(red / alpha);
					out[1] = static_cast<std::uint8_t>(green / alpha);
					out[2] = static_cast<std::uint8_t>(blue / alpha);
					out[3] = static_cast<std::uint8_t>(alpha / count);
				}
			}
			return pixels;
		}

		HICON LoadEmbeddedIcon(int size)
		{
			return static_cast<HICON>(LoadImageW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(1), IMAGE_ICON, size, size,
				LR_DEFAULTCOLOR));
		}

		void AssignWindowIcon(HWND window, HICON bigIcon, HICON smallIcon)
		{
			if (window == nullptr || bigIcon == nullptr)
				return;

			// The big icon is what the taskbar scales down from. A 16px image stretched up is the blur.
			SendMessageW(window, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(bigIcon));
			SendMessageW(window, WM_SETICON, ICON_SMALL2, reinterpret_cast<LPARAM>(bigIcon));
			const HICON captionIcon = smallIcon != nullptr ? smallIcon : bigIcon;
			SendMessageW(window, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(captionIcon));
			SetClassLongPtrW(window, GCLP_HICON, reinterpret_cast<LONG_PTR>(bigIcon));
			SetClassLongPtrW(window, GCLP_HICONSM, reinterpret_cast<LONG_PTR>(captionIcon));
		}

		// CreateIcon ignores the alpha byte, so transparent corners come out black.
		HICON CreateAlphaIcon(const std::uint8_t* rgba, int width, int height)
		{
			BITMAPV5HEADER header{};
			header.bV5Size = sizeof(header);
			header.bV5Width = width;
			header.bV5Height = -height;
			header.bV5Planes = 1;
			header.bV5BitCount = 32;
			header.bV5Compression = BI_BITFIELDS;
			header.bV5RedMask = 0x00FF0000;
			header.bV5GreenMask = 0x0000FF00;
			header.bV5BlueMask = 0x000000FF;
			header.bV5AlphaMask = 0xFF000000;

			HDC screen = GetDC(nullptr);
			void* bits = nullptr;
			HBITMAP color = CreateDIBSection(screen, reinterpret_cast<BITMAPINFO*>(&header), DIB_RGB_COLORS, &bits, nullptr, 0);
			ReleaseDC(nullptr, screen);
			if (color == nullptr)
				return nullptr;

			auto* destination = static_cast<std::uint8_t*>(bits);
			const int pixelCount = width * height;
			for (int i = 0; i < pixelCount; ++i)
			{
				const std::uint8_t red = rgba[i * 4 + 0];
				const std::uint8_t green = rgba[i * 4 + 1];
				const std::uint8_t blue = rgba[i * 4 + 2];
				const std::uint8_t alpha = rgba[i * 4 + 3];
				destination[i * 4 + 0] = static_cast<std::uint8_t>(blue * alpha / 255);
				destination[i * 4 + 1] = static_cast<std::uint8_t>(green * alpha / 255);
				destination[i * 4 + 2] = static_cast<std::uint8_t>(red * alpha / 255);
				destination[i * 4 + 3] = alpha;
			}

			HBITMAP mask = CreateBitmap(width, height, 1, 1, nullptr);
			ICONINFO info{};
			info.fIcon = TRUE;
			info.hbmColor = color;
			info.hbmMask = mask;
			const HICON icon = CreateIconIndirect(&info);
			DeleteObject(color);
			DeleteObject(mask);
			return icon;
		}

#endif

	} // namespace

	RenderFacade::RenderFacade(unsigned width, unsigned height, const std::string& title)
#ifdef _WIN32
		: m_window(MakeVideoMode(width, height), title)
#else
		: m_window(sf::VideoMode({ width, height }), title)
#endif
	{
		m_window.setVerticalSyncEnabled(true);
#ifdef _WIN32
		PublishTaskbarIcon(static_cast<HWND>(m_window.getNativeHandle()));
#endif
	}

	RenderFacade::~RenderFacade()
	{
		DestroyWindowIcons();
	}

	void RenderFacade::DestroyWindowIcons()
	{
#ifdef _WIN32
		if (m_bigIcon != 0)
			DestroyIcon(reinterpret_cast<HICON>(m_bigIcon));
		if (m_smallIcon != 0 && m_smallIcon != m_bigIcon)
			DestroyIcon(reinterpret_cast<HICON>(m_smallIcon));
		m_bigIcon = 0;
		m_smallIcon = 0;
#endif
	}

	void RenderFacade::SetIcon(const std::string& path)
	{
#ifdef _WIN32
		const HWND gameWindow = static_cast<HWND>(m_window.getNativeHandle());
		UINT dpi = GetDpiForWindow(gameWindow);
		if (dpi == 0)
			dpi = 96;

		// 256px gives the taskbar enough detail to scale. The caption icon stays at least 32px,
		// because a 16px frame stretched into the title bar is what looks soft.
		const int bigSize = 256;
		const int smallSize = std::max(32, GetSystemMetricsForDpi(SM_CXSMICON, dpi));

		// The exe already carries the icon. A missing assets file must not skip it.
		HICON bigIcon = LoadEmbeddedIcon(bigSize);
		HICON smallIcon = LoadEmbeddedIcon(smallSize);
		const bool embedded = bigIcon != nullptr && smallIcon != nullptr;
		if (!embedded)
		{
			if (bigIcon != nullptr)
				DestroyIcon(bigIcon);
			if (smallIcon != nullptr)
				DestroyIcon(smallIcon);

			sf::Image icon;
			if (path.empty() || !icon.loadFromFile(path))
			{
				Logger::LogWarning("Window icon not found: " + path);
				return;
			}

			const sf::Vector2u size = icon.getSize();
			if (size.x == 0 || size.y == 0)
				return;

			const std::vector<std::uint8_t> bigPixels = Downscale(icon.getPixelsPtr(), size.x, size.y,
				static_cast<unsigned>(bigSize), static_cast<unsigned>(bigSize));
			const std::vector<std::uint8_t> smallPixels = Downscale(icon.getPixelsPtr(), size.x, size.y,
				static_cast<unsigned>(smallSize), static_cast<unsigned>(smallSize));
			bigIcon = CreateAlphaIcon(bigPixels.data(), bigSize, bigSize);
			smallIcon = CreateAlphaIcon(smallPixels.data(), smallSize, smallSize);
		}

		if (bigIcon == nullptr || smallIcon == nullptr)
		{
			if (bigIcon != nullptr)
				DestroyIcon(bigIcon);
			if (smallIcon != nullptr)
				DestroyIcon(smallIcon);
			Logger::LogWarning("Window icon could not be created: " + path);
			return;
		}

		DestroyWindowIcons();
		m_bigIcon = reinterpret_cast<std::uintptr_t>(bigIcon);
		m_smallIcon = reinterpret_cast<std::uintptr_t>(smallIcon);
		AssignWindowIcon(gameWindow, bigIcon, smallIcon);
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
		const sf::Vector2u size = m_window.getSize();
		m_window.setView(sf::View(sf::FloatRect({ 0.0f, 0.0f }, { static_cast<float>(size.x), static_cast<float>(size.y) })));
	}

	Point RenderFacade::GetWindowSize() const
	{
		const sf::Vector2u size = m_window.getSize();
		return { static_cast<float>(size.x), static_cast<float>(size.y) };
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