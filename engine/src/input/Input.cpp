#include "engine/input/Input.h"

#include "facades/IInputFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	// Input is een dunne laag voor de gamedeveloper over de interne IInputFacade.

	bool Input::GetKey(KeyCode key)
	{
		const IInputFacade* input = ServiceLocator::Get<IInputFacade>();
		return input != nullptr && input->IsKeyHeld(key);
	}

	bool Input::GetKeyDown(KeyCode key)
	{
		const IInputFacade* input = ServiceLocator::Get<IInputFacade>();
		return input != nullptr && input->IsKeyPressed(key);
	}

	bool Input::GetKeyUp(KeyCode key)
	{
		const IInputFacade* input = ServiceLocator::Get<IInputFacade>();
		return input != nullptr && input->IsKeyReleased(key);
	}

	bool Input::GetMouseButton(MouseButton button)
	{
		const IInputFacade* input = ServiceLocator::Get<IInputFacade>();
		return input != nullptr && input->IsMouseButtonHeld(button);
	}

	bool Input::GetMouseButtonDown(MouseButton button)
	{
		const IInputFacade* input = ServiceLocator::Get<IInputFacade>();
		return input != nullptr && input->IsMouseButtonPressed(button);
	}

	bool Input::GetMouseButtonUp(MouseButton button)
	{
		const IInputFacade* input = ServiceLocator::Get<IInputFacade>();
		return input != nullptr && input->IsMouseButtonReleased(button);
	}

	Point Input::GetMousePosition()
	{
		const IInputFacade* input = ServiceLocator::Get<IInputFacade>();
		return input != nullptr ? input->GetMousePosition() : Point{};
	}

} // namespace engine
