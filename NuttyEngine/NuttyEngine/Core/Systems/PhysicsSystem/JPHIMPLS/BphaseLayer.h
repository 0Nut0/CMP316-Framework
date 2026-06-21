#pragma once
#include "Layers.h"
namespace Nutty
{

	class BroadPhaseLayerInterface : public JPH::BroadPhaseLayerInterface
	{
	public:
		BroadPhaseLayerInterface()
		{
			Objects[ObjectLayers::MOVING] = Layers::MOVING;
			Objects[ObjectLayers::NON_MOVING] = Layers::NON_MOVING;
			Objects[ObjectLayers::PLAYER] = Layers::MOVING;
		}

		uint32_t GetNumBroadPhaseLayers() const override
		{
			return 3;
		}

		JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer inLayer) const override
		{
			return Objects[inLayer];
		}

		const char* GetBroadPhaseLayerName(const JPH::BroadPhaseLayer _inLayer) const override { return " "; }

	private:
		JPH::BroadPhaseLayer Objects[3];

	};

	class ObjectVsBroadPhaseLayerFilter : public JPH::ObjectVsBroadPhaseLayerFilter 
	{
		bool ShouldCollide(JPH::ObjectLayer inLayer1, JPH::BroadPhaseLayer inLayer2) const override 
		{
			switch (inLayer1) 
			{
			case ObjectLayers::PLAYER:
			case ObjectLayers::MOVING:
				return inLayer2 == Layers::NON_MOVING;
			case ObjectLayers::NON_MOVING:
				return inLayer2 == Layers::MOVING;
			default:
				JPH_ASSERT(false, "INVALID OBJECT LAYER");
				return false;
				break;
			}
		}
	};

	class ObjectPairFilter : public JPH::ObjectLayerPairFilter 
	{
		bool ShouldCollide(JPH::ObjectLayer inLayer1, JPH::ObjectLayer inLayer2) const override
		{
			switch (inLayer1) 
			{
			case ObjectLayers::PLAYER:
			case ObjectLayers::MOVING:
				return true;
			case ObjectLayers::NON_MOVING:
				return inLayer2 == ObjectLayers::MOVING || inLayer2 == ObjectLayers::PLAYER;
			default:
				JPH_ASSERT(false, "INVALID OBJECT LAYER");
				return false;
				break;
			}
		}
	};





}
//maps between object layers and broadphase layers
