#include "NuttyECS.h"
#include "NuttyEntity.h"
#include "Components/CameraComponent.h"
#include "Components/TransformComponent.h"
#include "Components/RenderInfoComponent.h"
#include "Components/ResourceInfoComponent.h"
#include "Components/PhysicsComponent.h"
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
		//register Types for each engine end component with the entt::meta reflection system
		
		//NuttyEntity
		entt::meta<NuttyEntity>().type(entt::type_id<NuttyEntity>().hash())
			.data<&NuttyEntity::_name>("Name"_hs)
			.data<&NuttyEntity::ent>("entity ID"_hs)
			.func<&entt::registry::emplace<NuttyEntity,const NuttyEntity&>>("emplace"_hs)
			.ctor<std::string, entt::entity>();

		//transform component
		entt::meta<NuttyTransformComponent>().type(entt::type_id<NuttyTransformComponent>().hash())
			.data<&NuttyTransformComponent::position>("position"_hs)
			.data<&NuttyTransformComponent::rotationAngles>("rotationAngles"_hs)
			.data<&NuttyTransformComponent::orientation>("oreintation"_hs)
			.data<&NuttyTransformComponent::scale>("scaleMatrix"_hs)
			.data<&NuttyTransformComponent::world>("worldMatrix"_hs)
			.data<&NuttyTransformComponent::origin>("origin"_hs)
			.data<&NuttyTransformComponent::centreOrigin>("centreOrigin"_hs)
			.func<&entt::registry::emplace<NuttyTransformComponent, const NuttyTransformComponent&>>("emplace"_hs)
			.ctor<glm::vec3, glm::vec3, glm::quat, glm::vec3, glm::mat4, glm::vec3, bool>();

		//camera component
		entt::meta<NuttyCameraComponent>().type(entt::type_id<NuttyCameraComponent>().hash())
			.data<&NuttyCameraComponent::position>("position"_hs)
			.data<&NuttyCameraComponent::rotation>("rotation"_hs)
			.data<&NuttyCameraComponent::forward>("forwardVector"_hs)
			.data<&NuttyCameraComponent::up>("upVector"_hs)
			.data<&NuttyCameraComponent::right>("rightVector"_hs)
			.data<&NuttyCameraComponent::moveDir>("moveDirection"_hs)
			.data<&NuttyCameraComponent::view>("view"_hs)
			.data<&NuttyCameraComponent::sensitivity>("sensitivity"_hs)
			.data<&NuttyCameraComponent::moveSpeed>("moveSpeed"_hs)
			.data<&NuttyCameraComponent::isActive>("isActive"_hs)
			.data<&NuttyCameraComponent::freeCamMode>("freeCamMode"_hs)
			.ctor<glm::vec3, glm::vec2, glm::vec3, glm::vec3, glm::vec3, glm::vec3, glm::mat4, float, float, bool, bool>();

		//physics Component
		entt::meta<NuttyPhysicsComponent>().type(entt::type_id<NuttyPhysicsComponent>().hash())
			.data<&NuttyPhysicsComponent::bodyType>("bodyType"_hs)
			.data<&NuttyPhysicsComponent::bodyShape>("bodyShape"_hs)
			.data<&NuttyPhysicsComponent::motionQuality>("motionQuality"_hs)
			.data<&NuttyPhysicsComponent::motionType>("motionType"_hs)
			.data<&NuttyPhysicsComponent::mass>("mass"_hs)
			.data<&NuttyPhysicsComponent::id>("bodyID"_hs)
			.data<&NuttyPhysicsComponent::layer>("objectLayer"_hs)
			.ctor<JPH::EBodyType, JPH::EShapeSubType, JPH::EMotionQuality, JPH::EMotionType, float, JPH::BodyID, JPH::ObjectLayer>();
			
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
	}

	entt::registry* NuttyECS::Registry()
	{
		return &registry;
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
		//check if the type actually axists and the entity we want to attack a component to is valid
		entt::meta_type type = entt::resolve(_info.hash());

		//if the hash represents a valid component type inside of the reflection system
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
	
	NuttyEntity NuttyECS::Create(const char* _name, bool isRenderable) 
	{
		//create the entity and add to the current registry

		entt::entity e = registry.create();


		//slightly long winded approach to adding components, other option would be overloaded templated functions that accept entt::entity instead of NuttyEntity as i cannot use <> type passing here currently
		ECSAddComponent(e, entt::type_id<NuttyEntity>());
		NuttyEntity* entity = (NuttyEntity*)ECSGetComponent(e, entt::type_id<NuttyEntity>());
		
		entity->ent = e;
		entity->_name = _name;

		if (isRenderable) 
		{
			ECSAddComponent(e,entt::type_id<NuttyResourceInfoComponent>());
			ECSAddComponent(e, entt::type_id<NuttyRenderInfoComponent>());

			NuttyResourceInfoComponent* _resourceInfo = (NuttyResourceInfoComponent*)ECSGetComponent(e, entt::type_id<NuttyResourceInfoComponent>());
			NuttyRenderInfoComponent* _renderInfo = (NuttyRenderInfoComponent*)ECSGetComponent(e, entt::type_id<NuttyRenderInfoComponent>());
			_resourceInfo->resourceID = _name;
			_renderInfo->visible = true;
			_renderInfo->shader = "DefaultShader";
			_renderInfo->topology = NuttyTopology::TRI_LIST;

		}

		//add to tracking map 
		trackingMap[_name] = *entity;


		return *entity;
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