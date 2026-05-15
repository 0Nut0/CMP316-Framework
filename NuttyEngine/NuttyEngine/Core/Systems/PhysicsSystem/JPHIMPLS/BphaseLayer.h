#pragma once
#include "Layers.h"
namespace Nutty
{

	class BroadPhaseLayerInterface : public JPH::BroadPhaseLayerInterface
	{
	public:
		BroadPhaseLayerInterface()
		{
			Objects[0] = JPH::BroadPhaseLayer(0);
			Objects[1] = JPH::BroadPhaseLayer(1);
		}

		uint32_t GetNumBroadPhaseLayers() const override
		{
			return 2;
		}

		JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer inLayer) const override
		{
			return Objects[inLayer];
		}

		const char* GetBroadPhaseLayerName(const JPH::BroadPhaseLayer _inLayer) const override { return " "; }

	private:
		JPH::BroadPhaseLayer Objects[2];

	};

	class ObjectVsBroadPhaseLayerFilter : public JPH::ObjectVsBroadPhaseLayerFilter 
	{
		bool ShouldCollide(JPH::ObjectLayer inLayer1, JPH::BroadPhaseLayer inLayer2) const override 
		{
			switch (inLayer1) 
			{
			case ObjectLayers::MOVING:
				return inLayer2 == Layers::MOVING;
			case ObjectLayers::NON_MOVING:
				return inLayer2 == Layers::NON_MOVING;
			case ObjectLayers::PLAYER:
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
				return inLayer2 == ObjectLayers::MOVING;

			default:
				JPH_ASSERT(false, "INVALID OBJECT LAYER");
				return false;
				break;
			}
		}
	};





}
//maps between object layers and broadphase layers
