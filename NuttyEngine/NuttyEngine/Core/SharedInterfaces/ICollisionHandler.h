#pragma once
#include "Systems/PhysicsSystem/PhysicsUtils.h"
namespace Nutty 
{
	class INuttyECS;
	
	struct NuttyEntity;
	struct NuttyICollisionHandler 
	{
		virtual void OnCollisionEnter(NuttyEntity* _entity1, NuttyEntity* _entity2) = 0;
		virtual ~NuttyICollisionHandler() = default;

	};
}