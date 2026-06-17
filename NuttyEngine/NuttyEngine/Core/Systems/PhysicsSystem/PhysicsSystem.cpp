#include "PhysicsSystem.h"
//#include "PhysicsSystem.h"
//#include "Jolt/Jolt.h"
//#include "Jolt/Physics/Body/BodyCreationSettings.h"
//#include "Jolt/Physics/Collision/Shape/BoxShape.h"
//#include "Jolt/Physics/Collision/Shape/SphereShape.h"
//#include "Jolt/Physics/PhysicsSystem.h"
//#include "Jolt/Core/JobSystemThreadPool.h"
//#include "TransformComponent.h"
//#include "ECS.h"
////static initialisations
//
//
//Nutty::NuttyPhysics::NuttyPhysics(NuttyECS*  _ecs, JPH::PhysicsSettings _worldSettings)
//{
//	ecs = _ecs;
//	//register listeners
//	ecs->Registry()->on_construct<Nutty::RigidBody3D>().connect<Nutty::NuttyPhysics::OnRigidBody3DConstruct>();
//	ecs->Registry()->on_destroy<Nutty::RigidBody3D>().connect<Nutty::NuttyPhysics::OnRigidBody3DDestruct>();
//
//	//example jolt setup from the Author of the Physics library
//	//https://github.com/jrouwe/JoltPhysicsHelloWorld/blob/main/Source/HelloWorld.cpp
//	JPH::RegisterDefaultAllocator();
//	JPH::Factory::sInstance = new JPH::Factory();
//	JPH::RegisterTypes();
//	//allocate about 10mb for jolt temp allocator
//	tempAllocator = std::make_unique<JPH::TempAllocatorImpl>(10 * (1024 * 1024));
//	//creates a thread pool for internal use in the physics system.
//	//params : MaxJobs, MaxBarriers, NumThreads-1 (because of the main thread)
//	jobSystem = std::make_unique<JPH::JobSystemThreadPool>(1024, 8, std::thread::hardware_concurrency() - 1);
//
//	bpInterface = std::make_unique<BroadPhaseLayerInterface>();
//
//	objectVsBroadPhaseInterface = std::make_unique<ObjectVsBroadPhaseLayerFilter>();
//
//	objectPairInterface = std::make_unique<ObjectPairFilter>();
//
//	activationListener = std::make_unique<NuttyBodyActivationListener>(ecs);
//
//
//
//	
//
//
//	
//}
//
//Nutty::NuttyPhysics::~NuttyPhysics()
//{
//	ecs->Registry()->on_construct<RigidBody3D>().disconnect<Nutty::NuttyPhysics::OnRigidBody3DConstruct>();
//	ecs->Registry()->on_destroy<RigidBody3D>().disconnect<Nutty::NuttyPhysics::OnRigidBody3DDestruct>();
//
//
//}
//
//void Nutty::NuttyPhysics::Init(JPH::uint _maxBodies ,JPH::uint _maxBodyMutexes, JPH::uint _maxBodyPairs, JPH::uint _maxContactConstraints)
//{
//	system = std::make_unique<JPH::PhysicsSystem>();
//	system->Init(_maxBodies, _maxBodyMutexes, _maxBodyPairs, _maxContactConstraints, *bpInterface.get(), *objectVsBroadPhaseInterface.get(), *objectPairInterface.get());
//}
//
//void Nutty::NuttyPhysics::Reset()
//{
//	auto view = ecs->Registry()->view<RigidBody3D>();
//
//	for(auto it : view)
//	{
//		RigidBody3D* bod = &view.get<RigidBody3D>(it);
//		system->GetBodyInterface().RemoveBody(bod->ID);
//		system->GetBodyInterface().DestroyBody(bod->ID);
//	}
//}
//
//void Nutty::NuttyPhysics::AddBoxBody(RigidBody3D* _bod , BoxCollider* _collider,TransformComponent* _transform,  entt::entity _entity)
//{
//	//add box body with params to the physics world
//	//get size of AABB
//	JPH::Vec3 size;
//	if (_collider) 
//	{
//		size = { _collider->size.x/2,_collider->size.y/2,_collider->size.z/2};
//	}
//	else 
//	{
//		assert("COLLIDER NOT ATTACHED TO OBJECT, USING DEFAULT BOUNDING VOLUME SIZE");
//		size = { 2,2,2 };
//	}
//
//	JPH::BoxShapeSettings boxSettings(size);
//	JPH::ShapeSettings::ShapeResult res = boxSettings.Create();
//	JPH::ShapeRefC ref = res.Get();
//
//	//get transform of the engine side object
//	DirectX::XMFLOAT3 position = _transform->position;
//	DirectX::XMFLOAT3 rotation = _transform->rotation;
//	DirectX::XMFLOAT3 scale = _transform->scale;
//
//	//Jolts Body creation settings object, takes all the behaviours of the physics object
//	JPH::BodyCreationSettings boxBody(ref, { position.x,position.y,position.z }, { rotation.x,rotation.y,rotation.z,1.f}, _bod->motionType, _bod->layer);
//
//	boxBody.mMaxLinearVelocity = _bod->maxLinearVelocity;
//	boxBody.mMaxAngularVelocity = _bod->maxAngularVelocity;
//	boxBody.mAllowSleeping = _bod->allowSleeping;
//	boxBody.mRestitution = _bod->restitution;
//	boxBody.mFriction = _bod->friction;
//	boxBody.mGravityFactor = _bod->gravityFactor;
//	boxBody.mObjectLayer = _bod->layer;
//	boxBody.mMotionQuality = _bod->motionQuality;
//	boxBody.mMotionType = _bod->motionType;
//	
//	boxBody.mIsSensor = _collider->isTrigger;
//	boxBody.mUserData = static_cast<JPH::uint64>(_entity);
//	
//	//Jolt mass properties object, used to calculate inertia tensor of the object with provided mass 
//	JPH::MassProperties massProperties;
//	massProperties.mMass = _bod->mass;
//	massProperties.ScaleToMass(_bod->mass);
//
//	boxBody.mMassPropertiesOverride = massProperties;
//	boxBody.mOverrideMassProperties = JPH::EOverrideMassProperties::CalculateInertia;
//
//	_bod->ID = system->GetBodyInterface().CreateAndAddBody(boxBody, _bod->initialActivationMode);
//
//}
//
//void Nutty::NuttyPhysics::AddSphereBody(RigidBody3D* _bod, SphereCollider* _collider, entt::entity _entity)
//{
//	//add sphere body with params to the physics world
//}
//
//void Nutty::NuttyPhysics::RemoveBody(JPH::BodyID _id)
//{
//
//}
//
//
//
//void Nutty::NuttyPhysics::Update()
//{
//	//syncs object transforms of the simulation back to rendered objects
//
//	auto view = ecs->Registry()->view<RigidBody3D,TransformComponent>();
//	
//	//update physics simulation and sync transforms back to objects
//	system->OptimizeBroadPhase();
//	system->Update(deltaTime, collisionSteps, tempAllocator.get(), jobSystem.get());
//	
//	for (auto entity : view) 
//	{
//		RigidBody3D* bod = &view.get<RigidBody3D>(entity);
//		TransformComponent* transform = &view.get<TransformComponent>(entity);
//
//		if (bod->motionType != JPH::EMotionType::Static) 
//		{
//			JPH::Vec3 position = system->GetBodyInterface().GetPosition(bod->ID);
//			JPH::Quat rotation = system->GetBodyInterface().GetRotation(bod->ID);
//			JPH::Vec3 asEuler = rotation.GetEulerAngles();
//
//			transform->position = { position.GetX(),position.GetY(),position.GetZ() };
//			transform->rotation = { asEuler.GetX(),asEuler.GetY(),asEuler.GetZ() };
//		}
//
//	}
//}
//
//void Nutty::NuttyPhysics::GetBody()
//{
//
//}
//
//void Nutty::NuttyPhysics::SetContactListener(NuttyContactListener* _contactListener)
//{
//	if (contactListener) 
//	{
//		contactListener.release();
//	}
//	contactListener = std::make_unique<NuttyContactListener>(ecs);
//}
//
//
//
//void Nutty::NuttyPhysics::OnRigidBody3DConstruct(entt::registry& _reg, entt::entity _entity)
//{
//	//get the rigid body component and add to simulation
//	NuttyEntity* ent = _reg.try_get<NuttyEntity>(_entity);
//	RigidBody3D* bod = _reg.try_get<RigidBody3D>(_entity);
//	Collider3D* collider = _reg.try_get<Collider3D>(_entity);
//	if (ent && bod) 
//	{
//		std::cout << "Adding Entity : " << ent->_name << " To the physics World" << std::endl;
//
//
//
//
//
//	}
//
//
//
//
//	//get the rigid body component and collider component of the entity
//
//
//	
//
//}
//
//void Nutty::NuttyPhysics::OnRigidBody3DDestruct(entt::registry& _reg, entt::entity _entity)
//{
//	//get the rigid body component and remove from simulation
//	RigidBody3D* bod = _reg.try_get<RigidBody3D>(_entity);
//
//	if (bod)
//	{
//		system->GetBodyInterface().RemoveBody(bod->ID);
//		system->GetBodyInterface().DestroyBody(bod->ID);
//
//	}
//
//}
//

#include "Jolt/Jolt.h"
#include "Jolt/Physics/Body/BodyCreationSettings.h"
#include "Systems/ECS/NuttyEntity.h"
namespace Nutty 
{
	NuttyPhysics::NuttyPhysics(NuttyECS* _ecs, JPH::PhysicsSettings& _settings)
	{
	}
	NuttyPhysics::~NuttyPhysics()
	{
	}
	void NuttyPhysics::Init(JPH::uint _maxBodies, JPH::uint _maxBodyMutexes, JPH::uint _maxBodyPairs, JPH::uint _maxContactConstraints)
	{
	}
	void NuttyPhysics::Shutdown()
	{
	}
	void NuttyPhysics::OnRigidBody3DConstruct(entt::registry& _reg, entt::entity _entity)
	{
	}
	void NuttyPhysics::OnRigidBody3DDestruct(entt::registry& _reg, entt::entity _entity)
	{
	}
}
