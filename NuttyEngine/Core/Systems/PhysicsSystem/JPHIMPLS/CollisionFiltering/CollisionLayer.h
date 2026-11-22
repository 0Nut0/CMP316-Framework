#pragma once 
#include <array>
#include "Collision/CollisionLayers.h"

#include <flat_map>
#include <tuple>
namespace Nutty 
{
	struct CollisionLayerData
	{

		 //std::array<std::array<bool, static_cast<int>(Nutty::CollisionLayers::_END)>, 3> IgnoreOverlapBlock;
		 //std::array<std::array<bool,3>,static_cast<int>(Nutty::CollisionLayers::_END)> IgnoreOverlapBlock;
		
		//filter table defining how the key layer behaves against
		
		int broadPhaseLayer = 0;
		int objectLayer = 0;
		 
		bool isMovingObject = false;
		bool blockAll = false;
		bool ignoreAll = false;
		bool overlapAll = false;

		 //2d array. Creates grid to be able to do lookups for allowed collisions against layers
	};
}