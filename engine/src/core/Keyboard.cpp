// Copyright (c) 2026 Team F
#include "engine/input/Keyboard.h"

#include "facades/IInputFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

bool Keyboard::GetKey(KeyCode key)
{
	if (IInputFacade* input = ServiceLocator::Get<IInputFacade>())
		return input->GetKey(key);
	return false;
}

}
