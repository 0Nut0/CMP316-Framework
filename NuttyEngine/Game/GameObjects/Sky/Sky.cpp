#include "Sky.h"

void Sky::Init()
{
	//register components for a flipped sphere without depth
	NuttyGameObject::Init();

	system->nutty_ResourceManager->LoadSphere("Sky", entity, true);
	system->nutty_ResourceManager->LoadSingleTexture("Sky", "Sky.dds", false, Nutty::NuttyMaterialStage::ALBEDO);

	//diable depth
	Nutty::RenderInfoComponent* renderInfo = system->nutty_ECS->GetComponent<Nutty::RenderInfoComponent>(entity);
	renderInfo->depth = false;

	system->nutty_Transformer->SetEntityScale({ 1,1,1 }, entity);
	//create the physics body specifying its collision layer




}

void Sky::OnUpdate(float _dt)
{
	NuttyGameObject::OnUpdate(_dt);
}

void Sky::OnCollisionEnter(entt::entity _other)
{
	
}
