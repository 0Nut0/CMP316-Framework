#include "GameCollisionHandler.h"
#include "Systems/ECS/ECS.h"
#include "PrivateInterfaces/INuttyPhysics.h"
#include "Components/PhysicsComponent.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
GameCollisionHandler::GameCollisionHandler(Nutty::NuttyECS* _ecs, Nutty::INuttyPhysics* _physics)
{
	ecs = _ecs;
	physics = _physics;
}
GameCollisionHandler::~GameCollisionHandler() 
{

}
void GameCollisionHandler::SetECS(Nutty::NuttyECS* _ecs) 
{
	ecs = _ecs;
}
constexpr uint32_t PackBits(JPH::ObjectLayer _a, JPH::ObjectLayer _b)
{
	//pack both layers into 32 bit int
	//shifting _a integer value down 16 to place _b in after it
	return static_cast<uint32_t>(_a << 16 | static_cast<uint32_t>(_b));
}
//called when 2 entities collide
void GameCollisionHandler::OnCollisionEnter(Nutty::NuttyEntity* _entity1, Nutty::NuttyEntity* _entity2) 
{
	//write game logic specific code here, i.e if player and enemy collided then player takes damage
	std::cout << "Entity : " << _entity1->_name << " AND : " << "Entity : " << _entity2->_name << " Collided" << std::endl;
	

	auto* p1 = ecs->Registry()->try_get<Nutty::NuttyPhysicsComponent>(_entity1->ent);
	auto* p2 = ecs->Registry()->try_get<Nutty::NuttyPhysicsComponent>(_entity1->ent);

	if (p1 && p2) 
	{
		//use 16 bit switch keys with a switch statement to dictate collision order
		switch (PackBits(p1->layer, p2->layer)) 
		{
		case PackBits(ObjectLayers::PLAYER , ObjectLayers::MOVING):
			break;
		}
	}
	
}

