#pragma once

namespace engine
{

	// Eén plek waar componenten de facades en de EventQueue kunnen opvragen,
	// zonder dat we overal pointers doorgeven (Service Locator-patroon).
	//
	//     Engine::Init:  ServiceLocator::Provide<IAudioFacade>(m_audio.get());
	//     Component:     auto* audio = ServiceLocator::Get<IAudioFacade>();
	//
	// Afspraken:
	// - Engine is eigenaar van de services. De ServiceLocator bewaart alleen een pointer.
	// - Alleen Engine::Init registreert, Engine::Shutdown zet alles terug op nullptr.
	// - Vraag een service op in OnStart of wanneer je hem nodig hebt, niet in een constructor.
	// - Intern: de gamedeveloper gebruikt dit niet (het staat in engine/src).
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
			// Elke T krijgt zijn eigen static variabele: één plek per type.
			template <typename T>
			static T*& Slot()
			{
				static T* service = nullptr;
				return service;
			}
	};

} // namespace engine
