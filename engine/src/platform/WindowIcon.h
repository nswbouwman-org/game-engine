#pragma once

#include <cstdint>
#include <string>

namespace engine
{

	// Windows shell icon for the game window (taskbar, caption, embedded exe icon).
	class WindowIcon
	{
		public:
			WindowIcon() = default;
			~WindowIcon();

			WindowIcon(const WindowIcon&) = delete;
			WindowIcon& operator=(const WindowIcon&) = delete;

			// Call before the game window is created. A process started from a terminal
			// otherwise inherits the terminal's taskbar icon.
			static void PrepareProcess();

			// Point the taskbar at the icon embedded in the exe (resource index 0).
			static void PublishTaskbar(void* nativeWindowHandle);

			// Prefer the embedded exe icon; fall back to an image file. Missing file is logged.
			void Apply(void* nativeWindowHandle, const std::string& path);

		private:
			void ClearFromWindow();
			void DestroyOwnedIcons();

			void* m_windowHandle = nullptr;
			std::uintptr_t m_bigIcon = 0;
			std::uintptr_t m_smallIcon = 0;
	};

} // namespace engine
