#pragma once

#include <vector>

#include "engine/components/Component.h"
#include "engine/core/Color.h"
#include "engine/core/Point.h"

namespace engine
{

	// Where a new particle appears, relative to the GameObject.
	enum class ParticleShape
	{
		Point,
		Circle,
		Box
	};

	// Ready-made effects. SetPreset copies one of these onto the emitter.
	enum class ParticlePreset
	{
		Smoke,
		Fire,
		Explosion,
		Rain
	};

	// Spawns particles on a GameObject: smoke, fire, rain, an explosion, or your own settings (US101).
	//
	//     auto* smoke = campfire->AddComponent<engine::ParticleEmitter>();
	//     smoke->SetPreset(engine::ParticlePreset::Smoke);
	//     smoke->playOnStart = true;
	//
	//     auto* boom = barrel->AddComponent<engine::ParticleEmitter>();
	//     boom->SetPreset(engine::ParticlePreset::Explosion);
	//     boom->Play();
	//
	// Y grows downward, so a direction of (0, -1) is up. Particles are colored rectangles.
	// worldSpace leaves them behind when the object moves; false makes them follow it.
	class ParticleEmitter : public Component
	{
		public:
			float emissionRate = 0.0f; // particles per second while playing
			int burstCount = 0;        // spawned once each time Play() is called
			float lifetime = 1.0f;
			float lifetimeVariance = 0.0f;
			Point direction{ 0.0f, -1.0f };
			float spreadDegrees = 0.0f; // full cone around direction; 360 is every way
			float speed = 40.0f;
			float speedVariance = 0.0f;
			float startSize = 8.0f;
			float endSize = 8.0f;
			float stretch = 1.0f; // drawn height is size times stretch
			Color startColor{ 1.0f, 1.0f, 1.0f, 1.0f };
			Color endColor{ 1.0f, 1.0f, 1.0f, 0.0f };
			Point gravity{ 0.0f, 0.0f };
			ParticleShape shape = ParticleShape::Point;
			float shapeRadius = 0.0f;
			float shapeWidth = 0.0f;
			float shapeHeight = 0.0f;
			int maxParticles = 256; // the oldest particle is dropped past this cap
			bool looping = true;
			float duration = 0.0f; // when not looping: seconds of emission; 0 is the burst only
			bool playOnStart = false;
			bool worldSpace = true;
			unsigned seed = 1; // the same seed repeats the same random choices

			void SetPreset(ParticlePreset preset);
			void Play();
			void Stop();
			void Clear(); // removes particles; playing or stopped stays as it is
			void Emit(int count);

			bool IsPlaying() const;
			int GetParticleCount() const;

			void OnStart() override;
			void OnUpdate(float deltaTime) override;
			void OnRender() override;

		private:
			struct Particle
			{
					Point position{};
					Point velocity{};
					float age = 0.0f;
					float lifetime = 1.0f;
					float startSize = 1.0f;
					float endSize = 1.0f;
					Color startColor{};
					Color endColor{};
					bool inWorldSpace = true;
			};

			void SpawnOne();
			Point MakeOffset();
			Point MakeVelocity();
			float Vary(float value, float variance);
			float Random01();
			float RandomRange(float minValue, float maxValue);
			void SyncSeed();

			std::vector<Particle> m_particles;
			float m_emitAccumulator = 0.0f;
			float m_elapsed = 0.0f;
			bool m_playing = false;
			unsigned m_rng = 1;
			unsigned m_appliedSeed = 0;
			bool m_seedSynced = false;
	};

} // namespace engine
