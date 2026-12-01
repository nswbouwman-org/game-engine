#pragma once

#include <engine/components/BehaviourScript.h>
#include <engine/input/IKeyListener.h>
#include <engine/input/IMouseListener.h>

// Demo for US03 Medium.
//
// 1. Input events: this script implements IKeyListener and IMouseListener and registers itself.
//    The engine calls OnKeyPressed etc. as soon as there is input.
// 2. Actions: "Jump" and "Spawn" come from assets/input.json, not from fixed keys.
//    Shows what Pressed, Held and Released mean.
class InputEventLogger : public engine::BehaviourScript, public engine::IKeyListener, public engine::IMouseListener
{
	public:
		void OnStart() override;
		void OnUpdate(float deltaTime) override;

		// IKeyListener
		void OnKeyPressed(engine::KeyCode key) override;
		void OnKeyReleased(engine::KeyCode key) override;

		// IMouseListener
		void OnMouseMoved(engine::Point position) override;
		void OnMousePressed(engine::MouseButton button, engine::Point position) override;
		void OnMouseReleased(engine::MouseButton button, engine::Point position) override;

	private:
		void SpawnRock(engine::Point screenPosition);

		float m_jumpHeldTime = 0.0f;
		int m_spawnCount = 0;
};
