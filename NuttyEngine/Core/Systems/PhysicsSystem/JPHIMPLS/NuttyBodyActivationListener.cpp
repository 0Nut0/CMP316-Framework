#include "NuttyBodyActivationListener.h"
#include "Systems/ECS/NuttyEntity.h"
#include "Systems/ECS/NuttyECS.h"


Nutty::NuttyBodyActivationListener::NuttyBodyActivationListener(Nutty::NuttyECS* _ecs)
{
	ecs = _ecs;
}



void Nutty::NuttyBodyActivationListener::OnBodyActivated(const JPH::BodyID& inBodyID, JPH::uint64 inBodyUserData)
{
	//use user data to get the entity and get info for this object
	entt::entity ent = static_cast<entt::entity>(inBodyUserData);

	//Nutty::NuttyEntity* entity = ecs->Registry()->try_get<Nutty::NuttyEntity>(ent);
	Nutty::NuttyEntity* entity = ecs->GetComponent<NuttyEntity>(ent);

	if (entity)
	{
		std::cout << "Entity : " << entity->_name << " Activated In Physics World" << std::endl;
	}

}
void Nutty::NuttyBodyActivationListener::OnBodyDeactivated(const JPH::BodyID& inBodyID, JPH::uint64 inBodyUserData)
{
	//again use user data to get entity
	entt::entity ent = static_cast<entt::entity>(inBodyUserData);

	Nutty::NuttyEntity* entity = ecs->Registry()->try_get<Nutty::NuttyEntity>(ent);

	if (entity)
	{
		std::cout << "Entity : " << entity->_name << " Deactivated In Physics World" << std::endl;
	}

}
