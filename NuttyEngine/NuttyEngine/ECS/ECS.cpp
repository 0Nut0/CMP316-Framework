#include "ECS.h"

Nutty::NuttyECS::NuttyECS()
{

}

Nutty::NuttyECS::~NuttyECS()
{

}
void Nutty::NuttyECS::clear() 
{
	currentRegistry->clear();
}
void Nutty::NuttyECS::SetRegistry(entt::registry* _reg)
{
	currentRegistry = _reg;
}

Nutty::NuttyEntity Nutty::NuttyECS::create(std::string _name)
{
	//create the entity and add to the current registry
	NuttyEntity entity;
	entity._name = _name;
	entity.ent = currentRegistry->create();

	//add to tracking map 
	trackingMap[_name] = entity;

	
	return entity;

}

bool Nutty::NuttyECS::destroy(Nutty::NuttyEntity _entity)
{
	entt::entity ent = _entity.ent;

	//check if the entity actually exists
	if (currentRegistry->valid(ent)) 
	{
		currentRegistry->destroy(ent);
		return true;
	}
	return false;
}

Nutty::NuttyEntity Nutty::NuttyECS::Get(std::string _name) 
{
	return trackingMap[_name];
}
