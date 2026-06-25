#pragma once

#include "Jolt/jolt.h"
#include "Jolt/Physics/Collision/BroadPhase/BroadPhaseLayer.h"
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
	constexpr JPH::ObjectLayer MOVING(0u);
	constexpr JPH::ObjectLayer PLAYER(1u);
	constexpr JPH::ObjectLayer ENEMY(2u);
	constexpr JPH::ObjectLayer GROUND(3u);
	constexpr JPH::ObjectLayer NON_MOVING(4u);
	constexpr JPH::ObjectLayer COUNT(5u);
}
