#include "engine/components/Animator.h"

#include <fstream>
#include <memory>

#include <nlohmann/json.hpp>

#include "engine/components/Sprite.h"
#include "engine/core/Logger.h"
#include "engine/events/AnimationEvent.h"
#include "engine/world/GameObject.h"
#include "services/EventQueue.h"
#include "services/ServiceLocator.h"

namespace engine
{

	// Loads clips and transitions from JSON
	bool Animator::Load(const std::string& path)
	{
		std::ifstream file(path);
		if (!file.is_open())
		{
			Logger::LogError("Animator: could not open " + path);
			return false;
		}

		nlohmann::json root;
		try
		{
			file >> root;
		}
		catch (const nlohmann::json::exception& exception)
		{
			Logger::LogError(std::string("Animator: invalid JSON in ") + path + ": " + exception.what());
			return false;
		}

		m_clips.clear();
		m_bools.clear();
		m_transitions.clear();
		m_currentClipName.clear();
		m_currentClip = nullptr;
		m_isPlaying = false;
		m_clipCompleted = false;

		std::string defaultTexture;
		int defaultFrameWidth = 32;
		int defaultFrameHeight = 32;
		int defaultColumns = 24;
		int defaultRow = 0;

		if (root.contains("sheet") && root["sheet"].is_object())
		{
			const nlohmann::json& sheet = root["sheet"];
			defaultTexture = sheet.value("texture", std::string{});
			defaultFrameWidth = sheet.value("frameWidth", 32);
			defaultFrameHeight = sheet.value("frameHeight", 32);
			defaultColumns = sheet.value("columns", 24);
			defaultRow = sheet.value("row", 0);
		}

		if (root.contains("animations") && root["animations"].is_object())
		{
			for (auto it = root["animations"].begin(); it != root["animations"].end(); ++it)
			{
				const nlohmann::json& node = it.value();
				Clip clip;
				clip.texturePath = node.value("texture", defaultTexture);
				clip.frameWidth = node.value("frameWidth", defaultFrameWidth);
				clip.frameHeight = node.value("frameHeight", defaultFrameHeight);
				clip.columns = node.value("columns", defaultColumns);
				clip.row = node.value("row", defaultRow);
				clip.startFrame = node.value("startFrame", 0);
				clip.frameCount = node.value("frameCount", 1);
				clip.fps = node.value("fps", 10.0f);
				clip.loop = node.value("loop", true);

				if (node.contains("events") && node["events"].is_array())
				{
					for (const nlohmann::json& eventNode : node["events"])
					{
						FrameEvent frameEvent;
						frameEvent.frame = eventNode.value("frame", 0);
						frameEvent.name = eventNode.value("name", std::string{});
						clip.events.push_back(std::move(frameEvent));
					}
				}

				m_clips.emplace(it.key(), std::move(clip));
			}
		}

		// Transition order in JSON matters: the first match wins each evaluation.
		if (root.contains("transitions") && root["transitions"].is_array())
		{
			for (const nlohmann::json& node : root["transitions"])
			{
				Transition transition;
				transition.from = node.value("from", std::string{});
				transition.to = node.value("to", std::string{});
				transition.ifFlag = node.value("if", std::string{});
				transition.clearFlag = node.value("clear", std::string{});
				transition.onComplete = node.value("onComplete", false);
				m_transitions.push_back(std::move(transition));
			}
		}

		m_defaultClip = root.value("default", std::string{});
		if (m_defaultClip.empty() && !m_clips.empty())
			m_defaultClip = m_clips.begin()->first;

		if (!m_defaultClip.empty())
			Play(m_defaultClip);

		return true;
	}

	void Animator::Play(const std::string& animationName)
	{
		const auto found = m_clips.find(animationName);
		if (found == m_clips.end())
		{
			Logger::LogError("Animator: unknown animation '" + animationName + "'");
			return;
		}

		m_currentClipName = animationName;
		m_currentClip = &found->second;
		m_frameIndex = 0;
		m_elapsed = 0.0f;
		m_isPlaying = true;
		m_clipCompleted = false;

		if (m_sprite == nullptr && GetGameObject() != nullptr)
			m_sprite = GetGameObject()->GetComponent<Sprite>();

		ApplyCurrentFrame();
		FireFrameEvents(m_frameIndex);
	}

	void Animator::Stop()
	{
		m_isPlaying = false;
	}

	void Animator::SetBool(const std::string& name, bool value)
	{
		m_bools[name] = value;
	}

	void Animator::OnStart()
	{
		m_sprite = GetGameObject()->GetComponent<Sprite>();
		if (m_sprite == nullptr)
			Logger::LogError("Animator: GameObject '" + GetGameObject()->name + "' has no Sprite");

		if (!m_currentClipName.empty())
			Play(m_currentClipName);
		else if (!m_defaultClip.empty())
			Play(m_defaultClip);

		ApplyCurrentFrame();
	}

	void Animator::OnUpdate(float deltaTime)
	{
		// 1) Flag-based transitions first (e.g. Idle -> Walk when "moving" was set last frame).
		EvaluateTransitions();

		if (!m_isPlaying || m_currentClip == nullptr)
			return;

		if (m_currentClip->fps <= 0.0f || m_currentClip->frameCount <= 0)
			return;

		m_elapsed += deltaTime;
		const float frameDuration = 1.0f / m_currentClip->fps;

		// Catch up if a frame took longer than one animation frame (slow PC / breakpoint).
		while (m_elapsed >= frameDuration && m_isPlaying)
		{
			m_elapsed -= frameDuration;

			if (m_frameIndex + 1 >= m_currentClip->frameCount)
			{
				if (m_currentClip->loop)
				{
					m_frameIndex = 0;
					ApplyCurrentFrame();
					FireFrameEvents(m_frameIndex);
				}
				else
				{
					// Stay on the last frame and unlock onComplete transitions.
					m_frameIndex = m_currentClip->frameCount - 1;
					m_isPlaying = false;
					m_clipCompleted = true;
					ApplyCurrentFrame();
					break;
				}
			}
			else
			{
				++m_frameIndex;
				ApplyCurrentFrame();
				FireFrameEvents(m_frameIndex);
			}
		}

		// 2) Again after advancing: so Attack -> Idle (onComplete) can fire this same update.
		EvaluateTransitions();
	}

	void Animator::ApplyCurrentFrame()
	{
		if (m_sprite == nullptr || m_currentClip == nullptr)
			return;

		m_sprite->texturePath = m_currentClip->texturePath;
		m_sprite->sourceRect = MakeSourceRect(*m_currentClip, m_frameIndex);
	}

	void Animator::FireFrameEvents(int frameIndex)
	{
		if (m_currentClip == nullptr)
			return;

		EventQueue* queue = ServiceLocator::Get<EventQueue>();
		if (queue == nullptr)
			return;

		// Events are dispatched later in the frame (after Update + physics), not immediately.
		// TODO(US09): game scripts should SubscribeTo(AnimationFrame) and handle names like Footstep / Hit
		//             (e.g. play a sound, enable a hitbox). Events are pushed; nothing consumes them yet.
		for (const FrameEvent& frameEvent : m_currentClip->events)
		{
			if (frameEvent.frame != frameIndex || frameEvent.name.empty())
				continue;

			queue->Push(std::make_unique<AnimationEvent>(GetGameObject(), frameEvent.name, frameIndex));
		}
	}

	void Animator::EvaluateTransitions()
	{
		if (m_currentClipName.empty() || m_transitions.empty())
			return;

		for (const Transition& transition : m_transitions)
		{
			if (transition.from != m_currentClipName && transition.from != "*")
				continue;

			if (transition.onComplete && !m_clipCompleted)
				continue;

			if (!transition.ifFlag.empty() && !FlagMet(transition.ifFlag))
				continue;

			Play(transition.to);

			// One-shot flags (e.g. "clear": "attack") must reset or the clip would restart.
			if (!transition.clearFlag.empty())
				SetBool(transition.clearFlag, false);

			return; // first match only
		}
	}

	bool Animator::FlagMet(const std::string& flag) const
	{
		if (flag.empty())
			return true;

		// "moving" requires true; "!moving" requires false. Missing flags count as false.
		const bool negate = !flag.empty() && flag[0] == '!';
		const std::string name = negate ? flag.substr(1) : flag;

		const auto found = m_bools.find(name);
		const bool value = found != m_bools.end() ? found->second : false;
		return negate ? !value : value;
	}

	IntRect Animator::MakeSourceRect(const Clip& clip, int frameIndex) const
	{
		// Grid cell: x from column, y from row. Clips on one row use startFrame + frameIndex.
		const int column = clip.startFrame + frameIndex;
		return {
			(column % clip.columns) * clip.frameWidth,
			clip.row * clip.frameHeight,
			clip.frameWidth,
			clip.frameHeight,
		};
	}

} // namespace engine
