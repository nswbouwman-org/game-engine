#include "input/InputActions.h"

#include <fstream>
#include <utility>

#include <nlohmann/json.hpp> // allowed: this file lives in engine/src

#include "engine/core/Logger.h"
#include "engine/input/KeyNames.h"

namespace engine
{

	bool InputActions::Load(const std::string& path)
	{
		std::ifstream file(path);
		if (!file)
		{
			Logger::LogError("Input configuration not found: " + path);
			return false;
		}

		nlohmann::json root;
		try
		{
			root = nlohmann::json::parse(file);
		}
		catch (const nlohmann::json::parse_error& error)
		{
			Logger::LogError("Input configuration " + path + " is not valid JSON: " + error.what());
			return false;
		}

		const auto actions = root.find("actions");
		if (actions == root.end() || !actions->is_object())
		{
			Logger::LogError("Input configuration " + path + " has no \"actions\" object");
			return false;
		}

		// Read everything first, replace afterwards: a half-read file keeps the previous mapping.
		std::unordered_map<std::string, ActionBinding> loaded;
		for (const auto& [actionName, inputs] : actions->items())
		{
			if (!inputs.is_array())
			{
				Logger::LogWarning("Action '" + actionName + "' in " + path + " is not a list and is skipped");
				continue;
			}

			ActionBinding binding;
			for (const auto& input : inputs)
			{
				if (!input.is_string())
				{
					Logger::LogWarning(
						"Action '" + actionName + "' in " + path + " contains something other than text");
					continue;
				}

				const std::string name = input.get<std::string>();
				if (const auto key = KeyCodeFromName(name))
					binding.keys.push_back(*key);
				else if (const auto button = MouseButtonFromName(name))
					binding.buttons.push_back(*button);
				else
					Logger::LogWarning("Unknown key '" + name + "' for action '" + actionName + "' in " + path);
			}

			loaded[actionName] = std::move(binding);
		}

		m_actions = std::move(loaded);
		m_warnedUnknown.clear();
		Logger::Log("Input configuration loaded: " + path + " (" + std::to_string(m_actions.size()) + " actions)");
		return true;
	}

	const ActionBinding* InputActions::Find(const std::string& action)
	{
		if (const auto found = m_actions.find(action); found != m_actions.end())
			return &found->second;

		if (m_warnedUnknown.insert(action).second)
			Logger::LogWarning("Unknown action '" + action + "'. Is it in the input configuration file?");
		return nullptr;
	}

	void InputActions::Set(const std::string& action, ActionBinding binding)
	{
		m_actions[action] = std::move(binding);
		m_warnedUnknown.erase(action);
	}

} // namespace engine
