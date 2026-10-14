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

	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);
	transformComponent->rotationAngles = { 90.f, 0.f, 0.f };
	transformComponent->scale = { 100.f,1.f,500.f };

	Nutty::NuttyTransformComponent* worldTransformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(worldTransformEntity);
	worldTransformComponent->centreOrigin = true;
	worldTransformComponent->position = { 0.f,100.f,0.f };
	worldTransformComponent->scale = { 1.f,1.f,1.f };

	Nutty::NuttyRenderInfoComponent* renderInfo = system->nutty_ECS->GetComponent<Nutty::NuttyRenderInfoComponent>(entity);
	renderInfo->shader = "DefaultShader";
	renderInfo->topology = Nutty::NuttyTopology::TRI_STRIP;
	renderInfo->visible = true;


	Nutty::NuttyPhysicsComponent* physicsComponent = system->nutty_ECS->AddComponent<Nutty::NuttyPhysicsComponent>(entity);
	physicsComponent->allowSleeping = false;
	physicsComponent->bodyShape = JPH::EShapeSubType::Plane;
	physicsComponent->bodyType = JPH::EBodyType::RigidBody;
	physicsComponent->motionQuality = JPH::EMotionQuality::Discrete;
	physicsComponent->motionType = JPH::EMotionType::Static;


	Nutty::CollisionLayerData data;


	//specifying collision behaviour in order of ObjectLayer : Behaviour agains other objects of that layer : Ignore or overlap or block
	data.IgnoreOverlapBlock[static_cast<size_t>(Nutty::CollisionLayers::PLAYER)] = { false,false,true };


	//passing the data along and specifying the layer of this object
	system->nutty_IPhysics->AddLayer(Nutty::CollisionLayers::WALL, &data, false);

	//also pass it along to physics system so it knows what object layer the body has. will look for a way to integrate this into the above function
	physicsComponent->collisionLayer = Nutty::CollisionLayers::WALL;

	system->nutty_IPhysics->CreateBody(entity, 0.0001f, Nutty::CollisionLayers::WALL);



}

void Wall::OnUpdate(float _dt)
{

}

void Wall::OnCollisionEnter(entt::entity _other)
{

}
