#include "engine/ai/AIStateMachine.h"

#include <cmath>
#include <fstream>
#include <random>

#include <nlohmann/json.hpp>

#include "engine/ai/Navigation.h"
#include "engine/ai/NavigationAgent.h"
#include "engine/core/Color.h"
#include "engine/core/DebugDraw.h"
#include "engine/core/Logger.h"
#include "engine/world/GameObject.h"
#include "engine/world/Scene.h"

namespace engine
{

	namespace
	{

		const float AtHomeDistance = 48.0f; // pixels: close enough to count as home

		float Distance(Point first, Point second)
		{
			const Point difference = first - second;
			return std::sqrt(difference.x * difference.x + difference.y * difference.y);
		}

	} // namespace

	// Loads states and transitions from JSON, like the Animator does for its clips.
	bool AIStateMachine::Load(const std::string& path)
	{
		std::ifstream file(path);
		if (!file.is_open())
		{
			Logger::LogError("AIStateMachine: could not open " + path);
			return false;
		}

		nlohmann::json root;
		try
		{
			file >> root;
		}
		catch (const nlohmann::json::exception& exception)
		{
			Logger::LogError(std::string("AIStateMachine: invalid JSON in ") + path + ": " + exception.what());
			return false;
		}

		targetTag = root.value("target", targetTag);
		detectionRange = root.value("detectionRange", detectionRange);
		loseRange = root.value("loseRange", loseRange);
		wanderRadius = root.value("wanderRadius", wanderRadius);

		m_states.clear();
		m_transitions.clear();

		if (root.contains("states") && root["states"].is_object())
		{
			for (auto it = root["states"].begin(); it != root["states"].end(); ++it)
			{
				const std::string behaviour = it.value().value("behaviour", std::string("wander"));
				State state;
				state.speed = it.value().value("speed", state.speed);
				if (behaviour == "chase")
					state.behaviour = Behaviour::Chase;
				else if (behaviour == "return")
					state.behaviour = Behaviour::Return;
				else if (behaviour != "wander")
					Logger::LogWarning("AIStateMachine: unknown behaviour '" + behaviour + "', using wander");
				m_states.emplace(it.key(), state);
			}
		}

		// Transition order in JSON matters: the first match wins.
		if (root.contains("transitions") && root["transitions"].is_array())
		{
			for (const nlohmann::json& node : root["transitions"])
			{
				Transition transition;
				transition.from = node.value("from", std::string{});
				transition.to = node.value("to", std::string{});
				transition.condition = node.value("if", std::string{});
				m_transitions.push_back(transition);
			}
		}

		m_startState = root.value("start", std::string{});
		if (m_startState.empty() && !m_states.empty())
			m_startState = m_states.begin()->first;
		return true;
	}

	const std::string& AIStateMachine::GetCurrentState() const
	{
		return m_currentState;
	}

	bool AIStateMachine::CanSeePlayer() const
	{
		return m_seesPlayer;
	}

	void AIStateMachine::OnStart()
	{
		m_home = GetGameObject()->GetWorldPosition();

		// The state machine decides where to go; the NavigationAgent walks there.
		m_agent = GetGameObject()->GetComponent<NavigationAgent>();
		if (m_agent == nullptr)
			m_agent = GetGameObject()->AddComponent<NavigationAgent>();

		if (!m_states.empty())
			EnterState(m_startState);
	}

	void AIStateMachine::OnUpdate(float /*deltaTime*/)
	{
		if (m_states.empty())
			return;

		LookForPlayer();
		CheckTransitions();
		RunState();

		// Debug view (US13 Medium): the current state above the NPC.
		const Point position = GetGameObject()->GetWorldPosition();
		DebugDraw::DrawLabel(
			{ position.x - 24.0f, position.y - 64.0f }, m_currentState, Color{ 1.0f, 1.0f, 1.0f, 1.0f });
	}

	void AIStateMachine::LookForPlayer()
	{
		const GameObject* player = GetScene() != nullptr ? GetScene()->FindByTag(targetTag) : nullptr;
		m_hasPlayer = player != nullptr;
		m_seesPlayer = false;
		if (!m_hasPlayer)
			return;

		const Point position = GetGameObject()->GetWorldPosition();
		m_playerPosition = player->GetWorldPosition();
		m_playerDistance = Distance(position, m_playerPosition);

		// Sees the player only when close enough and with nothing in between.
		m_seesPlayer = m_playerDistance <= detectionRange && Navigation::HasLineOfSight(position, m_playerPosition);
	}

	void AIStateMachine::CheckTransitions()
	{
		for (const Transition& transition : m_transitions)
		{
			if (transition.from == m_currentState && ConditionMet(transition.condition))
			{
				EnterState(transition.to);
				return;
			}
		}
	}

	bool AIStateMachine::ConditionMet(const std::string& condition) const
	{
		// "seesPlayer" requires true; "!seesPlayer" requires false.
		const bool negate = !condition.empty() && condition[0] == '!';
		const std::string name = negate ? condition.substr(1) : condition;

		bool value = false;
		if (name == "seesPlayer")
			value = m_seesPlayer;
		else if (name == "playerFar")
			value = !m_hasPlayer || m_playerDistance > loseRange;
		else if (name == "atHome")
			value = Distance(GetGameObject()->GetWorldPosition(), m_home) <= AtHomeDistance;
		return negate ? !value : value;
	}

	void AIStateMachine::EnterState(const std::string& stateName)
	{
		const auto found = m_states.find(stateName);
		if (found == m_states.end())
		{
			Logger::LogError("AIStateMachine: unknown state '" + stateName + "'");
			return;
		}

		m_currentState = stateName;
		m_agent->speed = found->second.speed;
		m_agent->Stop(); // the new state picks its own destination
	}

	void AIStateMachine::RunState()
	{
		const auto found = m_states.find(m_currentState);
		if (found == m_states.end())
			return;

		switch (found->second.behaviour)
		{
		case Behaviour::Wander:
			if (!m_agent->HasPath())
				WalkToRandomPointNearHome();
			break;
		case Behaviour::Chase:
			// The agent only calculates a new route when the player moved to another cell.
			if (m_hasPlayer)
				m_agent->SetDestination(m_playerPosition);
			break;
		case Behaviour::Return: m_agent->SetDestination(m_home); break;
		}
	}

	void AIStateMachine::WalkToRandomPointNearHome()
	{
		static std::mt19937 random{ std::random_device{}() };
		std::uniform_real_distribution<float> offset(-wanderRadius, wanderRadius);

		// A few tries to find a spot that is not inside an obstacle.
		for (int attempt = 0; attempt < 10; ++attempt)
		{
			const Point target{ m_home.x + offset(random), m_home.y + offset(random) };
			if (Navigation::IsWalkable(target))
			{
				m_agent->Stop();
				m_agent->SetDestination(target);
				return;
			}
		}
	}

} // namespace engine
