#include "NuttyBodyActivationListener.h"

Nutty::NuttyBodyActivationListener::NuttyBodyActivationListener(entt::registry* _reg)
{
	currentRegistry = _reg;
}



void Nutty::NuttyBodyActivationListener::OnBodyActivated(const JPH::BodyID& inBodyID, JPH::uint64 inBodyUserData)
{
	//use user data to get the entity and get info for this object
	entt::entity ent = static_cast<entt::entity>(inBodyUserData);

	Nutty::NuttyEntity* entity = currentRegistry->try_get<Nutty::NuttyEntity>(ent);

	if (entity)
	{
		std::cout << "Entity : " << entity->_name << " Activated In Physics World" << std::endl;
	}

}
void Nutty::NuttyBodyActivationListener::OnBodyDeactivated(const JPH::BodyID& inBodyID, JPH::uint64 inBodyUserData)
{
	//again use user data to get entity
	entt::entity ent = static_cast<entt::entity>(inBodyUserData);

	Nutty::NuttyEntity* entity = currentRegistry->try_get<Nutty::NuttyEntity>(ent);

	if (entity)
	{
		std::cout << "Entity : " << entity->_name << " Deactivated In Physics World" << std::endl;
	}

}
