#pragma once
#include "Layers.h"
#include <map>
namespace Nutty
{

	class BroadPhaseLayerInterface : public JPH::BroadPhaseLayerInterface
	{
	public:
		BroadPhaseLayerInterface()
		{
		/*	Objects[ObjectLayers::MOVING] = Layers::MOVING;
			Objects[ObjectLayers::NON_MOVING] = Layers::NON_MOVING;
			Objects[ObjectLayers::PLAYER] = Layers::MOVING;*/

			objectToBroadPhaseLayer[ObjectLayers::MOVING] = Layers::MOVING;
			objectToBroadPhaseLayer[ObjectLayers::NON_MOVING] = Layers::NON_MOVING;
			objectToBroadPhaseLayer[ObjectLayers::PLAYER] = Layers::MOVING;
			objectToBroadPhaseLayer[ObjectLayers::ENEMY] = Layers::MOVING;
			objectToBroadPhaseLayer[ObjectLayers::GROUND] = Layers::NON_MOVING;
		}

		uint32_t GetNumBroadPhaseLayers() const override
		{
			return objectToBroadPhaseLayer.size();
		}

		void AddMapping(JPH::ObjectLayer _inOLayer, JPH::BroadPhaseLayer _inBLayer)
		{
			objectToBroadPhaseLayer[_inOLayer] = _inBLayer;
		}

		void ClearMappings() 
		{
			objectToBroadPhaseLayer.clear();
		}

		JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer _inLayer) const override
		{
			return objectToBroadPhaseLayer.at(_inLayer);
		}

		const char* GetBroadPhaseLayerName(const JPH::BroadPhaseLayer _inLayer) const override { return " "; }

	private:
		//JPH::BroadPhaseLayer Objects[3];
		//std::vector<JPH::BroadPhaseLayer> ObjectToBroadPhaseLayer;
		std::map<JPH::ObjectLayer,JPH::BroadPhaseLayer> objectToBroadPhaseLayer;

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
