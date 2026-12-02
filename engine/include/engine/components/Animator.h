#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "engine/components/Component.h"
#include "engine/core/IntRect.h"

namespace engine
{

	class Sprite;

	// Plays animations from a spritesheet by swapping the Sprite's texture region
	// on the same GameObject (US09). Clips and transitions load from JSON.
	class Animator : public Component
	{
		public:
			bool Load(const std::string& path);

			void Play(const std::string& animationName);
			void Stop();

			void SetBool(const std::string& name, bool value);

			void OnStart() override;
			void OnUpdate(float deltaTime) override;

		private:
			struct FrameEvent
			{
					int frame = 0;
					std::string name;
			};

			struct Clip
			{
					std::string texturePath;
					int frameWidth = 32;
					int frameHeight = 32;
					int columns = 24;
					int row = 0;
					int startFrame = 0;
					int frameCount = 1;
					float fps = 10.0f;
					bool loop = true;
					std::vector<FrameEvent> events;
			};

			struct Transition
			{
					std::string from;
					std::string to;
					std::string ifFlag; // empty, "moving", "!moving", "attack", ...
					std::string clearFlag; // optional: SetBool(clearFlag, false) after this transition
					bool onComplete = false;
			};

			void ApplyCurrentFrame();
			void FireFrameEvents(int frameIndex);
			void EvaluateTransitions();
			bool FlagMet(const std::string& flag) const;
			IntRect MakeSourceRect(const Clip& clip, int frameIndex) const;

			Sprite* m_sprite = nullptr;

			std::unordered_map<std::string, Clip> m_clips;
			std::unordered_map<std::string, bool> m_bools;
			std::vector<Transition> m_transitions;

			std::string m_defaultClip;
			std::string m_currentClipName;
			const Clip* m_currentClip = nullptr;

			int m_frameIndex = 0;
			float m_elapsed = 0.0f;
			bool m_isPlaying = false;
			bool m_clipCompleted = false;
	};

} // namespace engine
