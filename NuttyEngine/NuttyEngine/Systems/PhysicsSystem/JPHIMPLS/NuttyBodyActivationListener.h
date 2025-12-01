
#pragma once
#include "Jolt/Jolt.h"
#include "Jolt/Physics/Body/BodyActivationListener.h"
#include <iostream>



namespace JPH 
{
	class BodyID;
}


namespace Nutty 
{
	class NuttyECS;
	class NuttyBodyActivationListener : public JPH::BodyActivationListener
	{
	public:

		NuttyBodyActivationListener(Nutty::NuttyECS* _ecs);

		void OnBodyActivated(const JPH::BodyID& inBodyID, JPH::uint64 inBodyUserData) override;

		void OnBodyDeactivated(const JPH::BodyID& inBodyID, JPH::uint64 inBodyUserData) override;


	private:
		Nutty::NuttyECS* ecs;
	};


}




