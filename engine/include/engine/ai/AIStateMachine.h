#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "engine/components/Component.h"
#include "engine/core/Point.h"

namespace engine
{

	class NavigationAgent;

	// Finite state machine for NPC behaviour (US13), such as wandering, chasing and returning.
	// States and transitions load from JSON, so they can change without engine code:
	//
	//     auto* guard = scene.CreateGameObject("Guard");
	//     guard->AddComponent<engine::NavigationAgent>();
	//     guard->AddComponent<engine::AIStateMachine>()->Load("assets/ai/guard.json");
	//
	// Each state has a behaviour: "wander" (walk to random points near home), "chase" (walk to the player)
	// or "return" (walk back home). A transition has a condition: "seesPlayer", "playerFar" or "atHome",
	// and "!" in front means the opposite. The first transition that matches wins.
	class AIStateMachine : public Component
	{
		public:
			std::string targetTag = "Player"; // who the NPC looks for
			float detectionRange = 250.0f;    // pixels: sees the player only within this distance
			float loseRange = 400.0f;         // pixels: "playerFar" beyond this distance
			float wanderRadius = 150.0f;      // pixels around home

			bool Load(const std::string& path);

			const std::string& GetCurrentState() const;
			bool CanSeePlayer() const;

			void OnStart() override;
			void OnUpdate(float deltaTime) override;

		private:
			enum class Behaviour
			{
				Wander,
				Chase,
				Return,
			};

			struct State
			{
					Behaviour behaviour = Behaviour::Wander;
					float speed = 80.0f;
			};

			struct Transition
			{
					std::string from;
					std::string to;
					std::string condition; // "seesPlayer", "!seesPlayer", "playerFar", "atHome", ...
			};

			void LookForPlayer();
			void CheckTransitions();
			bool ConditionMet(const std::string& condition) const;
			void EnterState(const std::string& stateName);
			void RunState();
			void WalkToRandomPointNearHome();

			std::unordered_map<std::string, State> m_states;
			std::vector<Transition> m_transitions;
			std::string m_startState;
			std::string m_currentState;

			NavigationAgent* m_agent = nullptr;
			Point m_home;
			Point m_playerPosition;
			bool m_hasPlayer = false;
			bool m_seesPlayer = false;
			float m_playerDistance = 0.0f;
	};

} // namespace engine
