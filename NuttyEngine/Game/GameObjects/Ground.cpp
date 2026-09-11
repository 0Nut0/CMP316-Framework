#include "Ground.h"

Ground::Ground(Nutty::NuttySystem* _system, const std::string& _name) : NuttyGameObject(_system,_name)
{
	//entity gets created 
}

Ground::~Ground()
{

}

void Ground::Init()
{
	NuttyGameObject::Init();
	//Nutty::NuttyTransformComponent* groundT = ecs->AddComponent<Nutty::NuttyTransformComponent>(*ground);
	//->LoadSingleTexture("Plane", "DebugTexture.dds", false, Nutty::NuttyMaterialStage::ALBEDO);
	//groundT->scale = { 500,500,500 };
	//groundT->position = { 0,0,0 };
	//groundT->centreOrigin = true;

	//Nutty::NuttyRenderInfoComponent* groundR = ecs->GetComponent<Nutty::NuttyRenderInfoComponent>(*ground);
	//groundR->topology = Nutty::NuttyTopology::TRI_STRIP;
	//nutty_System->nutty_ResourceManager->LoadPlane("Plane", 50, 50, *ground);
	//add any components to this objects entity

	//ecs->AddComponent<Nutty::NuttyTransformComponent>(entity.ent);




}

void Ground::OnUpdate(float _dt)
{
	NuttyGameObject::OnUpdate(_dt);

}

void Ground::OnCollisionEnter(entt::entity _other)
{
	NuttyGameObject::OnCollisionEnter(_other);
}
