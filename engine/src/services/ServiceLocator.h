// Copyright (c) 2026 Team F
#pragma once

namespace engine
{

/**
 * Holds one pointer per service type. Engine::Init registers facades. The locator does not own them.
 */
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
	template <typename T>
	static T*& Slot()
	{
		static T* service = nullptr;
		return service;
	}
};

}
