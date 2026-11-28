#pragma once

#include <engine/components/BehaviourScript.h>

// Laat een GameObject om zijn eigen midden draaien (US05).
class Rotator : public engine::BehaviourScript
{
	public:
		void OnStart() override;
		void OnUpdate(float deltaTime) override;
		void OnDestroy() override;

		float speed = 90.0f;       // graden per seconde
		bool logLifecycle = false; // OnStart/OnDestroy in de console zetten (voor de demo)
};
