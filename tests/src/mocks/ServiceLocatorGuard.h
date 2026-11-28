#pragma once

#include "services/ServiceLocator.h"

namespace test
{

	// Registers a service for the duration of a test, then clears it.
	template <typename T>
	class ServiceLocatorGuard
	{
		public:
			explicit ServiceLocatorGuard(T* service)
			{
				engine::ServiceLocator::Provide<T>(service);
			}

			~ServiceLocatorGuard()
			{
				engine::ServiceLocator::Provide<T>(nullptr);
			}

			ServiceLocatorGuard(const ServiceLocatorGuard&) = delete;
			ServiceLocatorGuard& operator=(const ServiceLocatorGuard&) = delete;
	};

} // namespace test
