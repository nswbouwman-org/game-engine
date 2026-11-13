// Copyright (c) 2026 Team F
#pragma once

#include "engine/input/KeyCode.h"

namespace engine
{

/**
 * Reads the keyboard for game code. A key is held for as long as it is down.
 */
class Keyboard
{
public:
	static bool GetKey(KeyCode key);
};

}
