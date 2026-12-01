# Animation (US09)

Spritesheet animation: an `Animator` advances frames and updates a `Sprite`’s `sourceRect`.
Clips and transitions live in JSON under `game/assets/animations/`, not in engine C++.

## Pieces

| Piece | Role |
| --- | --- |
| `Sprite` | Draws one texture region (`sourceRect`; empty = full image) |
| `Animator` | Loads JSON, plays clips, evaluates transitions, pushes frame events |
| `IntRect` | Pixel rectangle on the sheet |
| `AnimationEvent` | `EventType::AnimationFrame` — name + frame index |

Typical setup (see `GameplayScene` / `PlayerController`):

```cpp
object->AddComponent<engine::Sprite>();
object->AddComponent<engine::Animator>()->Load("assets/animations/player.json");
// each frame: animator->SetBool("moving", ...); animator->SetBool("attack", true);
```

## JSON format

Example: [`game/assets/animations/player.json`](../game/assets/animations/player.json).

**`sheet`** — defaults for every clip (`texture`, `frameWidth`/`Height`, `columns`, `row`).

**`animations`** — named clips:

| Field | Meaning |
| --- | --- |
| `startFrame` | First column index of the clip |
| `frameCount` | Number of frames |
| `fps` | Playback speed |
| `loop` | Wrap, or stop on the last frame |
| `events` | Optional `{ "frame": n, "name": "Footstep" }` |

Cell on the sheet: `x = (startFrame + frameIndex) * frameWidth`, `y = row * frameHeight`.

**`default`** — clip name to play after `Load`.

**`transitions`** — first match wins:

| Field | Meaning |
| --- | --- |
| `from` / `to` | Clip names (`from` may be `"*"`) |
| `if` | Bool flag: `"moving"`, `"!moving"`, `"attack"`, … |
| `onComplete` | Only after a non-looping clip finishes |
| `clear` | Optional: `SetBool(clear, false)` after the transition |

Game code drives flags with `SetBool`.

## Runtime flow

1. `Load` → parse JSON → `Play(default)`.
2. Each `OnUpdate` (scaled `deltaTime`, US06): evaluate transitions → advance frames → evaluate transitions again (so `onComplete` can fire the same frame).
3. `ApplyCurrentFrame` writes `Sprite::texturePath` and `sourceRect`.
4. Named frame events are **pushed** to `EventQueue` during update and **dispatched** later in the frame (after physics).
5. `Sprite::OnRender` draws the current rect via `IRenderFacade::DrawSprite`.

## Frame events

Subscribe in a `BehaviourScript`:

```cpp
void OnStart() override { SubscribeTo(engine::EventType::AnimationFrame); }

void OnEvent(const engine::Event& event) override
{
	if (event.GetType() != engine::EventType::AnimationFrame)
		return;
	const auto& e = static_cast<const engine::AnimationEvent&>(event);
	// e.name == "Footstep" / "Hit", e.frame, e.source
}
```

Demo JSON defines Footstep/Hit; a game listener for them is still TODO.
