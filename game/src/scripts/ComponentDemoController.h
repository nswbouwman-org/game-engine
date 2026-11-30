#pragma once

#include <cstddef>
#include <vector>

#include <engine/components/BehaviourScript.h>

namespace engine
{
	class GameObject;
}

// Demo voor US05 Medium: componenten tijdens het spelen ophalen, toevoegen en verwijderen,
// en laten zien dat opruimen pas aan het einde van de frame gebeurt.
//
//   R  RemoveComponent<Rotator>() op alle stenen
//   A  AddComponent<Rotator>() op alle stenen zonder Rotator
//   D  de laatste steen verwijderen met Scene::Destroy
//
// Alles wordt in de console gelogd, zodat de volgorde zichtbaar is.
class ComponentDemoController : public engine::BehaviourScript
{
	public:
		explicit ComponentDemoController(std::vector<engine::GameObject*> rocks);

		void OnStart() override;
		void OnUpdate(float deltaTime) override;

	private:
		void RemoveRotators();
		void AddRotators();
		void DestroyLastRock();

		std::vector<engine::GameObject*> m_rocks; // geen eigenaar: de scene is eigenaar
		bool m_logCountNextFrame = false;
		std::size_t m_countBeforeDestroy = 0;
};
