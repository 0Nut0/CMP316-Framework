
#pragma once
#include "DirectXMath.h"
#include "PrivateInterfaces/NuttyITransformer.h"

using namespace DirectX;
//basic system to update all transformable objects quaternion rotations
namespace Nutty 
{
	class NuttyECS;
	class NuttyPhysics;
	class NuttyResourceManager;
	class NuttyTransformer : public NuttyITransformer 
	{
	public: 
		NuttyTransformer(NuttyECS* _ecs, NuttyPhysics* _physics, NuttyResourceManager* _resourceManager);
		~NuttyTransformer();
		void Init() override;
		void Update(float _dt) override;

		//these communicate with physics
		void SetEntityPosition(glm::vec3 position, NuttyEntity& _entity) override;
		void SetEntityRotation(glm::vec3 _angles, NuttyEntity& _entity) override;
		void SetEntityScale(glm::vec3 position, NuttyEntity& _entity) override;
	private:
		void UpdateLocalTransform(NuttyEntity& _entity);

		NuttyECS* ecs;
		NuttyPhysics* physics;
		NuttyResourceManager* resourceManager;
	};
}