#include "Box.h"

#include <Components/PhysicsComponent.h>

#include <Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/CollisionLayer.h>

void Box::Init() 
{
	NuttyGameObject::Init();
	//object init. setup resources and components

	system->nutty_ResourceManager->LoadCube("Box",entity,false);
	system->nutty_ResourceManager->LoadSingleTexture("Box", "DebugTexture.dds", false, Nutty::NuttyMaterialStage::ALBEDO);

	Nutty::TransformComponent* Transform = system->nutty_ECS->GetComponent<Nutty::TransformComponent>(entity);
	Transform->centreOrigin = true;


	Nutty::RenderInfoComponent* renderInfo = system->nutty_ECS->GetComponent<Nutty::RenderInfoComponent>(entity);
	renderInfo->shader = "DefaultShader";
	renderInfo->topology = Nutty::Topology::TRI_STRIP;
	renderInfo->visible = true;


	Nutty::NuttyPhysicsComponent* physicsComponent = system->nutty_ECS->AddComponent<Nutty::NuttyPhysicsComponent>(entity);
	physicsComponent->allowSleeping = false;
	physicsComponent->bodyShapeType = JPH::EShapeSubType::Box;
	physicsComponent->bodyType = JPH::EBodyType::RigidBody;
	physicsComponent->motionQuality = JPH::EMotionQuality::Discrete;
	physicsComponent->motionType = JPH::EMotionType::Dynamic;
	physicsComponent->convexRadius = 0.2f;
	physicsComponent->mass = 2.f;
	physicsComponent->gravityFactor = 1.f;
	physicsComponent->angularDamping = 0.5f;
	physicsComponent->linearDamping = 0.5f;
	physicsComponent->maxLinearVelocity = 10;
	physicsComponent->allowSleeping = false;
	physicsComponent->applyGyroscopicForce = true;
	physicsComponent->collisionLayer = Nutty::CollisionLayers::MOVING;
	physicsComponent->inertiaMultiplier = 1.f;
	physicsComponent->friction = 0.9f;
	physicsComponent->restitution = 0.1f;

	system->nutty_Transformer->SetEntityScale({ 1,1 ,1 }, entity);
	system->nutty_Transformer->SetEntityPosition({ 0,600,0 }, entity);
	system->nutty_Transformer->SetEntityRotation({ 0,30,0 }, entity);
	//create the physics body specifying its collision layer
	system->nutty_IPhysics->CreateBody(entity);


}

void Box::OnUpdate(float _dt)
{
}

void Box::OnCollisionEnter(entt::entity _other) 
{
	
}
