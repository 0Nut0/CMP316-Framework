#include "BroadphaseInterface.h"

//BroadPhaseLayerInterface

Nutty::BroadPhaseInterface::BroadPhaseInterface()
{
}

Nutty::BroadPhaseInterface::~BroadPhaseInterface()
{
}

uint32_t Nutty::BroadPhaseInterface::GetNumBroadPhaseLayers() const
{
	return Layers::COUNT.GetValue();
}

//layer data overlapIgnoreCollide array should already be initialised before calling this
void Nutty::BroadPhaseInterface::AddLayer(CollisionLayers _layer, Nutty::CollisionLayerData& _layerData, bool _isMovingObject)
{
	//add collision mapping
	JPH::BroadPhaseLayer layer = Layers::NON_MOVING;
	if (_isMovingObject)
	{
		layer = Layers::MOVING;
	}
	_layerData.isMovingObject = _isMovingObject;
	_layerData.broadPhaseLayer = layer.GetValue();
	_layerData.objectLayer = static_cast<int>(_layer);

	collisionLayerMappings[_layer] = _layerData;

}

JPH::BroadPhaseLayer Nutty::BroadPhaseInterface::GetBroadPhaseLayer(JPH::ObjectLayer _inLayer) const
{
	//object layer and broadphase layer are both in order integers so just cast the Object layer to the enum class for collisionLayers
	//then return a new broadphase layer for that integer value
	
	const Nutty::CollisionLayers layer = static_cast<Nutty::CollisionLayers>(_inLayer);
	
	return JPH::BroadPhaseLayer(collisionLayerMappings.at(layer).broadPhaseLayer);
}

Nutty::CollisionLayerData& Nutty::BroadPhaseInterface::GetLayerData(Nutty::CollisionLayers _layer)
{
	return collisionLayerMappings[_layer];
}

const char* Nutty::BroadPhaseInterface::GetBroadPhaseLayerName(const JPH::BroadPhaseLayer _inLayer) const
{
	return nullptr;
}

void Nutty::BroadPhaseInterface::AddMapping(JPH::ObjectLayer _inOLayer, JPH::BroadPhaseLayer _inBLayer) 
{
	
}

//


//ObjectVsBroadPhaseLayerFilter:

bool Nutty::ObjectVsBroadPhaseLayerFilter::ShouldCollide(JPH::ObjectLayer _inlayer1, JPH::BroadPhaseLayer _inLayer2) const 
{
	//determines how a object layer should interact with a broadPhaseLayer
	CollisionLayerData& data = broadPhaseInterface->GetLayerData(static_cast<CollisionLayers>(_inlayer1));

	if (data.isMovingObject && _inLayer2 == Layers::MOVING)
		return true;
	else if (data.isMovingObject && _inLayer2 == Layers::NON_MOVING)
		return true;
	else if(!data.isMovingObject && _inLayer2 == Layers::NON_MOVING)
		return false;

	return false;
}

void Nutty::ObjectVsBroadPhaseLayerFilter::SetBroadphaseInterface(BroadPhaseInterface* _interface)
{
	broadPhaseInterface = _interface;
}



//


//ObjectPairFilter

bool Nutty::ObjectPairFilter::ShouldCollide(JPH::ObjectLayer _inLayer1, JPH::ObjectLayer _inLayer2) const 
{
	//should determine if two object layers can collide with eachother
	CollisionLayerData& data = broadPhaseInterface->GetLayerData(static_cast<CollisionLayers>(_inLayer1));

	//access the array of object layer 1 and see if its allowed to collide with object layer 2

	int index = static_cast<int>(_inLayer2);

	//grab the sub array that has the bools for ignore , overlap , block. in that order
	bool block = data.IgnoreOverlapBlock[index][2];

	//only need to know if collision is possible so check if this layer can block the other ignore and overlap will be checked inside the contact listener
	if (block)
		return true;

	return false;

}

void Nutty::ObjectPairFilter::SetBroadphaseInterface(BroadPhaseInterface* _interface)
{
	broadPhaseInterface = _interface;
}


//

//BroadPhaseLayerFilter


bool Nutty::BroadphaseLayerFilter::ShouldCollide(JPH::BroadPhaseLayer _inlayer) const
{
	//allows testing on all layers
	return true;
}

void Nutty::BroadphaseLayerFilter::SetBroadphaseInterface(BroadPhaseInterface* _interface)
{
	broadPhaseInterface = _interface;
}

//