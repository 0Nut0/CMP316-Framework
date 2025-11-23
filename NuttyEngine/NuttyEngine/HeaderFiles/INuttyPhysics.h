
#pragma once

#include <vector>

#include "Jolt/Core/Core.h"


namespace Nutty 
{
	class INuttyPhysics 
	{
	public:
		virtual ~INuttyPhysics() = default;
		virtual void Init(JPH::uint _maxBodies = 2048, JPH::uint _maxBodyMutexes = 0, JPH::uint _maxBodyPairs = 1024, JPH::uint _maxContactConstraints = 1024) = 0;
		virtual void Reset() = 0;
		virtual void GetBody() = 0;

	};
}