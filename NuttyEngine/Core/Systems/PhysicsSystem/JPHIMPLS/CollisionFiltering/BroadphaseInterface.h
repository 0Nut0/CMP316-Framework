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

namespace Nutty 
{
	class BroadPhaseInterface : public JPH::BroadPhaseLayerInterface 
	{
	public:
		BroadPhaseInterface();
		~BroadPhaseInterface();

		uint32_t GetNumBroadPhaseLayers() const override;

		void AddLayer(CollisionLayers _layer, Nutty::CollisionLayerData& _layerData, bool isMovingObject);
		
		JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer _inLayer) const override;

		CollisionLayerData& GetLayerData(CollisionLayers _layer);

		const char* GetBroadPhaseLayerName(const JPH::BroadPhaseLayer _inLayer) const override;

	private:

		void AddMapping(JPH::ObjectLayer _inOLayer, JPH::BroadPhaseLayer _inBLayer);

		std::map<CollisionLayers, CollisionLayerData> collisionLayerMappings; 

	};


	class ObjectVsBroadPhaseLayerFilter : public JPH::ObjectVsBroadPhaseLayerFilter 
	{
	public:
		ObjectVsBroadPhaseLayerFilter() = default;

		void SetBroadphaseInterface(BroadPhaseInterface* _interface);

	protected:
		bool ShouldCollide(JPH::ObjectLayer _inlayer1, JPH::BroadPhaseLayer _inLayer2) const override;
	
	private:
		BroadPhaseInterface* broadPhaseInterface;
	};

	class ObjectPairFilter : public JPH::ObjectLayerPairFilter
	{
	public:
		ObjectPairFilter() = default;
		void SetBroadphaseInterface(BroadPhaseInterface* _interface);
	protected:
		bool ShouldCollide(JPH::ObjectLayer inLayer1, JPH::ObjectLayer inLayer2) const override;


	private:
		BroadPhaseInterface* broadPhaseInterface;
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