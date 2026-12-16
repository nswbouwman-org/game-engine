#pragma once

#include <engine/world/Scene.h>

// Test field for US14: a floor with walls, a stack of 10 crates, a bouncing ball, a kinematic platform,
// a trigger zone and a ray. F2 shows all colliders (opened automatically). Opened with P in the main menu; Escape goes back.
//
//     Left / Right  walk              Space  jump
//     B             drop a ball       Escape back to the menu
class PhysicsDemoScene : public engine::Scene
{
	public:
		void OnLoad() override;
		void OnUnload() override;
};
