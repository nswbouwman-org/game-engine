# Particles (US101)

A `ParticleEmitter` on a GameObject spawns colored rectangles: smoke, fire, rain, an explosion, or a custom effect.
The emitter simulates them in `OnUpdate` and draws them in `OnRender` through `IRenderFacade::DrawRect`.

Y grows downward. A direction of `(0, -1)` is up, and `(0, 1)` is down.

## Add an effect

Smoke that starts with the scene:

```cpp
auto* smoke = campfire->AddComponent<engine::ParticleEmitter>();
smoke->SetPreset(engine::ParticlePreset::Smoke);
smoke->playOnStart = true;
```

An explosion when something happens (call `Play` once; it does not loop):

```cpp
auto* boom = barrel->AddComponent<engine::ParticleEmitter>();
boom->SetPreset(engine::ParticlePreset::Explosion);
boom->Play();
// later: if (!boom->IsPlaying() && boom->GetParticleCount() == 0) the burst is over
```

Rain in a band around the object. The box is centered on the GameObject, so place that object at the top of the wet area:

```cpp
auto* rain = scene.CreateGameObject("Rain");
rain->GetTransform().position = { 640.0f, 40.0f };
auto* drops = rain->AddComponent<engine::ParticleEmitter>();
drops->SetPreset(engine::ParticlePreset::Rain);
drops->shapeWidth = 1280.0f;
drops->playOnStart = true;
```

Your own effect uses the same fields. `SetPreset` overwrites them, except `playOnStart` and `seed`.

```cpp
auto* sparks = wand->AddComponent<engine::ParticleEmitter>();
sparks->emissionRate = 20.0f;
sparks->lifetime = 0.4f;
sparks->direction = { 0.0f, -1.0f };
sparks->speed = 80.0f;
sparks->startColor = { 1.0f, 1.0f, 0.4f, 1.0f };
sparks->endColor = { 1.0f, 0.2f, 0.0f, 0.0f };
sparks->startSize = 4.0f;
sparks->endSize = 1.0f;
sparks->Play();
```

Add the emitter after the `Sprite` if the effect should draw on top of that sprite. Components render in the order they were added.

## Playback

| Call | Effect |
| --- | --- |
| `Play()` | Starts emission. Also spawns `burstCount` particles immediately. |
| `Stop()` | Stops new particles. Ones already alive finish their lifetime. |
| `Emit(count)` | Spawns that many now, even when the emitter is stopped. |
| `Clear()` | Removes every particle. Does not change playing or stopped. |
| `playOnStart` | `OnStart` calls `Play()` on the first frame. Leave it false and call `Play()` yourself when the effect should wait. |

`emissionRate` is particles per second while playing. A fraction of a particle is kept for the next frame, so a rate of 1 still emits one particle per second.

`looping` keeps emitting until `Stop()`. When `looping` is false, the emitter emits for `duration` seconds and then stops. `duration` of 0 with `looping` false is a burst only (`burstCount` / `Emit`), which is how the explosion preset works. `IsPlaying()` is then false as soon as `Play()` returns, while the particles are still on screen. The burst is over when `GetParticleCount()` returns 0.

Past `maxParticles`, the oldest particle is dropped so a looping effect keeps moving.

## Motion and look

Each particle stores the size and color it was born with. Over its lifetime those values move from start to end, including alpha, so a particle can fade out. `stretch` draws the rectangle taller than it is wide (rain streaks). `gravity` is added to the velocity every frame, in pixels per second squared.

`spreadDegrees` is the full cone around `direction`. `0` is a straight line. `360` is every direction. `speedVariance` and `lifetimeVariance` are added and subtracted at random. `seed` fixes that sequence: the same seed and the same settings produce the same particles. `SetPreset` does not change `seed`.

| Shape | Spawn area |
| --- | --- |
| `Point` | On the GameObject. |
| `Circle` | Inside `shapeRadius`. |
| `Box` | Inside `shapeWidth` by `shapeHeight`, centered on the GameObject. |

`worldSpace` (the default) stores a world position, so smoke stays where it was spawned when the object moves. `false` stores an offset, so the particles follow the object, including a parent.

## Presets

| Preset | Motion |
| --- | --- |
| `Smoke` | Looping, rises, grows, fades to transparent. |
| `Fire` | Looping, rises faster, shrinks, yellow into red. |
| `Explosion` | One burst in every direction, then the pieces fall and fade. |
| `Rain` | Looping streaks falling through a wide box. |

After `SetPreset`, any field can still be changed. The preset is only a starting point.

## In the validation game

`CampaignLevelScene` places the effects after the level file has moved the player to its spawn:

| Where | What |
| --- | --- |
| Every level, 180 px right and 30 px below the spawn | `Campfire`: fire and smoke, sorting order -1 so it draws behind the player |
| Level 1, top edge of the camera view | `StartRain`: rain follows the screen and falls from that edge |
| Win screen, screen position (640, 120), above the panel | `WinBurst`: one explosion |

## From a script

Keep the emitter, and call `Play` when the gameplay moment happens:

```cpp
engine::ParticleEmitter* m_burst = nullptr;

void OnStart() override
{
    m_burst = GetGameObject()->AddComponent<engine::ParticleEmitter>();
    m_burst->SetPreset(engine::ParticlePreset::Explosion);
}

void Explode()
{
    m_burst->Play();
}
```
