#include "Ground.h"
#include "Components/PhysicsComponent.h"

#include "Collision/CollisionLayers.h"
#include "Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/CollisionLayer.h"
Ground::Ground(const std::string& _name, Nutty::NuttySystem* _system) : NuttyGameObject(_system,_name)
{
	//entity gets created 

}

Ground::~Ground()
{

}

void Ground::Init()
{
	NuttyGameObject::Init();

	system->nutty_ResourceManager->LoadPlane("Ground", 10, 10, entity);
	system->nutty_ResourceManager->LoadSingleTexture("Ground", "DebugTexture.dds", false, Nutty::NuttyMaterialStage::ALBEDO);

	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);

	transformComponent->centreOrigin = true;
	transformComponent->position = { 0.f,-10.f,0.f };
	transformComponent->scale = { 2000.f,1.f,2000.f };
	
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
	system->nutty_IPhysics->AddLayer(Nutty::CollisionLayers::GROUND, &data, false);

	//also pass it along to physics system so it knows what object layer the body has. will look for a way to integrate this into the above function
	physicsComponent->collisionLayer = Nutty::CollisionLayers::GROUND;
	
	system->nutty_IPhysics->CreateBody(entity, 0.0001f, Nutty::CollisionLayers::GROUND);


}

void Ground::OnUpdate(float _dt)
{
	NuttyGameObject::OnUpdate(_dt);


	

}

void Ground::OnCollisionEnter(entt::entity _other)
{
	NuttyGameObject::OnCollisionEnter(_other);

	
}
