// Copyright (c) 2026 Team F
#pragma once

namespace engine
{

class GameObject;
struct Transform;

/**
 * Behaviour attached to one GameObject. OnStart runs once, just before the first OnUpdate.
 */
class Component
{
public:
	virtual ~Component() = default;

	virtual void OnStart();
	virtual void OnUpdate(float dt);
	virtual void OnDestroy();

	GameObject* GetGameObject() const;
	Transform& GetTransform();
	const Transform& GetTransform() const;

	bool IsActive() const;
	void SetActive(bool active);

protected:
	bool active_ = true;

private:
	friend class GameObject;

	GameObject* owner_ = nullptr;
	bool is_started_ = false;
};

}
