// Copyright (c) 2026 Team F
#pragma once

#include "engine/input/KeyCode.h"

namespace engine
{

/**
 * Polls the window and reports which keys are held.
 */
class IInputFacade
{
public:
	virtual ~IInputFacade() = default;

	virtual void Poll() = 0;
	virtual bool GetKey(KeyCode key) const = 0;
	virtual bool IsCloseRequested() const = 0;
};

}
