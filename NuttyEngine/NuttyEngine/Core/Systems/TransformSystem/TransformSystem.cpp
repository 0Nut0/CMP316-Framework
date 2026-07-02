#include "TransformSystem.h"
#include "Systems/ECS/NuttyECS.h"
#include "Components/TransformComponent.h"
#include "Systems/MeshSytem/BoundingBox.h"
#include "glm/gtc/matrix_transform.hpp"
#include "Systems/PhysicsSystem/PhysicsSystem.h"
#include "Components/PhysicsComponent.h"
#include "ResourceManager/ResourceManager.h"
#include "Systems/ECS/NuttyEntity.h"
#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/matrix_decompose.hpp"
#include "Components/ResourceInfoComponent.h"
#include "Components/CameraComponent.h"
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

	NuttyTransformComponent* transform = ecs->GetComponent<NuttyTransformComponent>(_entity);
	NuttyResourceInfoComponent* resourceInfo = ecs->GetComponent<NuttyResourceInfoComponent>(_entity);
	NuttyMesh* mesh = nullptr;

	if (!transform)
		return;

	//needed if player or camera
	transform->forward.x = -sin(transform->rotationAngles.y) * cos(transform->rotationAngles.x);
	transform->forward.y = sin(transform->rotationAngles.x);
	transform->forward.z = cos(transform->rotationAngles.y) * cos(transform->rotationAngles.x);

	transform->forward = glm::normalize(transform->forward);

	transform->right = glm::cross(transform->forward, transform->up);

	transform->right = glm::normalize(transform->right);

	transform->forward = glm::normalize(transform->forward);

	if (transform->isCamera)//early exit if a camera
		return;
	
	if (resourceInfo)
		mesh = resourceManager->GetModel(resourceInfo->resourceID)->GetPtr();

	if (mesh && transform) 
	{
		//update size vector with scale, then update bounding box values
		mesh->boundingBox.size *= transform->scale;

		if (transform->centreOrigin)
			transform->origin = mesh->boundingBox.centre;

		mesh->boundingBox.maxX = transform->origin.x + (mesh->boundingBox.size.x / 2.f);
		mesh->boundingBox.minX = transform->origin.x;

		mesh->boundingBox.maxY = transform->origin.y + (mesh->boundingBox.size.y / 2.f);
		mesh->boundingBox.minY = transform->origin.y;

		mesh->boundingBox.maxZ = transform->origin.z + (mesh->boundingBox.size.z / 2.f);
		mesh->boundingBox.minZ = transform->origin.z;

		
		mesh->boundingBox.maxX = transform->origin.x + (mesh->boundingBox.size.x / 2.f);
		mesh->boundingBox.minX = transform->origin.x;

		mesh->boundingBox.maxY = transform->origin.y + (mesh->boundingBox.size.y / 2.f);
		mesh->boundingBox.minY = transform->origin.y;

		mesh->boundingBox.maxZ = transform->origin.z + (mesh->boundingBox.size.z / 2.f);
		mesh->boundingBox.minZ = transform->origin.z;

	
		//calculate matrices, if there is a parent, then get their transform and add it
		glm::mat4 rotation = glm::identity<glm::mat4>();
		glm::mat4 scale = glm::identity<glm::mat4>();
		glm::mat4 translation = glm::identity<glm::mat4>();

		NuttyTransformComponent accumulatedTransform = GetParentTransform(&_entity);
		//calculate rotation and scale
		//translate to position then subtract the origin
		
		rotation = glm::mat4_cast(accumulatedTransform.orientation);
		scale = glm::scale(glm::identity<glm::mat4>(), accumulatedTransform.scale);
		translation = glm::translate(translation, accumulatedTransform.position);
		translation = glm::translate(translation, transform->origin);

		
		//translate positive the origin to restore world position
		transform->world = translation * rotation * scale;
		transform->world = glm::translate(transform->world, -transform->origin);

		//while theres a valid parent

		
	}
}

Nutty::NuttyTransformComponent Nutty::NuttyTransformer::GetParentTransform(NuttyEntity* _entity)
{
	//Nutty::NuttyTransformComponent* transform = ecs->GetComponent<Nutty::NuttyTransformComponent>(_entity);
	Nutty::NuttyTransformComponent current = *ecs->GetComponent<Nutty::NuttyTransformComponent>(*_entity);
	NuttyEntity* parent = ecs->GetComponent<NuttyEntity>(_entity->parent);

	if (parent) 
	{
		Nutty::NuttyTransformComponent transform = GetParentTransform(parent);

		//accumulate transform
		current.position += transform.position;
		current.rotationAngles += transform.rotationAngles;
		current.scale *= transform.scale;

		return current;
	}

	return current;
}

//NuttyTransformComponent* Nutty::NuttyTransformer::GetParentTransform(NuttyEntity& _parent)
//{
//
//}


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

	NuttyPhysicsComponent* physicsComp = ecs->GetComponent<NuttyPhysicsComponent>(_entity);
	NuttyTransformComponent* transform = ecs->GetComponent<NuttyTransformComponent>(_entity);

	if(physics)
		physics->SetBodyPosition(_position, physicsComp);
}
//if physics object. also updates the body rotation in simulation
void Nutty::NuttyTransformer::SetEntityRotation(glm::vec3 _angles, NuttyEntity& _entity)
{
	NuttyPhysicsComponent* physicsComp = ecs->GetComponent<NuttyPhysicsComponent>(_entity);
	NuttyTransformComponent* transform = ecs->GetComponent<NuttyTransformComponent>(_entity);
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
	NuttyPhysicsComponent* physicsComp = ecs->GetComponent<NuttyPhysicsComponent>(_entity);
	NuttyTransformComponent* transform = ecs->GetComponent<NuttyTransformComponent>(_entity);

	if(physics)
		physics->SetBodyScale(_scale, physicsComp);
}

void Nutty::NuttyTransformer::MakeEntityParentOf(NuttyEntity* _parent, NuttyEntity* _child)
{
	//if child is a camera then stop movement, only the parent should be allowed to move on input
	NuttyCameraComponent* camera = ecs->GetComponent<NuttyCameraComponent>(*_child);
	if (camera)
	{
		camera->freeCamMode = false;
	}
	_child->parent = _parent->ent;
}

void Nutty::NuttyTransformer::RemoveEntityParent(NuttyEntity* _child)
{
	_child->parent = entt::null;
}


