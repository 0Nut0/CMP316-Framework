#include "Wall.h"
#include "Systems/ECS/NuttyEntity.h"
#include "Components/PhysicsComponent.h"

#include "Collision/CollisionLayers.h"
#include "Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/CollisionLayer.h"
void Wall::Init()
{
	//create another entity, the main transform should be the actual wall orientation and the other controls the world orientation

	NuttyGameObject::Init();

	system->nutty_ResourceManager->LoadPlane("Wall", 10, 10, entity);
	system->nutty_ResourceManager->LoadSingleTexture("Wall", "DebugTexture.dds", false, Nutty::NuttyMaterialStage::ALBEDO);


	Nutty::NuttyRenderInfoComponent* renderInfo = system->nutty_ECS->GetComponent<Nutty::NuttyRenderInfoComponent>(entity);
	renderInfo->shader = "DefaultShader";
	renderInfo->topology = Nutty::NuttyTopology::TRI_STRIP;
	renderInfo->visible = true;


	Nutty::NuttyPhysicsComponent* physicsComponent = system->nutty_ECS->AddComponent<Nutty::NuttyPhysicsComponent>(entity);
	physicsComponent->allowSleeping = false;
	physicsComponent->bodyShapeType = JPH::EShapeSubType::Plane;
	physicsComponent->bodyType = JPH::EBodyType::RigidBody;
	physicsComponent->motionQuality = JPH::EMotionQuality::LinearCast;
	physicsComponent->motionType = JPH::EMotionType::Static;
	physicsComponent->collisionLayer = Nutty::CollisionLayers::WALL;
	physicsComponent->convexRadius = 0.01f;

	system->nutty_IPhysics->CreateBody(entity);


	system->nutty_Transformer->SetEntityScale({ 1000,1,1000 }, entity, false);
	system->nutty_Transformer->SetEntityPosition({ 0,500,0 }, entity, false);

	//applies local rotation of 90 deg
	system->nutty_Transformer->SetEntityRotation({ 90,0,0 }, entity, true);
	
}

void Wall::OnUpdate(float _dt)
{

}

void Wall::OnCollisionEnter(entt::entity _other)
{
	
}
