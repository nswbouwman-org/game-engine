#include "scripts/InputEventLogger.h"

#include <cmath>
#include <string>

#include <engine/components/Sprite.h>
#include <engine/core/Logger.h>
#include <engine/input/Input.h>
#include <engine/input/KeyNames.h>
#include <engine/world/GameObject.h>
#include <engine/world/Scene.h>

using engine::Input;
using engine::Logger;

namespace
{

	std::string ToText(engine::Point point)
	{
		return "(" + std::to_string(std::lround(point.x)) + ", " + std::to_string(std::lround(point.y)) + ")";
	}

} // namespace

void InputEventLogger::OnStart()
{
	ListenToKeys();  // from now on the engine sends key presses to OnKeyPressed / OnKeyReleased
	ListenToMouse(); // and mouse input to OnMousePressed / OnMouseReleased / OnMouseMoved

	Logger::Log("Input demo (US03): arrows/WASD = move (actions), Space = Jump, "
				"left mouse button = place a rock, Escape = menu");
}

void InputEventLogger::OnUpdate(float deltaTime)
{
	// Polling with actions: Pressed (Down), Held and Released (Up).
	if (Input::GetActionDown("Jump"))
	{
		m_jumpHeldTime = 0.0f;
		Logger::Log("Action Jump: Pressed");
	}
	if (Input::GetAction("Jump"))
		m_jumpHeldTime += deltaTime;
	if (Input::GetActionUp("Jump"))
		Logger::Log("Action Jump: Released after " + std::to_string(m_jumpHeldTime) + " s Held");

	if (Input::GetActionDown("Spawn"))
		SpawnRock(Input::GetMousePosition());
}

void InputEventLogger::OnKeyPressed(engine::KeyCode key)
{
	Logger::Log("Event: key pressed: " + std::string(engine::ToName(key)));
}

void InputEventLogger::OnKeyReleased(engine::KeyCode key)
{
	Logger::Log("Event: key released: " + std::string(engine::ToName(key)));
}

void InputEventLogger::OnMouseMoved(engine::Point /*position*/)
{
	// Called on every mouse movement; not logged, or the console fills up.
}

void InputEventLogger::OnMousePressed(engine::MouseButton button, engine::Point position)
{
	Logger::Log("Event: " + std::string(engine::ToName(button)) + " pressed at " + ToText(position));
}

void InputEventLogger::OnMouseReleased(engine::MouseButton button, engine::Point position)
{
	Logger::Log("Event: " + std::string(engine::ToName(button)) + " released at " + ToText(position));
}

void InputEventLogger::SpawnRock(engine::Point screenPosition)
{
	// The camera sits in the middle of the window and follows nobody: screen pixels = world pixels.
	auto* rock = GetScene()->CreateGameObject("ClickRock " + std::to_string(++m_spawnCount));
	rock->GetTransform().position = screenPosition;
	rock->AddComponent<engine::Sprite>()->texturePath = "assets/sprites/rock.png";
}
