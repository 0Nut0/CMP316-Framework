#include "Ground.h"
#include "Components/PhysicsComponent.h"

#include "Collision/CollisionLayers.h"
#include "Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/CollisionLayer.h"

void Ground::Init()
{
	NuttyGameObject::Init();

	system->nutty_ResourceManager->LoadPlane("Ground", 10, 10, entity);
	system->nutty_ResourceManager->LoadSingleTexture("Ground", "DebugTexture.dds", false, Nutty::NuttyMaterialStage::ALBEDO);

	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);

	transformComponent->centreOrigin = true;
	transformComponent->position = { 0.f,0.f,0.f };
	transformComponent->scale = { 2.f,1.f,2.f };
	
	Nutty::NuttyRenderInfoComponent* renderInfo = system->nutty_ECS->GetComponent<Nutty::NuttyRenderInfoComponent>(entity);
	renderInfo->shader = "DefaultShader";
	renderInfo->topology = Nutty::NuttyTopology::TRI_STRIP;
	renderInfo->visible = true;	


	Nutty::NuttyPhysicsComponent* physicsComponent = system->nutty_ECS->AddComponent<Nutty::NuttyPhysicsComponent>(entity);
	physicsComponent->allowSleeping = false;
	physicsComponent->bodyShapeType = JPH::EShapeSubType::Plane;
	physicsComponent->bodyType = JPH::EBodyType::RigidBody;
	physicsComponent->motionQuality = JPH::EMotionQuality::Discrete;
	physicsComponent->motionType = JPH::EMotionType::Static;
	physicsComponent->collisionLayer = Nutty::CollisionLayers::GROUND;
	physicsComponent->convexRadius = 0.01f;
	physicsComponent->friction = 0.9f;
	system->nutty_IPhysics->CreateBody(entity);


}

void Ground::OnUpdate(float _dt)
{
	NuttyGameObject::OnUpdate(_dt);


	

}

void Ground::OnCollisionEnter(entt::entity _other)
{
	NuttyGameObject::OnCollisionEnter(_other);

	
}
