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

		if (transform->centreOrigin)
			transform->origin = glm::vec3(mesh->boundingBox.preScaledSize/2.f);//centre origin is half the diagonal size vector of the bounding volume

		//mesh->boundingBox.maxX = transform->origin.x + (mesh->boundingBox.size.x / 2.f);
		//mesh->boundingBox.minX = transform->origin.x;

		//mesh->boundingBox.maxY = transform->origin.y + (mesh->boundingBox.size.y / 2.f);
		//mesh->boundingBox.minY = transform->origin.y;

		//mesh->boundingBox.maxZ = transform->origin.z + (mesh->boundingBox.size.z / 2.f);
		//mesh->boundingBox.minZ = transform->origin.z;

		
		//mesh->boundingBox.maxX = transform->origin.x + (mesh->boundingBox.size.x / 2.f);
		//mesh->boundingBox.minX = transform->origin.x;

		//mesh->boundingBox.maxY = transform->origin.y + (mesh->boundingBox.size.y / 2.f);
		//mesh->boundingBox.minY = transform->origin.y;

		//mesh->boundingBox.maxZ = transform->origin.z + (mesh->boundingBox.size.z / 2.f);
		//mesh->boundingBox.minZ = transform->origin.z;



		//translate mesh to origin, calculate matrices
		transform->world = glm::identity<glm::mat4>();
		
		transform->world = glm::translate(transform->world, transform->position);
		transform->world = glm::translate(transform->world, transform->origin);

		//calculate matrices
		glm::mat4 rotation = glm::identity<glm::mat4>();
		glm::mat4 scale = glm::identity<glm::mat4>();

		rotation = glm::rotate(rotation, (2.f * acos(transform->orientation.w)), glm::axis(transform->orientation));

		scale = glm::scale(scale , transform->scale);

		//multiply matrices to produce final matrix then translate inverse of the origin back to world position
		transform->world = transform->world *  rotation * scale;

		glm::vec3 invOrigin = -transform->origin;
		transform->world = glm::translate(transform->world,invOrigin);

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
//if physics object. also updates the body position in simulation
void Nutty::NuttyTransformer::SetEntityPosition(glm::vec3 _position, NuttyEntity& _entity)
{
	NuttyPhysicsComponent* physicsComp = ecs->Registry()->try_get<NuttyPhysicsComponent>(_entity.ent);
	NuttyTransformComponent* transform = ecs->Registry()->try_get<NuttyTransformComponent>(_entity.ent);

	if(physics)
		physics->SetBodyPosition(_position, physicsComp);
}
//if physics object. also updates the body rotation in simulation
void Nutty::NuttyTransformer::SetEntityRotation(glm::vec3 _angles, NuttyEntity& _entity)
{
	NuttyPhysicsComponent* physicsComp = ecs->Registry()->try_get<NuttyPhysicsComponent>(_entity.ent);
	NuttyTransformComponent* transform = ecs->Registry()->try_get<NuttyTransformComponent>(_entity.ent);
	glm::quat _rotation = glm::quat(glm::radians(_angles));
	_rotation = glm::normalize(_rotation);
	transform->orientation = _rotation;

	if (physicsComp) 
	{
		physics->SetBodyRotation(_rotation, physicsComp);
	}
}
//if physics object. also updates the body scale in simulation
void Nutty::NuttyTransformer::SetEntityScale(glm::vec3 _scale, NuttyEntity& _entity)
{
	NuttyPhysicsComponent* physicsComp = ecs->Registry()->try_get<NuttyPhysicsComponent>(_entity.ent);
	NuttyTransformComponent* transform = ecs->Registry()->try_get<NuttyTransformComponent>(_entity.ent);

	if(physics)
		physics->SetBodyScale(_scale, physicsComp);
}


