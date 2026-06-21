#include "TransformSystem.h"
#include "Systems/ECS/ECS.h"
#include "Components/TransformComponent.h"
#include "Systems/MeshSytem/BoundingBox.h"
#include "glm/gtc/matrix_transform.hpp"
#include "Systems/PhysicsSystem/PhysicsSystem.h"
#include "Components/PhysicsComponent.h"
#include "ResourceManager/ResourceManager.h"
Nutty::NuttyTransformer::NuttyTransformer(NuttyECS* _ecs, NuttyPhysics* _physics, NuttyResourceManager*_resourceManager)
{
	ecs = _ecs;
	physics = _physics;
	resourceManager = _resourceManager;
}

Nutty::NuttyTransformer::~NuttyTransformer()
{
}

void Nutty::NuttyTransformer::Init()
{
}

void Nutty::NuttyTransformer::UpdateLocalTransform(NuttyEntity& _entity)
{
	//update bounding box and world matrix
	//Nutty::NuttyMesh* mesh = ecs->Registry()->try_get<NuttyMesh>(_entity.ent);
	NuttyTransformComponent* transform = ecs->Registry()->try_get<NuttyTransformComponent>(_entity.ent);
	NuttyResourceInfoComponent* resourceInfo = ecs->Registry()->try_get<NuttyResourceInfoComponent>(_entity.ent);
	NuttyMesh* mesh = nullptr;
	if (resourceInfo)
		mesh = resourceManager->GetModel(resourceInfo->resourceID)->GetPtr();

	if (mesh && transform) 
	{
		//update size vector with scale, then update bounding box values
		mesh->boundingBox.size *= transform->scale;

		mesh->boundingBox.maxX = transform->origin.x + (mesh->boundingBox.size.x / 2.f);
		mesh->boundingBox.minX = transform->origin.x;

		mesh->boundingBox.maxY = transform->origin.y + (mesh->boundingBox.size.y / 2.f);
		mesh->boundingBox.minY = transform->origin.y;

		mesh->boundingBox.maxZ = transform->origin.z + (mesh->boundingBox.size.z / 2.f);
		mesh->boundingBox.minZ = transform->origin.z;

		//translate mesh to origin, calculate matrices

		transform->world = glm::identity<glm::mat4>();
		//transform->world = glm::translate(transform->world, transform->position) * glm::rotate(transform->world,2.f* acos(transform->rotation.w),glm::axis(transform->rotation)) * glm::scale(transform->world, transform->scale);
		transform->world = glm::translate(transform->world, transform->position) * glm::scale(transform->world, transform->scale);

		//translate back

	}





	

}



void Nutty::NuttyTransformer::Update(float _dt)
{
	entt::registry* reg = ecs->Registry();

	auto view = reg->view<Nutty::NuttyEntity>();

	for (auto it : view) 
	{
		Nutty::NuttyEntity ent = view.get<Nutty::NuttyEntity>(it);

		UpdateLocalTransform(ent);
	
	}
}

//use if the object has physics enabled
void Nutty::NuttyTransformer::SetEntityPosition(glm::vec3 _position, NuttyEntity& _entity)
{
	NuttyPhysicsComponent* physicsComp = ecs->Registry()->try_get<NuttyPhysicsComponent>(_entity.ent);
	physics->SetBodyPosition(_position, physicsComp);
}
//use if the object has physics enabled
void Nutty::NuttyTransformer::SetEntityRotation(glm::vec3 _rotation, NuttyEntity& _entity)
{
	NuttyPhysicsComponent* physicsComp = ecs->Registry()->try_get<NuttyPhysicsComponent>(_entity.ent);
	physics->SetBodyPosition(_rotation, physicsComp);

}
//use if the object has physics enabled
void Nutty::NuttyTransformer::SetEntityScale(glm::vec3 _scale, NuttyEntity& _entity)
{
	NuttyPhysicsComponent* physicsComp = ecs->Registry()->try_get<NuttyPhysicsComponent>(_entity.ent);
	physics->SetBodyScale(_scale, physicsComp);
}
