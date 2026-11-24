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



void Nutty::NuttyTransformer::UpdateTransform(NuttyEntity& _entity)
{
	//update bounding box and world matrix

	NuttyTransformComponent* transform = ecs->GetComponent<NuttyTransformComponent>(_entity);
	NuttyResourceInfoComponent* resourceInfo = ecs->GetComponent<NuttyResourceInfoComponent>(_entity);
	NuttyMesh* mesh = nullptr;

	

	if (!transform)
		return;

	//needed if player or camera


	
	if (resourceInfo)
		mesh = resourceManager->GetModel(resourceInfo->resourceID)->GetPtr();

	if (mesh ) 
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
	}





	//calculate matrices, if there is a parent, then get their transform and add it
	glm::mat4 rotation = glm::identity<glm::mat4>();
	glm::mat4 scale = glm::identity<glm::mat4>();
	glm::mat4 translation = glm::identity<glm::mat4>();



	float pitch = transform->rotationAngles.x;
	float yaw = transform->rotationAngles.y;

	transform->forward.x = sin(yaw) * cos(pitch);
	transform->forward.y = sin(pitch);
	transform->forward.z = -cos(pitch) * cos(yaw);


	transform->forward = glm::normalize(transform->forward);

	transform->right = glm::cross(transform->up, transform->forward);

	transform->right = glm::normalize(transform->right);


	NuttyTransformComponent accumulatedTransform = GetParentTransform(&_entity);

	if (!transform->isCamera) 
	{
		
		//construct new rotation quaternion on acumulated rotation

		glm::quat _rotation = glm::quat(accumulatedTransform.rotationAngles);
		_rotation = glm::normalize(_rotation);
		

		rotation = glm::mat4_cast(_rotation);
		scale = glm::scale(glm::identity<glm::mat4>(), accumulatedTransform.scale);
		translation = glm::translate(translation, accumulatedTransform.position);
		translation = glm::translate(translation, transform->origin);
		


		//translate positive the origin to restore world position
		transform->world = translation * rotation * scale;
		transform->world = glm::translate(transform->world, -transform->origin);

		if (_entity.transformUpdated)
		{
			_entity.transformUpdated = false;
			//update physics with new information
			physics->SetBodyPosition(accumulatedTransform.position,_entity);
			physics->SetBodyRotation(accumulatedTransform.orientation, _entity);
			physics->SetBodyScale(accumulatedTransform.scale, _entity);

		}


	}
	else 
	{
		transform->view = glm::lookAtLH(accumulatedTransform.position, transform->forward + accumulatedTransform.position, transform->up);
		transform->viewNoPosition = glm::lookAtLH(accumulatedTransform.position, transform->forward, transform->up);
	}
}




Nutty::NuttyTransformComponent Nutty::NuttyTransformer::GetParentTransform(NuttyEntity* _entity)
{
	Nutty::NuttyTransformComponent current = *ecs->GetComponent<Nutty::NuttyTransformComponent>(*_entity);
	NuttyEntity* parent = ecs->GetComponent<NuttyEntity>(current.parent);
	NuttyTransformComponent newTransform;
	if (parent) 
	{
		Nutty::NuttyTransformComponent transform = GetParentTransform(parent);

		//accumulate transform
		//current.position += transform.position + current.localPosition;
		//current.rotationAngles += transform.rotationAngles + current.localRotationAngles;
		//current.scale *= transform.scale * current.localScale;

		newTransform.position = transform.position + (current.position + current.localPosition);
		newTransform.rotationAngles = transform.rotationAngles + (current.rotationAngles + current.localRotationAngles);
		newTransform.scale *= transform.scale * (current.scale *  current.localScale);
		

		return newTransform;
	}

	//return local transform to be applied to global transform

	//current.position += current.localPosition;
	//current.localRotationAngles += current.localRotationAngles;
	//current.scale *= current.localScale;
	
	newTransform.position = current.position + current.localPosition;
	newTransform.rotationAngles = (current.rotationAngles + current.localRotationAngles);
	newTransform.scale = current.scale * current.localScale;

	return newTransform;
}

void Nutty::NuttyTransformer::Update(float _dt)
{
	entt::registry* reg = ecs->Registry();

	auto view = reg->view<Nutty::NuttyEntity, Nutty::NuttyTransformComponent>();

	for (auto [entity , nuttyEntity,transform] : view.each())
	{
		UpdateTransform(nuttyEntity);
	}
}
//if physics object. also updates the body position in simulation
void Nutty::NuttyTransformer::SetEntityPosition(glm::vec3 _position, NuttyEntity& _entity, bool _localChange)
{
	NuttyPhysicsComponent* physicsComp = ecs->GetComponent<NuttyPhysicsComponent>(_entity);
	NuttyTransformComponent* transform = ecs->GetComponent<NuttyTransformComponent>(_entity);
	NuttyEntity* entity = ecs->GetComponent<NuttyEntity>(_entity);


	if (transform && physicsComp)
	{
		if (_localChange) 
		{
			transform->localPosition = _position;
		}
		else 
		{
			transform->position = _position;	
		}
		transform->hasUpdated = true;
		entity->transformUpdated = true;
		//physics->SetBodyPosition(_position, physicsComp);
	}
}
//if physics object. also updates the body rotation in simulation
void Nutty::NuttyTransformer::SetEntityRotation(glm::vec3 _angles, NuttyEntity& _entity, bool _localChange)
{
	NuttyPhysicsComponent* physicsComp = ecs->GetComponent<NuttyPhysicsComponent>(_entity);
	NuttyTransformComponent* transform = ecs->GetComponent<NuttyTransformComponent>(_entity);
	NuttyEntity* entity = ecs->GetComponent<NuttyEntity>(_entity);
	glm::quat _rotation = glm::quat(glm::radians(_angles));
	_rotation = glm::normalize(_rotation);
	
	if (transform && physicsComp) 
	{
		if (_localChange) 
		{
			transform->localRotationAngles = _angles;
			transform->localOrientation = _rotation;
		}
		else 
		{
			transform->rotationAngles = _angles;
			transform->orientation = _rotation;
		}
		entity->transformUpdated = true;
	}
}
//if physics object. also updates the body scale in simulation
void Nutty::NuttyTransformer::SetEntityScale(glm::vec3 _scale, NuttyEntity& _entity, bool _localChange)
{
	NuttyPhysicsComponent* physicsComp = ecs->GetComponent<NuttyPhysicsComponent>(_entity);
	NuttyTransformComponent* transform = ecs->GetComponent<NuttyTransformComponent>(_entity);

	NuttyEntity* entity = ecs->GetComponent<NuttyEntity>(_entity);

	if (transform && physicsComp)
	{
		if (_localChange) 
		{
			transform->localScale = _scale;
		}
		else 
		{
			transform->scale = _scale;
		}
		
		entity->transformUpdated = true;
		//physics->SetBodyScale(_scale, physicsComp);
	}
}

void Nutty::NuttyTransformer::MakeEntityParentOf(const NuttyEntity& _parent, const NuttyEntity& _child)
{
	//if child is a camera then stop movement, only the parent should be allowed to move on input
	NuttyCameraComponent* camera = ecs->GetComponent<NuttyCameraComponent>(_child);
	NuttyPhysicsComponent* physics = ecs->GetComponent<NuttyPhysicsComponent>(_child);
	if (camera)
	{
		camera->freeCamMode = false;
	}

	if (physics) 
	{
		physics->motionType = JPH::EMotionType::Kinematic;
		//call physics to reset the bodies state to apply changes
	}

	if (_parent.ent !=entt::null && _child.ent != entt::null) 
	{
		NuttyEntity* parent = ecs->GetComponent<Nutty::NuttyEntity>(_parent);
		NuttyTransformComponent* child = ecs->GetComponent<Nutty::NuttyTransformComponent>(_child);

		child->parent = *parent;
	}

	//_child->parent = _parent->ent;
}

void Nutty::NuttyTransformer::RemoveEntityParent(NuttyEntity* _child)
{
	_child->parent = entt::null;
}


