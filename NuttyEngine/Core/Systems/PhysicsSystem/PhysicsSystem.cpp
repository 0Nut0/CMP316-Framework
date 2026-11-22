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
//#include "Systems/PhysicsSystem/JPHIMPLS/BphaseLayer.h"
#include "Systems/ECS/NuttyECS.h"
#include "Components/TransformComponent.h"
#include "Components/PhysicsComponent.h"
#include "ResourceManager/ResourceManager.h"
#include "SharedInterfaces/ICollisionHandler.h"
#include "Components/ResourceInfoComponent.h"
#include "Jolt/Physics/Vehicle/TrackedVehicleController.h"
#include "Jolt/Physics/Collision/RayCast.h"
#include "Jolt/Physics/Collision/CastResult.h"
//#include "Systems/PhysicsSystem/JPHIMPLS/BroadPhaseLayerFilter.h"
//#include "JPHIMPLS/NutyBodyFilter.h"
//#include "JPHIMPLS/BroadPhaseLayerFilter.h"
#include "RayCastResult.h"

#include "Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/BroadphaseInterface.h"

#include "Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/CollisionLayer.h"

#define JPH_ENABLE_DETERMINISM_LOG


namespace Nutty 
{
	NuttyPhysics::NuttyPhysics(NuttyECS* _ecs,NuttyResourceManager* _resourceManager,NuttyGameObjectManager* _gameObjectMan, size_t _mem)
	{
		JPH::RegisterDefaultAllocator();
		JPH::Factory::sInstance = new JPH::Factory();
		JPH::RegisterTypes();
		ecs = _ecs;
		resourceManager = _resourceManager;
		allocator = new JPH::TempAllocatorImpl(_mem);
		system = new JPH::PhysicsSystem();
		jobSystem = new JPH::JobSystemThreadPool(1024, 128, std::thread::hardware_concurrency() - 1);

		bodyActivationListener = new NuttyBodyActivationListener(_ecs);
		objectPairFilter = new ObjectPairFilter();
		broadPhaseInterface = new BroadPhaseInterface();
		ObjectVsBroadphaseFilter = new ObjectVsBroadPhaseLayerFilter();
		contactListener = new NuttyContactListener(_ecs,_gameObjectMan);
		broadPhaseLayerFilter = new BroadphaseLayerFilter();

		dt = 1.f / 60.f;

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
		delete broadPhaseInterface;
		delete ObjectVsBroadphaseFilter;
		delete jobSystem;


	}
	void NuttyPhysics::Init(int _maxBodies, int _maxBodyMutexes, int _maxBodyPairs, int _maxContactConstraints)
	{
		//initialise physics system, initial config parameters taken from JoltPhysics HelloWorld.cpp and Docs
		JPH::PhysicsSettings settings;
		
		settings.mAllowSleeping = false;//object will sleep when inactive for a certain amount of time, when asleep it will not update unless interacted with
		settings.mBaumgarte = 1.f;//fixes bodies position error by a certain amount to preserve the real location of the body, as a percentage from 0 - 1
		settings.mNumPositionSteps = 4.f;//number of solver iterations for the bodies position
		settings.mNumVelocitySteps = 8.f;//number of solver iterations for the velocity
		settings.mPenetrationSlop = 0.1f;//unit metre value representing how much a body can sink into another
		

		system->SetPhysicsSettings(settings);
		system->SetBodyActivationListener(bodyActivationListener);
		system->SetContactListener(contactListener);
		
		ObjectVsBroadphaseFilter->SetBroadphaseInterface(broadPhaseInterface);
		objectPairFilter->SetBroadphaseInterface(broadPhaseInterface);
		broadPhaseLayerFilter->SetBroadphaseInterface(broadPhaseInterface);

		system->Init(_maxBodies, _maxBodyMutexes, _maxBodyPairs, _maxContactConstraints, *broadPhaseInterface, *ObjectVsBroadphaseFilter, *objectPairFilter);


		bodyInterface = &system->GetBodyInterface();
	}
	
	void NuttyPhysics::Shutdown()
	{
		
	}
	void NuttyPhysics::Reset() 
	{
		//reset physics simulation by removing all bodies from it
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
			NuttyEntity* entity = ecs->GetComponent<NuttyEntity>(enttEntity);
			//syncs the transform of physics bodies back to the rendered ones
			if (bodyInterface->IsAdded(physics.id)) 
			{
				JPH::Vec3 position = bodyInterface->GetPosition(physics.id);


			/*	if (entity && entity->_name == "Player") 
				{
					std::cout << " Physics Position of Player : " << position.GetX() << " : x " << position.GetY() << " : y " << position.GetZ() << " : z " << std::endl;
				}*/


				JPH::Quat rotation = bodyInterface->GetRotation(physics.id);

				
				transform.position = glm::vec3(position.GetX(), position.GetY(), position.GetZ());
				transform.orientation = glm::quat(rotation.GetW(), rotation.GetX(), -rotation.GetY(), rotation.GetZ());
			}

		}

		//optimisation function in case multiple bodies are added in one frame
		//system->OptimizeBroadPhase();
		system->Update(dt, collisionSteps, allocator, jobSystem);

	}

	//Custom collision handler implementation similair to the provided Game CollisionHandler, this should outline all collision responses you need for yuor game
	void NuttyPhysics::SetCollisionHandler(NuttyICollisionHandler* _handler)
	{
		contactListener->SetCollisionHandler(_handler);
	}

	//call to the broadphaselayer interface and register this new collision layer
	void NuttyPhysics::AddLayer(CollisionLayers _layer, Nutty::CollisionLayerData* _layerData, bool isMovingObject)
	{
		broadPhaseInterface->AddLayer(_layer, *_layerData, isMovingObject);
	}

	//called when changes are made to physics component. re-configures body to take new changes
	void NuttyPhysics::UpdateAgainstComponent(NuttyEntity& _entity)
	{
		NuttyPhysicsComponent* physics = ecs->GetComponent<NuttyPhysicsComponent>(_entity);

		if (!physics)
			return;
		JPH::BodyID id = physics->id;

		bodyInterface->SetFriction(id,physics->friction);
		bodyInterface->SetRestitution(id, physics->restitution);
		bodyInterface->SetGravityFactor(id, physics->gravityFactor);
		bodyInterface->SetMotionType(id, physics->motionType, JPH::EActivation::Activate);
		bodyInterface->SetMotionQuality(id, physics->motionQuality);
		bodyInterface->SetMaxLinearVelocity(id, physics->maxLinearVelocity);
		
		JPH::BodyLockWrite lock(system->GetBodyLockInterface(), physics->id);
		
		//must lock the body to make changes as the underlying physics engine is multithreaded
		if (lock.Succeeded()) 
		{
			JPH::MotionProperties* motionProp = lock.GetBody().GetMotionProperties();
			JPH::MassProperties massProperties;
			massProperties.mMass = physics->mass;
			massProperties.ScaleToMass(massProperties.mMass);


			motionProp->SetAngularDamping(physics->angularDamping);
			motionProp->SetMassProperties(JPH::EAllowedDOFs::All, massProperties);

		}		
	}

	//number of collision solver iterations in a single update call, Higher number = more accurate collision check at the cost of performance
	void NuttyPhysics::SetNumCollisionSteps(int _steps)
	{
		collisionSteps = _steps;
	}

	//Creates a body and adds it to the simulation : Convex radius is the internal radius of the object used for maintining collision accuracy, _layer is the intedned layer you want this object to be in, is the object a Player, Enemy etc
	void NuttyPhysics::CreateBody(NuttyEntity& _entity,float _convexRadius, Nutty::CollisionLayers _layer)
	{
		NuttyPhysicsComponent* physicsComponent = ecs->GetComponent<NuttyPhysicsComponent>(_entity);
		NuttyTransformComponent* transformComponent = ecs->GetComponent<NuttyTransformComponent>(_entity);
		NuttyResourceInfoComponent* resourceInfo = ecs->GetComponent<NuttyResourceInfoComponent>(_entity);
		NuttyMesh* mesh = resourceManager->GetModel(resourceInfo->resourceID)->GetPtr();

		if (!mesh || !physicsComponent || !transformComponent) 
		{
			return;
		}

		physicsComponent->collisionLayer = _layer;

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
		

		//create a body and add it to the simulation
		JPH::BodyCreationSettings boxBody;
		switch (physicsComponent->bodyShapeType)
		{
			case JPH::EShapeSubType::Box:
			case JPH::EShapeSubType::Plane:
			{
				JPH::BoxShapeSettings shapeSettings;
				shapeSettings.mConvexRadius = 0.0f;
				//allow switch fallthrough and correct the size value based on the object type
				if (physicsComponent->bodyShapeType == JPH::EShapeSubType::Plane) 
				{
					shapeSettings.mHalfExtent = JPH::Vec3((mesh->boundingBox.size.x * transformComponent->scale.x)/2.f, 3.f / 2.f, (mesh->boundingBox.size.z * transformComponent->scale.z) / 2.f);
					boxBody.mPosition = position;
					boxBody.mPosition.SetY(boxBody.mPosition.GetY() - 3.f);

				}
				else 
				{
					shapeSettings.mHalfExtent = JPH::Vec3((mesh->boundingBox.size.x * transformComponent->scale.x) /2.f, (mesh->boundingBox.size.y * transformComponent->scale.y)/2.f, (mesh->boundingBox.size.z * transformComponent->scale.z) /2.f);
				}

				JPH::Shape::ShapeResult shape = shapeSettings.Create();

				physicsComponent->bodyShape = shape.Get();

				boxBody.SetShape(physicsComponent->bodyShape);
			}
			break;
		}
		boxBody.mRotation = rotation;
		boxBody.mObjectLayer = JPH::ObjectLayer(_layer);
		boxBody.mMotionType = physicsComponent->motionType;
		boxBody.mAllowSleeping = physicsComponent->allowSleeping;
		boxBody.mMotionQuality = physicsComponent->motionQuality;
		boxBody.mFriction = physicsComponent->friction;
		boxBody.mGravityFactor = physicsComponent->gravityFactor;
		boxBody.mRestitution = physicsComponent->restitution;
		JPH::MassProperties massProperties;
		massProperties.mMass = physicsComponent->mass;
		boxBody.mInertiaMultiplier = physicsComponent->inertiaMultiplier;
		boxBody.mLinearDamping = physicsComponent->linearDamping;
		boxBody.mAngularDamping = physicsComponent->angularDamping;
		boxBody.mMassPropertiesOverride = massProperties;
		boxBody.mMaxLinearVelocity = physicsComponent->maxLinearVelocity;
		if(physicsComponent->motionType == JPH::EMotionType::Kinematic || physicsComponent->motionType == JPH::EMotionType::Static)
			boxBody.mCollideKinematicVsNonDynamic = true;

		boxBody.mAllowedDOFs = JPH::EAllowedDOFs::All;

		boxBody.mOverrideMassProperties = JPH::EOverrideMassProperties::MassAndInertiaProvided;
		
		boxBody.mUserData = static_cast<JPH::uint64>(_entity.ent);
		physicsComponent->id = bodyInterface->CreateAndAddBody(boxBody, JPH::EActivation::DontActivate);
	}



	void NuttyPhysics::SetBodyPosition(glm::vec3 _position, NuttyEntity& _entity )
	{
		JPH::BodyID id = ecs->GetComponent<NuttyPhysicsComponent>(_entity)->id;
		JPH::Vec3 pos = { _position.x,_position.y,_position.z };

		bodyInterface->SetPosition(id, pos, JPH::EActivation::DontActivate);
	}

	void NuttyPhysics::SetBodyRotation(glm::quat _rotation, NuttyEntity& _entity)
	{
		JPH::BodyID id = ecs->GetComponent<NuttyPhysicsComponent>(_entity)->id;

		JPH::Quat rot = { _rotation.x,_rotation.y,_rotation.z,_rotation.w };

		bodyInterface->SetRotation(id, rot, JPH::EActivation::DontActivate);
	}

	void NuttyPhysics::SetBodyScale(glm::vec3 _scale, NuttyEntity& _entity)
	{
		NuttyPhysicsComponent* physicsComp = ecs->GetComponent<NuttyPhysicsComponent>(_entity);
		NuttyResourceInfoComponent* res = ecs->GetComponent<Nutty::NuttyResourceInfoComponent>(_entity);
		NuttyMesh* mesh = resourceManager->GetModel(res->resourceID)->GetPtr();
		NuttyTransformComponent* transformComp = ecs->GetComponent<Nutty::NuttyTransformComponent>(_entity);
		JPH::Vec3 scale = { _scale.x,_scale.y,_scale.z };
		
		//produce a new shape type for the body with new size

		switch (physicsComp->bodyShapeType) 
		{
			case JPH::EShapeSubType::Plane:
			case JPH::EShapeSubType::Box:
			{
		/*		JPH::BoxShapeSettings set;
				if (physicsComp->bodyShapeType == JPH::EShapeSubType::Plane)
				{
					set.mHalfExtent = JPH::Vec3((mesh->boundingBox.size.x * transformComp->scale.x) / 2.f, 0.1f / 2.f, (mesh->boundingBox.size.z * transformComp->scale.z) / 2.f);
					set.mConvexRadius = 0.f;

				}
				else
				{
					set.mHalfExtent = JPH::Vec3((mesh->boundingBox.size.x * transformComp->scale.x) / 2.f, (mesh->boundingBox.size.y * transformComp->scale.y) / 2.f, (mesh->boundingBox.size.z * transformComp->scale.z) / 2.f);
					set.mConvexRadius = 0.5f;
				}
			*/
				//get and update the existing base shape of the body

				JPH::Shape::ShapeResult shape = physicsComp->bodyShape->ScaleShape(scale);
			
				JPH::Ref<JPH::Shape> ref = shape.Get();

				bodyInterface->SetShape(physicsComp->id, ref , false, JPH::EActivation::DontActivate);
				//save the new shape
				physicsComp->bodyShape = ref;
				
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

	RayCastResult NuttyPhysics::Raycast(const JPH::BodyID& _caster,const glm::vec3& _direction, const glm::vec3& _start, float _distance,Nutty::CollisionLayers _target)
	{
		//void NarrowPhaseQuery::CastRay(const RRayCast & inRay, const RayCastSettings & inRayCastSettings, CastRayCollector & ioCollector, const BroadPhaseLayerFilter & inBroadPhaseLayerFilter, const ObjectLayerFilter & inObjectLayerFilter, const BodyFilter & inBodyFilter, const ShapeFilter & inShapeFilter) const
		//void BroadPhaseQuadTree::CastRay(const RayCast & inRay, RayCastBodyCollector & ioCollector, const BroadPhaseLayerFilter & inBroadPhaseLayerFilter, const ObjectLayerFilter & inObjectLayerFilter) const

		//before casting a ray, check agains how this layer is allowed to behave before wasting time on raycast TO DO
		//Nutty::CollisionLayerData& data = broadPhaseInterface->GetLayerData(_target);

		JPH::RRayCast inRay;
		JPH::RayCastResult jResult;
		RayCastResult result;
		

		inRay.mOrigin = JPH::Vec3( _start.x,_start.y, _start.z );
		inRay.mDirection = JPH::Vec3( _direction.x , _direction.y, _direction.z)  * _distance;

		//using a body filter to ignore the caster
		JPH::IgnoreSingleBodyFilter bodyFilter(_caster);
		
		//othr filters arent needed so let jolt initialise some as seen in the function
		bool rayHit = system->GetNarrowPhaseQuery().CastRay(inRay, jResult, {}, {},bodyFilter);

		int layer = bodyInterface->GetObjectLayer(jResult.mBodyID);
		
		
		if (rayHit && layer == static_cast<int>(_target)) 
		{
			//we hit the target
			
			result.rayhit = true;
			result.targetEntity = static_cast<entt::entity>(bodyInterface->GetUserData(jResult.mBodyID));

			return result;
		}

		result.rayhit = false;
		return result;
	}

	void NuttyPhysics::SetLinearVelocity(JPH::BodyID& _id,glm::vec3 _vel)
	{
		JPH::Vec3 vel = { _vel.x,_vel.y,_vel.z };
		bodyInterface->SetLinearVelocity(_id,vel);
	}

	float NuttyPhysics::GetGravity()
	{
		//just return y for now as no need for pulling objects in all directions
		return system->GetGravity().GetY();
	}

}
