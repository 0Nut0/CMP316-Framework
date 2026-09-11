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

	system->nutty_ResourceManager->LoadPlane("Ground", 20, 20, entity);
	system->nutty_ResourceManager->LoadSingleTexture("Ground", "DebugTexture.dds", false, Nutty::NuttyMaterialStage::ALBEDO);

	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);

	transformComponent->centreOrigin = true;
	transformComponent->position = { 0.f,-10.f,0.f };
	transformComponent->scale = { 1000.f,1000.f,1000.f };
	
	Nutty::NuttyRenderInfoComponent* renderInfo = system->nutty_ECS->GetComponent<Nutty::NuttyRenderInfoComponent>(entity);
	renderInfo->shader = "DefaultShader";
	renderInfo->topology = Nutty::NuttyTopology::TRI_STRIP;
	renderInfo->visible = true;	


}

void Ground::OnUpdate(float _dt)
{
	NuttyGameObject::OnUpdate(_dt);

	Nutty::NuttyTransformComponent* transformComponent = system->nutty_ECS->GetComponent<Nutty::NuttyTransformComponent>(entity);

	

}

void Ground::OnCollisionEnter(entt::entity _other)
{
	NuttyGameObject::OnCollisionEnter(_other);
}
