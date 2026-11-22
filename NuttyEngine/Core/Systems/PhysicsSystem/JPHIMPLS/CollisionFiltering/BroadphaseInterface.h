#pragma once

//#ifdef COMPILING
//#define BROADPHASELAYER_API __declspec(dllexport)
//#else
//#define BROADPHASELAYER_API __declspec(dllimport)

//#endif // COMPILING

#include <map>

#include "Systems/PhysicsSystem/JPHIMPLS/Layers.h"
#include "Collision/CollisionLayers.h"
#include "Systems/PhysicsSystem/JPHIMPLS/CollisionFiltering/CollisionLayer.h"

#include <Jolt/Physics/Collision/ObjectLayerPairFilterTable.h>
#include <Jolt/Physics/Collision/BroadPhase/ObjectVsBroadPhaseLayerFilterTable.h>

namespace Nutty 
{
	class BroadPhaseInterface : public JPH::BroadPhaseLayerInterface 
	{
	public:
		BroadPhaseInterface();
		~BroadPhaseInterface();

		uint32_t GetNumBroadPhaseLayers() const override;

		//creates a new customisable collision filtering layer
		void AddLayer(CollisionLayers _layer, JPH::BroadPhaseLayer _bLayer);
		
		JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer _inLayer) const override;

		const char* GetBroadPhaseLayerName(const JPH::BroadPhaseLayer _inLayer) const override;

	private:

		std::map<CollisionLayers, JPH::BroadPhaseLayer> broadPhaseLayerMappings;

	};


	class ObjectVsBroadPhaseLayerFilter : public JPH::ObjectVsBroadPhaseLayerFilter 
	{
	public:
		ObjectVsBroadPhaseLayerFilter();

		void SetBroadphaseInterface(BroadPhaseInterface* _interface);
		void CreateFilterTable(const JPH::BroadPhaseLayerInterface& _bInterface, const JPH::ObjectLayerPairFilter& _objectPairFilter);
	
	protected:
		bool ShouldCollide(JPH::ObjectLayer _inlayer1, JPH::BroadPhaseLayer _inLayer2) const override;
	
		std::unique_ptr<JPH::ObjectVsBroadPhaseLayerFilterTable> filterTable;
	private:
		BroadPhaseInterface* broadPhaseInterface;
	};

	class ObjectPairFilter : public JPH::ObjectLayerPairFilter
	{
	public:
		ObjectPairFilter();
		void SetBroadphaseInterface(BroadPhaseInterface* _interface);
		void SetCollision(CollisionLayers _layer1, CollisionLayers _layer2,bool _canCollide);
	protected:
		bool ShouldCollide(JPH::ObjectLayer inLayer1, JPH::ObjectLayer inLayer2) const override;


	private:
		BroadPhaseInterface* broadPhaseInterface;
		std::unique_ptr<JPH::ObjectLayerPairFilterTable> filterTable;
	};

	class BroadphaseLayerFilter : JPH::BroadPhaseLayerFilter 
	{
	public:
		BroadphaseLayerFilter() = default;
		void SetBroadphaseInterface(BroadPhaseInterface* _interface);
	protected:
		bool ShouldCollide(JPH::BroadPhaseLayer _inlayer) const override;
	private:
		BroadPhaseInterface* broadPhaseInterface;
	};

}