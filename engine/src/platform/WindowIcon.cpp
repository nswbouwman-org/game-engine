#include "platform/WindowIcon.h"

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shlobj.h>
#include <propkey.h>
#include <propvarutil.h>
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "propsys.lib")

#include <SFML/Graphics/Image.hpp>
#endif

#include "engine/core/Logger.h"

namespace engine
{

#ifdef _WIN32

	namespace
	{

		constexpr const wchar_t* AppUserModelId = L"CodedFun.GameEngine.Game";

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
							const std::uint8_t* pixel =
								source + (static_cast<std::size_t>(sampleY) * sourceWidth + sampleX) * 4;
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

		void ClearWindowIcon(HWND window)
		{
			if (window == nullptr)
				return;

			SendMessageW(window, WM_SETICON, ICON_BIG, 0);
			SendMessageW(window, WM_SETICON, ICON_SMALL2, 0);
			SendMessageW(window, WM_SETICON, ICON_SMALL, 0);
			SetClassLongPtrW(window, GCLP_HICON, 0);
			SetClassLongPtrW(window, GCLP_HICONSM, 0);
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
			HBITMAP color =
				CreateDIBSection(screen, reinterpret_cast<BITMAPINFO*>(&header), DIB_RGB_COLORS, &bits, nullptr, 0);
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

	} // namespace

#endif

	WindowIcon::~WindowIcon()
	{
		ClearFromWindow();
		DestroyOwnedIcons();
		m_windowHandle = nullptr;
	}

	void WindowIcon::PrepareProcess()
	{
#ifdef _WIN32
		SetCurrentProcessExplicitAppUserModelID(AppUserModelId);
#endif
	}

	void WindowIcon::PublishTaskbar(void* nativeWindowHandle)
	{
#ifdef _WIN32
		const HWND window = static_cast<HWND>(nativeWindowHandle);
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

		// S_FALSE means COM was already initialized on this thread; do not unbalance it.
		if (com == S_OK)
			CoUninitialize();
#else
		(void)nativeWindowHandle;
#endif
	}

	void WindowIcon::Apply(void* nativeWindowHandle, const std::string& path)
	{
#ifdef _WIN32
		const HWND gameWindow = static_cast<HWND>(nativeWindowHandle);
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

		ClearFromWindow();
		DestroyOwnedIcons();
		m_windowHandle = nativeWindowHandle;
		m_bigIcon = reinterpret_cast<std::uintptr_t>(bigIcon);
		m_smallIcon = reinterpret_cast<std::uintptr_t>(smallIcon);
		AssignWindowIcon(gameWindow, bigIcon, smallIcon);
#else
		(void)nativeWindowHandle;
		(void)path;
#endif
	}

	void WindowIcon::ClearFromWindow()
	{
#ifdef _WIN32
		ClearWindowIcon(static_cast<HWND>(m_windowHandle));
#endif
	}

	void WindowIcon::DestroyOwnedIcons()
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

} // namespace engine
