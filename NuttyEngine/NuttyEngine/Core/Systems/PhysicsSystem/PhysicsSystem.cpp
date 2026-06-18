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
#include "Systems/ECS/ECS.h"
#include "Components/TransformComponent.h"
#include "Components/PhysicsComponent.h"

namespace Nutty 
{
	NuttyPhysics::NuttyPhysics(NuttyECS* _ecs, size_t _mem)
	{
		JPH::RegisterDefaultAllocator();
		JPH::Factory::sInstance = new JPH::Factory();
		JPH::RegisterTypes();
		ecs = _ecs;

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
		settings.mBaumgarte = 1;
		settings.mNumPositionSteps = 1.f;
		settings.mNumVelocitySteps = 1.f;
		settings.mPenetrationSlop = 0.1f;

		system->SetPhysicsSettings(settings);
		system->SetBodyActivationListener(bodyActivationListener);
		system->SetContactListener(contactListener);
	
		
		system->Init(_maxBodies, _maxBodyMutexes, _maxBodyPairs, _maxContactConstraints, *IbroadPhaseLayer, *ObjectVsBroadphaseFilter, *objectPairFilter);

		bodyInterface = &system->GetBodyInterface();
	}
	
	void NuttyPhysics::Shutdown()
	{
		
	}

	void NuttyPhysics::Update(float _dt) 
	{
		auto view = ecs->Registry()->view<NuttyPhysicsComponent,NuttyTransformComponent>();

		
		for (auto [entity,physics,transform] : view.each())
		{
			//update transforms of all objects then tick the physics system

			JPH::Vec3 position = bodyInterface->GetPosition(physics.id);
			JPH::Quat rotation = bodyInterface->GetRotation(physics.id);

			transform.position = glm::vec3(position.GetX(), position.GetY(), position.GetZ());
			transform.rotation = glm::quat(rotation.GetX(), rotation.GetY(), rotation.GetZ(), rotation.GetW());
		}

		system->Update(_dt, 2, allocator, jobSystem);

	}

	void NuttyPhysics::SetNumCollisionSteps(int _steps)
	{
		collisionSteps = _steps;
	}

	//for Half Extent, if its a sphere just pass radius into the x component of the vector, _conves radius is the internal radius inside of the shape used as a backup for collision just in case, layer is the layer the object belongs to. e.g Moving
	void NuttyPhysics::CreateBody(NuttyEntity& _entity, glm::vec3 _halfExtent, float _convexRadius, JPH::ObjectLayer _layer)
	{
		NuttyPhysicsComponent* physicsComponent = &ecs->Registry()->get<NuttyPhysicsComponent>(_entity.ent);
		NuttyTransformComponent* transformComponent = &ecs->Registry()->get<NuttyTransformComponent>(_entity.ent);

		glm::vec3 pos = transformComponent->position;
		glm::quat rot = transformComponent->rotation;
		
		JPH::Vec3 position = {pos.x,pos.y,pos.z};
		JPH::Quat rotation = JPH::Quat::sIdentity();
		
		//if theres any no zero value in provided rotation then pass it on
		if (rot.x != 0 || rot.y != 0 || rot.z != 0) 
		{
			rotation = { rot.x,rot.y,rot.z,rot.w };
		}

	//create a body and add it to the simulation
		switch (physicsComponent->bodyShape)
		{
		case JPH::EShapeSubType::Box:
		{
			JPH::BoxShapeSettings shape;
			shape.mHalfExtent = JPH::Vec3(_halfExtent.x, _halfExtent.y, _halfExtent.z);
			shape.mConvexRadius = _convexRadius;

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
			physicsComponent->id = bodyInterface->CreateAndAddBody(boxBody, JPH::EActivation::Activate);
		}

		break;


		}
	}

}
