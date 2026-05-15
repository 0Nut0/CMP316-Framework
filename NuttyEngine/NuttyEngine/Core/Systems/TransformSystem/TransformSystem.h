
#pragma once
#include "DirectXMath.h"
#include "PrivateInterfaces/NuttyITransformer.h"

using namespace DirectX;
//basic system to update all transformable objects quaternion rotations
namespace Nutty 
{
	class NuttyECS;
	
	class NuttyTransformer : public NuttyITransformer 
	{
	public: 
		NuttyTransformer(NuttyECS* _ecs);
		~NuttyTransformer();
		void Update(float _dt) override;
	private:
		void UpdateLocalTransform(NuttyEntity _entity);

		NuttyECS* ecs;
	};
}