#pragma once

#include "scenes/LevelScene.h"

// First level of the validation app (US07). Walk to the green stone to start Level 2.
class Level1Scene : public LevelScene
{
	public:
		void OnLoad() override;
};
