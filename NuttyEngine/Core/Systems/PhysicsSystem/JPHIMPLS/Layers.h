#pragma once

#include "Jolt/jolt.h"
#include "Jolt/Physics/Collision/BroadPhase/BroadPhaseLayer.h"

//constexpression used to prevent multiple definitions of this in the compiler however provides these to all TU that include this file. will look into this later
//broadphase layers, our object layers eventualy get catagorised into these Broadphase layers to jolt can skip unnescassary checks
namespace Layers
{
	 constexpr JPH::BroadPhaseLayer NON_MOVING(0u);
	 constexpr JPH::BroadPhaseLayer MOVING(1u);
	 constexpr JPH::BroadPhaseLayer COUNT(2u);
}
//object layers. for now refers to moving and non moving objects


namespace ObjectLayers
{
	constexpr JPH::ObjectLayer PLAYER(0u);
	constexpr JPH::ObjectLayer GROUND(1u);
	constexpr JPH::ObjectLayer COUNT(2u);
}
