#pragma once 
#include <array>
#include "Collision/CollisionLayers.h"


namespace Nutty 
{
	struct CollisionLayerData
	{

		 //std::array<std::array<bool, static_cast<int>(Nutty::CollisionLayers::_END)>, 3> IgnoreOverlapBlock;
		 std::array<std::array<bool,3>,static_cast<int>(Nutty::CollisionLayers::_END)> IgnoreOverlapBlock;
		 int broadPhaseLayer = 0;
		 int objectLayer = 0;
		 bool isMovingObject = false;
		 bool detectedByRayCast = false;

		 //2d array. Creates grid to be able to do lookups for allowed collisions against layers
	};
}