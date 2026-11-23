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
void Nutty::BroadPhaseInterface::AddLayer(CollisionLayers _layer, JPH::BroadPhaseLayer _bLayer)
{
	broadPhaseLayerMappings[_layer] = _bLayer;
}

JPH::BroadPhaseLayer Nutty::BroadPhaseInterface::GetBroadPhaseLayer(JPH::ObjectLayer _inLayer) const
{
	CollisionLayers layer = static_cast<CollisionLayers>(_inLayer);
	
	if (broadPhaseLayerMappings.contains(layer)) 
	{
		return broadPhaseLayerMappings.at(layer);
	}
	else 
	{
		_ASSERT("BROADPHASE LAYER MAPPING ENTRY NOT FOUND");
	}
}


const char* Nutty::BroadPhaseInterface::GetBroadPhaseLayerName(const JPH::BroadPhaseLayer _inLayer) const
{
	return nullptr;
}


//


//ObjectVsBroadPhaseLayerFilter:

bool Nutty::ObjectVsBroadPhaseLayerFilter::ShouldCollide(JPH::ObjectLayer _inLayer1, JPH::BroadPhaseLayer _inLayer2) const 
{
	//determines how a object layer should interact with a broadPhaseLayer

	return filterTable->ShouldCollide(_inLayer1, _inLayer2);
}

Nutty::ObjectVsBroadPhaseLayerFilter::ObjectVsBroadPhaseLayerFilter()
{
}

void Nutty::ObjectVsBroadPhaseLayerFilter::SetBroadphaseInterface(BroadPhaseInterface* _interface)
{
	broadPhaseInterface = _interface;
}

void Nutty::ObjectVsBroadPhaseLayerFilter::CreateFilterTable(const JPH::BroadPhaseLayerInterface& _bInterface, const JPH::ObjectLayerPairFilter& _objectPairFilter)
{
	filterTable = std::make_unique<JPH::ObjectVsBroadPhaseLayerFilterTable>(_bInterface, Layers::COUNT.GetValue(), _objectPairFilter, static_cast<unsigned int>(CollisionLayers::_END));
}



//


//ObjectPairFilter

bool Nutty::ObjectPairFilter::ShouldCollide(JPH::ObjectLayer _inLayer1, JPH::ObjectLayer _inLayer2) const 
{

	return filterTable->ShouldCollide(_inLayer1,_inLayer2);
}

Nutty::ObjectPairFilter::ObjectPairFilter()
{
	filterTable = std::make_unique<JPH::ObjectLayerPairFilterTable>(static_cast<unsigned int>(CollisionLayers::_END));
}

void Nutty::ObjectPairFilter::SetBroadphaseInterface(BroadPhaseInterface* _interface)
{
	broadPhaseInterface = _interface;
}

void Nutty::ObjectPairFilter::SetCollision(CollisionLayers _layer1, CollisionLayers _layer2, bool _canCollide)
{
	if (_canCollide) 
	{
		filterTable->EnableCollision(JPH::ObjectLayer(_layer1), JPH::ObjectLayer(_layer2));
	}
	else 
	{
		filterTable->DisableCollision(JPH::ObjectLayer(_layer1), JPH::ObjectLayer(_layer2));
	}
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