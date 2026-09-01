#pragma once
#include "Jolt/Jolt.h"
#include "Jolt/Physics/Collision/ObjectLayer.h"

namespace Nutty 
{
	inline constexpr uint32_t CompactToSingleInt(JPH::ObjectLayer _a, JPH::ObjectLayer _b)
	{
		//pack both layers into 32 bit int
		//shifting _a integer value down 16 to place _b in after it
		uint32_t a_AsInt = static_cast<uint32_t>(_a);
		uint32_t b_AsInt = static_cast<uint32_t>(_b);
		//this counters jolts random body order on collision, in an event where the player is actually body 2 instad of 1, it will swap the values round
		if (_a > _b) 
		{
			std::swap(a_AsInt, b_AsInt);
		}

		//shift a by 16 bits to the left and place b in after it
		uint32_t key = a_AsInt << 16 | b_AsInt;

		return key;

	}
}