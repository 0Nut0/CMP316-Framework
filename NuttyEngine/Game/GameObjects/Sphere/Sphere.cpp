#include "Sphere.h"

#include <Components/PhysicsComponent.h>

#include <Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/CollisionLayer.h>

void Sphere::Init()
{

	NuttyGameObject::Init();

	system->nutty_ResourceManager->LoadSphere("Sphere", entity, false);
	system->nutty_ResourceManager->LoadSingleTexture("Sphere", "DebugTexture.dds", false, Nutty::NuttyMaterialStage::ALBEDO);

	Nutty::NuttyTransformComponent* Transform = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);
	Transform->centreOrigin = true;


	Nutty::NuttyRenderInfoComponent* renderInfo = system->nutty_ECS->GetComponent<Nutty::NuttyRenderInfoComponent>(entity);
	renderInfo->shader = "DefaultShader";
	renderInfo->topology = Nutty::NuttyTopology::TRI_STRIP;
	renderInfo->visible = true;


	Nutty::NuttyPhysicsComponent* physicsComponent = system->nutty_ECS->AddComponent<Nutty::NuttyPhysicsComponent>(entity);
	physicsComponent->allowSleeping = false;
	physicsComponent->bodyShapeType = JPH::EShapeSubType::Sphere;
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
	physicsComponent->radius = 2.f;
	system->nutty_Transformer->SetEntityScale({ 1,1,1 }, entity);
	system->nutty_Transformer->SetEntityPosition({ 0,300,0 }, entity);
	system->nutty_Transformer->SetEntityRotation({ 0,0,0 }, entity);
	//create the physics body specifying its collision layer
	system->nutty_IPhysics->CreateBody(entity);


}

void Sphere::OnUpdate(float _dt)
{
}

void Sphere::OnCollisionEnter(entt::entity _other)
{

}
