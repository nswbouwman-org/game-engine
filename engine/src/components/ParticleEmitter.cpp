#include "engine/components/ParticleEmitter.h"

#include <cmath>
#include <numbers>

#include "engine/world/GameObject.h"
#include "facades/IRenderFacade.h"
#include "services/ServiceLocator.h"

namespace engine
{

	namespace
	{

		constexpr float Pi = static_cast<float>(std::numbers::pi);
		constexpr float TwoPi = Pi * 2.0f;
		constexpr float DegToRad = Pi / 180.0f;

		float Lerp(float from, float to, float t)
		{
			return from + (to - from) * t;
		}

		Color LerpColor(Color from, Color to, float t)
		{
			return { Lerp(from.r, to.r, t), Lerp(from.g, to.g, t), Lerp(from.b, to.b, t), Lerp(from.a, to.a, t) };
		}

	} // namespace

	void ParticleEmitter::SetPreset(ParticlePreset preset)
	{
		// playOnStart and seed stay as the caller set them, so a preset can be applied
		// and then started on the first frame or from a fixed random sequence.
		shapeRadius = 0.0f;
		shapeWidth = 0.0f;
		shapeHeight = 0.0f;
		worldSpace = true;

		switch (preset)
		{
		case ParticlePreset::Smoke:
			emissionRate = 14.0f;
			burstCount = 0;
			lifetime = 2.4f;
			lifetimeVariance = 0.5f;
			direction = { 0.0f, -1.0f };
			spreadDegrees = 28.0f;
			speed = 28.0f;
			speedVariance = 10.0f;
			startSize = 10.0f;
			endSize = 26.0f;
			stretch = 1.0f;
			startColor = { 0.75f, 0.75f, 0.75f, 0.45f };
			endColor = { 0.55f, 0.55f, 0.55f, 0.0f };
			gravity = { 0.0f, -12.0f };
			shape = ParticleShape::Point;
			maxParticles = 80;
			looping = true;
			duration = 0.0f;
			break;
		case ParticlePreset::Fire:
			emissionRate = 32.0f;
			burstCount = 0;
			lifetime = 0.55f;
			lifetimeVariance = 0.15f;
			direction = { 0.0f, -1.0f };
			spreadDegrees = 22.0f;
			speed = 60.0f;
			speedVariance = 18.0f;
			startSize = 14.0f;
			endSize = 3.0f;
			stretch = 1.2f;
			startColor = { 1.0f, 0.85f, 0.25f, 0.95f };
			endColor = { 0.85f, 0.15f, 0.02f, 0.0f };
			gravity = { 0.0f, -30.0f };
			shape = ParticleShape::Point;
			maxParticles = 100;
			looping = true;
			duration = 0.0f;
			break;
		case ParticlePreset::Explosion:
			emissionRate = 0.0f;
			burstCount = 48;
			lifetime = 0.75f;
			lifetimeVariance = 0.2f;
			direction = { 0.0f, -1.0f };
			spreadDegrees = 360.0f;
			speed = 160.0f;
			speedVariance = 60.0f;
			startSize = 10.0f;
			endSize = 2.0f;
			stretch = 1.0f;
			startColor = { 1.0f, 0.92f, 0.45f, 1.0f };
			endColor = { 0.45f, 0.08f, 0.02f, 0.0f };
			gravity = { 0.0f, 90.0f };
			shape = ParticleShape::Circle;
			shapeRadius = 4.0f;
			maxParticles = 64;
			looping = false;
			duration = 0.0f;
			break;
		case ParticlePreset::Rain:
			emissionRate = 90.0f;
			burstCount = 0;
			lifetime = 0.9f;
			lifetimeVariance = 0.1f;
			direction = { 0.12f, 1.0f };
			spreadDegrees = 6.0f;
			speed = 320.0f;
			speedVariance = 40.0f;
			startSize = 2.0f;
			endSize = 2.0f;
			stretch = 7.0f;
			startColor = { 0.65f, 0.78f, 1.0f, 0.7f };
			endColor = { 0.65f, 0.78f, 1.0f, 0.15f };
			gravity = { 0.0f, 40.0f };
			shape = ParticleShape::Box;
			shapeWidth = 480.0f;
			shapeHeight = 16.0f;
			maxParticles = 200;
			looping = true;
			duration = 0.0f;
			break;
		}
	}

	void ParticleEmitter::Play()
	{
		m_elapsed = 0.0f;
		m_emitAccumulator = 0.0f;
		// A burst with no continuous emission (an explosion) is finished as soon as it spawns.
		m_playing = looping || duration > 0.0f;
		if (burstCount > 0)
			Emit(burstCount);
	}

	void ParticleEmitter::Stop()
	{
		m_playing = false;
	}

	void ParticleEmitter::Clear()
	{
		m_particles.clear();
		m_emitAccumulator = 0.0f;
	}

	void ParticleEmitter::Emit(int count)
	{
		if (count <= 0)
			return;

		for (int i = 0; i < count; ++i)
			SpawnOne();
	}

	bool ParticleEmitter::IsPlaying() const
	{
		return m_playing;
	}

	int ParticleEmitter::GetParticleCount() const
	{
		return static_cast<int>(m_particles.size());
	}

	void ParticleEmitter::OnStart()
	{
		if (playOnStart)
			Play();
	}

	void ParticleEmitter::OnUpdate(float deltaTime)
	{
		if (deltaTime <= 0.0f)
			return;

		if (m_playing && emissionRate > 0.0f && maxParticles > 0)
		{
			m_emitAccumulator += emissionRate * deltaTime;
			int spawnCount = static_cast<int>(m_emitAccumulator);
			if (spawnCount > maxParticles)
			{
				spawnCount = maxParticles;
				m_emitAccumulator = 0.0f;
			}
			else
			{
				m_emitAccumulator -= static_cast<float>(spawnCount);
				if (m_emitAccumulator < 0.0f)
					m_emitAccumulator = 0.0f;
			}

			for (int i = 0; i < spawnCount; ++i)
				SpawnOne();
		}

		if (m_playing && !looping)
		{
			m_elapsed += deltaTime;
			if (duration <= 0.0f || m_elapsed >= duration)
				m_playing = false;
		}

		for (Particle& particle : m_particles)
		{
			particle.velocity += gravity * deltaTime;
			particle.position += particle.velocity * deltaTime;
			particle.age += deltaTime;
		}

		std::erase_if(m_particles, [](const Particle& particle) { return particle.age >= particle.lifetime; });
	}

	void ParticleEmitter::OnRender()
	{
		if (m_particles.empty())
			return;

		IRenderFacade* renderer = ServiceLocator::Get<IRenderFacade>();
		const GameObject* object = GetGameObject();
		if (renderer == nullptr || object == nullptr)
			return;

		const Point worldPosition = object->GetWorldPosition();
		const float heightScale = stretch < 0.0f ? 0.0f : stretch;

		for (const Particle& particle : m_particles)
		{
			float t = particle.lifetime > 0.0f ? particle.age / particle.lifetime : 1.0f;
			if (t < 0.0f)
				t = 0.0f;
			else if (t > 1.0f)
				t = 1.0f;

			const float size = Lerp(particle.startSize, particle.endSize, t);
			const float width = size;
			const float height = size * heightScale;
			if (width <= 0.0f || height <= 0.0f)
				continue;

			Point center = particle.position;
			if (!particle.inWorldSpace)
				center += worldPosition;

			const Point topLeft{ center.x - width * 0.5f, center.y - height * 0.5f };
			renderer->DrawRect(topLeft, { width, height }, LerpColor(particle.startColor, particle.endColor, t));
		}
	}

	void ParticleEmitter::SpawnOne()
	{
		if (maxParticles <= 0 || GetGameObject() == nullptr)
			return;

		const float life = Vary(lifetime, lifetimeVariance);
		if (life <= 0.0f)
			return;

		Particle particle;
		particle.lifetime = life;
		particle.startSize = startSize;
		particle.endSize = endSize;
		particle.startColor = startColor;
		particle.endColor = endColor;
		particle.velocity = MakeVelocity();
		particle.inWorldSpace = worldSpace;

		const Point offset = MakeOffset();
		if (worldSpace)
			particle.position = GetGameObject()->GetWorldPosition() + offset;
		else
			particle.position = offset;

		if (static_cast<int>(m_particles.size()) >= maxParticles)
			m_particles.erase(m_particles.begin());
		m_particles.push_back(particle);
	}

	Point ParticleEmitter::MakeOffset()
	{
		if (shape == ParticleShape::Circle && shapeRadius > 0.0f)
		{
			const float angle = RandomRange(0.0f, TwoPi);
			const float radius = shapeRadius * std::sqrt(Random01());
			return { std::cos(angle) * radius, std::sin(angle) * radius };
		}

		if (shape == ParticleShape::Box)
		{
			return { RandomRange(-shapeWidth * 0.5f, shapeWidth * 0.5f),
				RandomRange(-shapeHeight * 0.5f, shapeHeight * 0.5f) };
		}

		return { 0.0f, 0.0f };
	}

	Point ParticleEmitter::MakeVelocity()
	{
		const float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
		float dirX = 0.0f;
		float dirY = -1.0f;
		if (length > 0.0001f)
		{
			dirX = direction.x / length;
			dirY = direction.y / length;
		}

		float particleSpeed = Vary(speed, speedVariance);
		if (particleSpeed < 0.0f)
			particleSpeed = 0.0f;

		// No cone: keep the axis-aligned direction exact. atan2/cos would nudge a
		// straight-up particle slightly sideways.
		if (spreadDegrees == 0.0f)
			return { dirX * particleSpeed, dirY * particleSpeed };

		const float angle =
			std::atan2(dirY, dirX) + RandomRange(-spreadDegrees * 0.5f, spreadDegrees * 0.5f) * DegToRad;
		return { std::cos(angle) * particleSpeed, std::sin(angle) * particleSpeed };
	}

	float ParticleEmitter::Vary(float value, float variance)
	{
		if (variance == 0.0f)
			return value;
		return value + RandomRange(-variance, variance);
	}

	float ParticleEmitter::Random01()
	{
		SyncSeed();
		// Numerical Recipes LCG. The top 24 bits are the fraction, so the result is in [0, 1).
		m_rng = m_rng * 1664525u + 1013904223u;
		return static_cast<float>(m_rng >> 8) * (1.0f / 16777216.0f);
	}

	float ParticleEmitter::RandomRange(float minValue, float maxValue)
	{
		return minValue + (maxValue - minValue) * Random01();
	}

	void ParticleEmitter::SyncSeed()
	{
		if (m_seedSynced && m_appliedSeed == seed)
			return;

		m_rng = seed;
		m_appliedSeed = seed;
		m_seedSynced = true;
	}

} // namespace engine
