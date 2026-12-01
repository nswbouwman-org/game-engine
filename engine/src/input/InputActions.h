#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "engine/input/KeyCode.h"
#include "engine/input/MouseButton.h"

namespace engine
{

	// The keys and mouse buttons that belong to one action, e.g. Jump = Space or MouseLeft.
	struct ActionBinding
	{
			std::vector<KeyCode> keys;
			std::vector<MouseButton> buttons;
	};

	// The mapping between actions and keys, read from a JSON file (US03 Medium).
	// Internal: game developers use Input::LoadActions and Input::GetAction.
	//
	// Format:
	//     { "actions": { "Jump": ["Space"], "MoveLeft": ["Left", "A"], "Fire": ["MouseLeft"] } }
	class InputActions
	{
		public:
			// On error: logs the file name and the reason, the previous mapping stays.
			[[nodiscard]] bool Load(const std::string& path);

			// nullptr if the action does not exist (and then a warning, only once).
			const ActionBinding* Find(const std::string& action);

			void Set(const std::string& action, ActionBinding binding);

		private:
			std::unordered_map<std::string, ActionBinding> m_actions;
			std::unordered_set<std::string> m_warnedUnknown; // warn only once per unknown action
	};

} // namespace engine
