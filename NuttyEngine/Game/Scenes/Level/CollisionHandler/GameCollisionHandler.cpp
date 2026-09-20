#include "GameCollisionHandler.h"
#include "SharedInterfaces/NuttyIECS.h"
#include "PrivateInterfaces/INuttyPhysics.h"
#include "Components/PhysicsComponent.h"
#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "Systems/ECS/NuttyEntity.h"
#include <iostream>
GameCollisionHandler::GameCollisionHandler(Nutty::INuttyECS* _ecs, Nutty::INuttyPhysics* _physics)
{
	ecs = _ecs;
	physics = _physics;
}
GameCollisionHandler::~GameCollisionHandler() 
{

}
void GameCollisionHandler::SetECS(Nutty::INuttyECS* _ecs) 
{
	ecs = _ecs;
}

//called when 2 entities collide
void GameCollisionHandler::OnCollisionEnter(Nutty::NuttyEntity* _entity1, Nutty::NuttyEntity* _entity2) 
{
	//write game logic specific code here, i.e if player and enemy collided then player takes damage
	//std::cout << "Entity : " << _entity1->_name << " AND : " << "Entity : " << _entity2->_name << " Collided" << std::endl;

	//auto* p1 = ecs->GetComponent<Nutty::NuttyPhysicsComponent>(*_entity1);
	//auto* p2 = ecs->GetComponent<Nutty::NuttyPhysicsComponent>(*_entity2);

	//if (p1 && p2) 
	//{
	//	//use 16 bit switch keys with a switch statement to dictate collision order
	//	switch (Nutty::CompactToSingleInt(p1->layer, p2->layer))
	//	{
	//	case Nutty::CompactToSingleInt(ObjectLayers::PLAYER , ObjectLayers::MOVING):
	//		std::cout << "\rPlayer collided with MOVING object" << std::endl << std::flush;
	//		break;
	//	case Nutty::CompactToSingleInt(ObjectLayers::PLAYER,ObjectLayers::GROUND):
	//		std::cout << "\rPlayer collided with GROUND object" << std::endl << std::flush;
	//		break;
	//	case Nutty::CompactToSingleInt(ObjectLayers::PLAYER,ObjectLayers::ENEMY):
	//		std::cout << "Player collided with ENEMY object" << std::endl << std::flush;
	//		break;
	//	}
	//}
	
}
