#include "PhysicsSystem.h"
#include "Jolt/Jolt.h"
#include "Jolt/Core/Core.h"
#include "Jolt/Physics/Body/BodyCreationSettings.h"
#include "Jolt/Physics/Collision/Shape/BoxShape.h"
#include "Jolt/Physics/Collision/Shape/SphereShape.h"
#include "Jolt/Physics/PhysicsSettings.h"
#include "Jolt/Physics/PhysicsSystem.h"
#include "Jolt/Core/JobSystemThreadPool.h"
#include "Jolt/Core/TempAllocator.h"
#include "Systems/ECS/NuttyEntity.h"
#include "Systems/PhysicsSystem/JPHIMPLS/NuttyBodyActivationListener.h"
#include "Systems/PhysicsSystem/JPHIMPLS/NuttyContactListener.h"
#include "Jolt/RegisterTypes.h"
#include "Systems/PhysicsSystem/JPHIMPLS/BphaseLayer.h"
#include "Systems/ECS/NuttyECS.h"
#include "Components/TransformComponent.h"
#include "Components/PhysicsComponent.h"
#include "ResourceManager/ResourceManager.h"
#include "SharedInterfaces/ICollisionHandler.h"
#include "Components/ResourceInfoComponent.h"
namespace Nutty 
{
	NuttyPhysics::NuttyPhysics(NuttyECS* _ecs,NuttyResourceManager* _resourceManager, size_t _mem)
	{
		JPH::RegisterDefaultAllocator();
		JPH::Factory::sInstance = new JPH::Factory();
		JPH::RegisterTypes();
		ecs = _ecs;
		resourceManager = _resourceManager;
		allocator = new JPH::TempAllocatorImpl(_mem);
		system = new JPH::PhysicsSystem();
		jobSystem = new JPH::JobSystemThreadPool(1024, 128, std::thread::hardware_concurrency());

		bodyActivationListener = new NuttyBodyActivationListener(_ecs);
		objectPairFilter = new ObjectPairFilter();
		IbroadPhaseLayer = new BroadPhaseLayerInterface();
		ObjectVsBroadphaseFilter = new ObjectVsBroadPhaseLayerFilter();
		contactListener = new NuttyContactListener(_ecs);
		

		_dt = 1 / 60.f;

	}
	NuttyPhysics::~NuttyPhysics()
	{

		JPH::UnregisterTypes();
		delete JPH::Factory::sInstance;

		delete allocator;
		delete system;
		delete bodyActivationListener;
		delete objectPairFilter;
		delete contactListener;
		delete jobSystem;
	}
	void NuttyPhysics::Init(int _maxBodies, int _maxBodyMutexes, int _maxBodyPairs, int _maxContactConstraints)
	{
		JPH::PhysicsSettings settings;

		settings.mAllowSleeping = false;
		settings.mBaumgarte = 0.5f;
		settings.mNumPositionSteps = 10.f;
		settings.mNumVelocitySteps = 4.f;
		settings.mPenetrationSlop = 0.01f;

		system->SetPhysicsSettings(settings);
		system->SetBodyActivationListener(bodyActivationListener);
		system->SetContactListener(contactListener);
	
		
		system->Init(_maxBodies, _maxBodyMutexes, _maxBodyPairs, _maxContactConstraints, *IbroadPhaseLayer, *ObjectVsBroadphaseFilter, *objectPairFilter);

		bodyInterface = &system->GetBodyInterface();
	}
	
	void NuttyPhysics::Shutdown()
	{
		
	}
	void NuttyPhysics::Reset() 
	{
		//reset physics simulation
		JPH::BodyIDVector allBodies;

		system->GetBodies(allBodies);

		if (!allBodies.empty()) 
		{
			bodyInterface->RemoveBodies(allBodies.data(), allBodies.size());
			bodyInterface->DestroyBodies(allBodies.data(), allBodies.size());
		}


	}
	void NuttyPhysics::Update(float _dt) 
	{
		auto view = ecs->Registry()->view<NuttyPhysicsComponent,NuttyTransformComponent>();

		for (auto [enttEntity,physics,transform] : view.each())
		{
			//update transforms of all objects then tick the physics system
			
			if (bodyInterface->IsAdded(physics.id)) 
			{
				JPH::Vec3 position = bodyInterface->GetPosition(physics.id);
				JPH::Quat rotation = bodyInterface->GetRotation(physics.id);

				
				transform.position = glm::vec3(position.GetX(), position.GetY(), -position.GetZ());
				transform.orientation = glm::quat(rotation.GetW(), rotation.GetX(), -rotation.GetY(), rotation.GetZ());
			}

		}

		system->OptimizeBroadPhase();
		system->Update(_dt, 1, allocator, jobSystem);

	}

	void NuttyPhysics::SetCollisionHandler(NuttyICollisionHandler* _handler)
	{
		contactListener->SetCollisionHandler(_handler);
	}

	void NuttyPhysics::SetNumCollisionSteps(int _steps)
	{
		collisionSteps = _steps;
	}

	//for Half Extent, if its a sphere just pass radius into the x component of the vector, _conves radius is the internal radius inside of the shape, used to round off corners for collision just in case, layer is the layer the object belongs to. e.g Moving
	void NuttyPhysics::CreateBody(NuttyEntity& _entity,float _convexRadius, JPH::ObjectLayer _layer)
	{
	/*	NuttyPhysicsComponent* physicsComponent = ecs->Registry()->try_get<NuttyPhysicsComponent>(_entity.ent);
		NuttyTransformComponent* transformComponent = ecs->Registry()->try_get<NuttyTransformComponent>(_entity.ent);
		NuttyResourceInfoComponent* resourceInfo = ecs->Registry()->try_get<NuttyResourceInfoComponent>(_entity.ent);*/
		NuttyPhysicsComponent* physicsComponent = ecs->GetComponent<NuttyPhysicsComponent>(_entity);
		NuttyTransformComponent* transformComponent = ecs->GetComponent<NuttyTransformComponent>(_entity);
		NuttyResourceInfoComponent* resourceInfo = ecs->GetComponent<NuttyResourceInfoComponent>(_entity);
		NuttyMesh* mesh = resourceManager->GetModel(resourceInfo->resourceID)->GetPtr();

		if (!mesh || !physicsComponent || !transformComponent) 
		{
			return;
		}

		physicsComponent->layer = _layer;

		glm::vec3 pos = transformComponent->position;
		glm::quat rot = transformComponent->orientation;
		
		JPH::Vec3 position = {pos.x,pos.y,pos.z};
		JPH::Quat rotation = JPH::Quat::sIdentity();
		
		if (rot != glm::identity<glm::quat>()) 
		{
			rotation.SetX(rot.x);
			rotation.SetY(rot.y);
			rotation.SetZ(rot.z);
			rotation.SetW(rot.w);
		}
		
		////if theres any no zero value in provided rotation then pass it on
		//if (rot.x != 0 || rot.y != 0 || rot.z != 0) 
		//{
		//	//rotation = { rot.x,-rot.y,rot.z,rot.w };
		//}

	//create a body and add it to the simulation
		JPH::BoxShapeSettings shape;
		switch (physicsComponent->bodyShape)
		{
		case JPH::EShapeSubType::Box:
		case JPH::EShapeSubType::Plane:
		{
			shape.mConvexRadius = 0.0f;

			if (physicsComponent->bodyShape == JPH::EShapeSubType::Plane) 
			{
				shape.mHalfExtent = JPH::Vec3((mesh->boundingBox.size.x * transformComponent->scale.x)/2.f, 0.1f / 2.f, (mesh->boundingBox.size.z * transformComponent->scale.z) / 2.f);
			}
			else 
			{
				shape.mHalfExtent = JPH::Vec3((mesh->boundingBox.size.x * transformComponent->scale.x) /2.f, (mesh->boundingBox.size.y * transformComponent->scale.y)/2.f, (mesh->boundingBox.size.z * transformComponent->scale.z) /2.f);
			}

			JPH::Shape::ShapeResult ref = shape.Create();

			JPH::Ref<JPH::Shape> boxShape = ref.Get();

			

			JPH::BodyCreationSettings boxBody(boxShape, position, rotation, physicsComponent->motionType, _layer);
			boxBody.mAllowSleeping = false;
			boxBody.mMotionQuality = physicsComponent->motionQuality;
			boxBody.mFriction = 0.1;
			boxBody.mGravityFactor = 0.0025f;
			boxBody.mRestitution = 0.1f;
			JPH::MassProperties massProperties;
			massProperties.mMass = physicsComponent->mass;
			boxBody.mMassPropertiesOverride = massProperties;
			boxBody.mOverrideMassProperties = JPH::EOverrideMassProperties::CalculateInertia;
			boxBody.mUserData = static_cast<JPH::uint64>(_entity.ent);
			physicsComponent->id = bodyInterface->CreateAndAddBody(boxBody, JPH::EActivation::Activate);
		}

		break;


		}
	}

	void NuttyPhysics::SetBodyPosition(glm::vec3 _position, NuttyPhysicsComponent* _physicsComp)
	{
		JPH::BodyID id = _physicsComp->id;
		JPH::Vec3 pos = { _position.x,_position.y,_position.z };
		bodyInterface->SetPosition(id, pos, JPH::EActivation::Activate);
	}

	void NuttyPhysics::SetBodyRotation(glm::quat _rotation, NuttyPhysicsComponent* _physicsComp)
	{
		JPH::BodyID id = _physicsComp->id;
		JPH::Quat rot = { _rotation.x,_rotation.y,_rotation.z,_rotation.w };
		bodyInterface->SetRotation(id, rot, JPH::EActivation::Activate);
	}

	void NuttyPhysics::SetBodyScale(glm::vec3 _scale, NuttyPhysicsComponent* _physicsComp)
	{
		JPH::BodyID id = _physicsComp->id;
		JPH::Vec3 scale = { _scale.x,_scale.y,_scale.z };
		
		//produce a new shape type for the body with new size

		switch (_physicsComp->bodyShape) 
		{
			case JPH::EShapeSubType::Box:
			{
				JPH::BoxShapeSettings set;
				set.mHalfExtent = scale/2.f;
				set.mConvexRadius = 0.5f;
				JPH::Shape::ShapeResult res = set.Create();
				JPH::Ref<JPH::Shape> shapeRef = res.Get();

				bodyInterface->SetShape(id, shapeRef, true, JPH::EActivation::Activate);
				
			}
				break;
		}

	}

	void NuttyPhysics::AddImpulse(JPH::BodyID& _id, glm::vec3 _impulse)
	{
		JPH::Vec3 impulse = { _impulse.x,_impulse.y,_impulse.z };
		bodyInterface->AddImpulse(_id,impulse);
	}

	void NuttyPhysics::AddForce(JPH::BodyID& _id, glm::vec3 _force)
	{
		JPH::Vec3 force = { _force.x,_force.y,_force.z };
		bodyInterface->AddForce(_id, force);
	}

}
