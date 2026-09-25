#pragma once
#include <vector>
#include "External/entt/entt.hpp"
#include "Systems/PlayerSystem/NuttyPlayerController.h"
#include "Systems/GameObjectManager/GameObject.h"
//contains type coded search functions. will look to maybe make these generic later on. for now this is fine
namespace NuttySearchHelper 
{

	//https://www.geeksforgeeks.org/dsa/binary-search/
	//performs binary search on provided container, tries to find provided value, returns ptr to that object
	inline  Nutty::NuttyPlayerController* ControllerBinarySearch(std::vector<Nutty::NuttyPlayerController*>& container , entt::entity _entity)
	{
		int lower = 0;
		int upper = container.size() -1;
		
		//lower bound will shift up the container or upper bound will shift down the container to converge on the midpoint, each time the boundary shifts the midpoints value will change.
		//the requested value will eventually be located at the midpoint.
		while (lower <= upper) 
		{
			int	mid = lower + (upper - lower) / 2;
			
			entt::entity e = container[mid]->GetPlayerEntity()->ent;

			//this is the player controller we want
			if (e == _entity) 
			{
				return container[mid];
			}

			if (mid == upper - 1)
			{
				return container[upper];
			}
			else if (e < _entity) 
			{
				lower = mid + 1;
			}
			else 
			{
				upper = mid - 1;
			}
		}

		//if reached here it means the item was not in the container, return nullptr
		return nullptr;
	}

	inline Nutty::NuttyGameObject* GameObjectBinarySearch(std::vector<Nutty::NuttyGameObject*>& _container, entt::entity _entity) 
	{
		int lower = 0;
		int upper = _container.size() -1;

		while (lower <= upper)
		{
			int	mid = lower + (upper - lower) / 2;

			entt::entity e = _container[mid]->GetEntity().ent;

			//this is the player controller we want
			if (e == _entity)
			{
				return _container[mid];
			}

			

			
			else if (e < _entity)
			{
				lower = mid + 1;
			}
			else
			{
				upper = mid - 1;
			}
		}
		return _container[lower];
	}


}