
#pragma once
#include "Jolt/Jolt.h"
#include "Jolt/Physics/Body/BodyActivationListener.h"
#include <iostream>
#include "ECS.h"


namespace JPH 
{
	class BodyID;
}


namespace Nutty 
{
	class NuttyBodyActivationListener : public JPH::BodyActivationListener
	{
	public:

		NuttyBodyActivationListener(entt::registry* _reg);

		void OnBodyActivated(const JPH::BodyID& inBodyID, JPH::uint64 inBodyUserData) override;

		void OnBodyDeactivated(const JPH::BodyID& inBodyID, JPH::uint64 inBodyUserData) override;


	private:
		entt::registry* currentRegistry;
	};


}




