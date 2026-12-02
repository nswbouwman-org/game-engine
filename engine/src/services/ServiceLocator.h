#pragma once

namespace engine
{

	// Single place for components to request facades and the EventQueue without
	// passing pointers everywhere (Service Locator pattern).
	//
	//     Engine::Init:  ServiceLocator::Provide<IAudioFacade>(m_audio.get());
	//     Component:     auto* audio = ServiceLocator::Get<IAudioFacade>();
	//
	// Conventions:
	// - Engine owns the services. ServiceLocator only stores a pointer.
	// - Only Engine::Init registers; Engine::Shutdown clears everything to nullptr.
	// - Request a service in OnStart or when you need it, not in a constructor.
	// - Internal: game developers do not use this (it lives in engine/src).
	class ServiceLocator
	{
		public:
			template <typename T>
			static void Provide(T* service)
			{
				Slot<T>() = service;
			}

			template <typename T>
			static T* Get()
			{
				return Slot<T>();
			}

		private:
			// Each T gets its own static variable: one slot per type.
			template <typename T>
			static T*& Slot()
			{
				static T* service = nullptr;
				return service;
			}
	};

} // namespace engine