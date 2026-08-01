#include "NuttyECS.h"
#include "NuttyEntity.h"
#include "Components/CameraComponent.h"
#include "Components/TransformComponent.h"
#include "Components/RenderInfoComponent.h"
#include "Components/ResourceInfoComponent.h"
#include "Components/PhysicsComponent.h"
#include "Components/NuttyPlayerComponent.h"
using namespace entt::literals;

namespace Nutty
{
	NuttyECS::NuttyECS()
	{
	}
	NuttyECS::~NuttyECS()
	{
	}
	void NuttyECS::Init()
	{
		//register Types for each engine component with the entt::meta reflection system
		//this will allow for components created at runtime using the ECS interface to be attached to the entity in the correct storage using the hashed ID of the compile time template type.
		//This allows for a interfaceable ecs while still allowing the dev to use template types for their own components
		//replace entt context with custom one as i can pass it around using the ecs
		meta = new entt::meta_ctx();
		entt::meta_ctx& current = entt::locator<entt::meta_ctx>::value_or();
		std::swap<entt::meta_ctx>(current,*meta);


		//NuttyEntity
		entt::meta<NuttyEntity>().type(entt::type_id<NuttyEntity>().hash())
			.data<&NuttyEntity::_name>("Name"_hs)
			.data<&NuttyEntity::ent>("entity ID"_hs)
			.ctor<std::string, entt::entity>();

		//transform component
		entt::meta<NuttyTransformComponent>().type(entt::type_id<NuttyTransformComponent>().hash())
			.data<&NuttyTransformComponent::position>("position"_hs)
			.data<&NuttyTransformComponent::rotationAngles>("rotationAngles"_hs)
			.data<&NuttyTransformComponent::orientation>("oreintation"_hs)
			.data<&NuttyTransformComponent::scale>("scaleMatrix"_hs)
			.data<&NuttyTransformComponent::world>("worldMatrix"_hs)
			.data<&NuttyTransformComponent::origin>("origin"_hs)
			.data<&NuttyTransformComponent::forward>("forwardVector"_hs)
			.data<&NuttyTransformComponent::up>("upVector"_hs)
			.data<&NuttyTransformComponent::right>("rightVector"_hs)
			.data<&NuttyTransformComponent::view>("view"_hs)
			.data<&NuttyTransformComponent::isCamera>("isCamera"_hs)
			.data<&NuttyTransformComponent::centreOrigin>("centreOrigin"_hs)
			.data<&NuttyTransformComponent::isValid>("isValid"_hs)
			.ctor<glm::vec3, glm::vec3, glm::quat, glm::vec3, glm::mat4, glm::vec3, glm::vec3, glm::vec3, glm::vec3,glm::mat4, bool,bool,bool>();

		//camera component
		entt::meta<NuttyCameraComponent>().type(entt::type_id<NuttyCameraComponent>().hash())
			.data<&NuttyCameraComponent::moveDir>("moveDirection"_hs)
			.data<&NuttyCameraComponent::view>("view"_hs)
			.data<&NuttyCameraComponent::sensitivity>("sensitivity"_hs)
			.data<&NuttyCameraComponent::moveSpeed>("moveSpeed"_hs)
			.data<&NuttyCameraComponent::isActive>("isActive"_hs)
			.data<&NuttyCameraComponent::freeCamMode>("freeCamMode"_hs)
			.ctor<glm::vec3, glm::mat4, float, float, bool, bool>();


		//playerComponent
		entt::meta<NuttyPlayerComponent>().type(entt::type_id<NuttyPlayerComponent>().hash())
			.data<&NuttyPlayerComponent::Health>("Health"_hs)
			.data<&NuttyPlayerComponent::jump>("jump"_hs)
			.data<&NuttyPlayerComponent::jumpForce>("jumpForce"_hs)
			.data<&NuttyPlayerComponent::moveDir>("moveDir"_hs)
			.data<&NuttyPlayerComponent::moveSpeed>("moveSpeed"_hs)
			.data<&NuttyPlayerComponent::state>("state"_hs)
			.ctor<float, bool, float, glm::vec3, float,PlayerState>();


		//physics Component
		entt::meta<NuttyPhysicsComponent>().type(entt::type_id<NuttyPhysicsComponent>().hash())
			.data<&NuttyPhysicsComponent::bodyType>("bodyType"_hs)
			.data<&NuttyPhysicsComponent::bodyShape>("bodyShape"_hs)
			.data<&NuttyPhysicsComponent::motionQuality>("motionQuality"_hs)
			.data<&NuttyPhysicsComponent::motionType>("motionType"_hs)
			.data<&NuttyPhysicsComponent::mass>("mass"_hs)
			.data<&NuttyPhysicsComponent::friction>("friction"_hs)
			.data<&NuttyPhysicsComponent::restitution>("restitution"_hs)
			.data<&NuttyPhysicsComponent::gravityFactor>("gravityFactor"_hs)
			.data<&NuttyPhysicsComponent::allowSleeping>("allowSleeping"_hs)
			.data<&NuttyPhysicsComponent::id>("bodyID"_hs)
			.data<&NuttyPhysicsComponent::layer>("objectLayer"_hs)
			.ctor<JPH::EBodyType, JPH::EShapeSubType, JPH::EMotionQuality, JPH::EMotionType, float,float,float,float,float,float,float,bool, JPH::BodyID, JPH::ObjectLayer>();
			
		//render info
		entt::meta<NuttyRenderInfoComponent>().type(entt::type_id<NuttyRenderInfoComponent>().hash())
			.data<&NuttyRenderInfoComponent::shader>("shader"_hs)
			.data<&NuttyRenderInfoComponent::visible>("visible"_hs)
			.data<&NuttyRenderInfoComponent::topology>("topology"_hs)
			.ctor<std::string, bool, NuttyTopology>();

		//resource info
		entt::meta<NuttyResourceInfoComponent>().type(entt::type_id<NuttyResourceInfoComponent>().hash())
			.data<&NuttyResourceInfoComponent::resourceID>("resourceID"_hs)
			.ctor<const char*>();

		//force generation of storage for each component type
		registry.storage<NuttyEntity>();
		registry.storage<NuttyTransformComponent>();
		registry.storage<NuttyCameraComponent>();
		registry.storage<NuttyPlayerComponent>();
		registry.storage<NuttyPhysicsComponent>();
		registry.storage<NuttyRenderInfoComponent>();
		registry.storage<NuttyResourceInfoComponent>();


	}
	void NuttyECS::Shutdown() 
	{
		
	}

	void NuttyECS::Clear()
	{
		registry.clear();
		trackingMap.clear();
	}

	entt::registry* NuttyECS::Registry()
	{
		return &registry;
	}
	entt::meta_ctx* NuttyECS::GetMetaContext() 
	{
		return meta;
	}

	void NuttyECS::ECSAddComponent(NuttyEntity _entity, entt::type_info _info)
	{
		ECSAddComponent(_entity.ent, _info);
	}

	void* NuttyECS::ECSGetComponent(NuttyEntity _entity, entt::type_info _info)
	{
		return ECSGetComponent(_entity.ent,_info);
	}

	void NuttyECS::ECSAddComponent(entt::entity _entity, entt::type_info _info)
	{
		//check if the type actually exists inside of the meta system
		entt::meta_type type = entt::resolve(_info.hash());

		//if the hash represents a valid component type inside of the reflection system and the entity exists inside the registry
		if (type && registry.valid(_entity))
		{
			//get the storage pool for the component type based on the type info of the component type and place the instance inside of it
			auto instance = type.construct();

			auto storage = registry.storage(type.info().hash());

			//only push the component if we havent already allocated one
			if (!storage->contains(_entity)) 
			{
				storage->push(_entity, instance.data());
			}
		}
	}
	
	NuttyEntity* NuttyECS::Create(const std::string& _name, bool isRenderable)
	{
		//create the entity and add to the current registry
		entt::entity e = registry.create();

		NuttyEntity* entity = AddComponent<NuttyEntity>(e);

		entity->ent = e;
		entity->_name = _name;

		//if the object is a renderable object then attach resource and render info components with default parameters
		if (isRenderable) 
		{
			AddComponent<NuttyResourceInfoComponent>(e);
			AddComponent<NuttyRenderInfoComponent>(e);

			NuttyResourceInfoComponent* _resourceInfo = GetComponent<NuttyResourceInfoComponent>(e);
			NuttyRenderInfoComponent* _renderInfo = GetComponent<NuttyRenderInfoComponent>(e);
			_resourceInfo->resourceID = _name;
			_renderInfo->visible = true;
			_renderInfo->shader = "DefaultShader";
			_renderInfo->topology = NuttyTopology::TRI_LIST;

		}
		entity->isValid = true;
		//add to tracking map 
		trackingMap[_name] = *entity;

		return entity;
	}

	bool NuttyECS::IsValidEntity(NuttyEntity* _entity) 
	{
		return registry.valid(_entity->ent);
	}

	NuttyEntity NuttyECS::GetEntityByName(const std::string& _name) 
	{
		//simply return the entity from the tracking map
		return trackingMap[_name];
	}


	void* NuttyECS::ECSGetComponent(entt::entity _entity, entt::type_info _info) 
	{
		auto type = entt::resolve(_info.hash());

		if (type && registry.valid(_entity)) 
		{
			//get the storage associated with the component type and return the raw memory associated with the entity

			auto storage = registry.storage(type.info().hash());

			if (storage->contains(_entity))
			{
				return storage->value(_entity);
			}
			
		}

		return nullptr;
	}
}