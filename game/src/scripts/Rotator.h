#pragma once

#include <engine/components/BehaviourScript.h>

//laat een GameObject om zijn eigen midden draaien
class Rotator : public engine::BehaviourScript
{
	public:
		void OnUpdate(float deltaTime) override;

		float speed = 90.0f;//graden per seconde
};
