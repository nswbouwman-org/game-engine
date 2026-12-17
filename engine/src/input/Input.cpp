#include "engine/input/Input.h"

#include "facades/IInputFacade.h"
#include "input/ClickClaim.h"
#include "input/InputActions.h"
#include "services/ServiceLocator.h"

namespace engine
{

	// Input is a thin layer for game developers over the internal IInputFacade and InputActions.

	namespace
	{

		int g_clickClaims = 0;

		bool IsClickClaimed()
		{
			return g_clickClaims > 0;
		}

		// Was this key or button down last frame? Derived from Held/Pressed/Released of this frame.
		bool WasKeyHeld(const IInputFacade& input, KeyCode key)
		{
			return (input.IsKeyHeld(key) && !input.IsKeyPressed(key)) || input.IsKeyReleased(key);
		}

		bool WasButtonHeld(const IInputFacade& input, MouseButton button)
		{
			// A claimed press already belongs to another scene, so it is not a new edge.
			if (IsClickClaimed() && input.IsMouseButtonHeld(button))
				return true;

			return (input.IsMouseButtonHeld(button) && !input.IsMouseButtonPressed(button)) ||
				   input.IsMouseButtonReleased(button);
		}

		struct ActionState
		{
				bool now = false;
				bool before = false;
		};

		// An action is active when at least one of its keys or buttons is held down.
		ActionState GetActionState(const std::string& action)
		{
			const IInputFacade* input = ServiceLocator::Get<IInputFacade>();
			InputActions* actions = ServiceLocator::Get<InputActions>();
			if (input == nullptr || actions == nullptr)
				return {};

			const ActionBinding* binding = actions->Find(action);
			if (binding == nullptr)
				return {};

			ActionState state;
			for (KeyCode key : binding->keys)
			{
				state.now = state.now || input->IsKeyHeld(key);
				state.before = state.before || WasKeyHeld(*input, key);
			}
			for (MouseButton button : binding->buttons)
			{
				state.now = state.now || input->IsMouseButtonHeld(button);
				state.before = state.before || WasButtonHeld(*input, button);
			}
			return state;
		}

	} // namespace

	ClickClaim::ClickClaim()
	{
		++g_clickClaims;
	}

	ClickClaim::~ClickClaim()
	{
		--g_clickClaims;
	}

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
		if (IsClickClaimed())
			return false;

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

	float Input::GetMouseWheelDelta()
	{
		const IInputFacade* input = ServiceLocator::Get<IInputFacade>();
		return input != nullptr ? input->GetMouseWheelDelta() : 0.0f;
	}

	void Input::RequestQuit()
	{
		if (IInputFacade* input = ServiceLocator::Get<IInputFacade>())
			input->RequestClose();
	}

	bool Input::LoadActions(const std::string& path)
	{
		InputActions* actions = ServiceLocator::Get<InputActions>();
		return actions != nullptr && actions->Load(path);
	}

	bool Input::GetAction(const std::string& action)
	{
		return GetActionState(action).now;
	}

	bool Input::GetActionDown(const std::string& action)
	{
		const ActionState state = GetActionState(action);
		return state.now && !state.before;
	}

	bool Input::GetActionUp(const std::string& action)
	{
		const ActionState state = GetActionState(action);
		return !state.now && state.before;
	}

	void Input::AddKeyListener(IKeyListener* listener)
	{
		if (IInputFacade* input = ServiceLocator::Get<IInputFacade>())
			input->AddKeyListener(listener);
	}

	void Input::RemoveKeyListener(IKeyListener* listener)
	{
		if (IInputFacade* input = ServiceLocator::Get<IInputFacade>())
			input->RemoveKeyListener(listener);
	}

	void Input::AddMouseListener(IMouseListener* listener)
	{
		if (IInputFacade* input = ServiceLocator::Get<IInputFacade>())
			input->AddMouseListener(listener);
	}

	void Input::RemoveMouseListener(IMouseListener* listener)
	{
		if (IInputFacade* input = ServiceLocator::Get<IInputFacade>())
			input->RemoveMouseListener(listener);
	}

} // namespace engine
