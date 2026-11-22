
#pragma once
#include "PrivateInterfaces/NuttyITransformer.h"



//basic system to update all transformable objects quaternion rotations
namespace Nutty 
{



	class NuttyECS;
	class NuttyPhysics;
	class NuttyResourceManager;
	struct NuttyTransformComponent;
	class NuttyTransformer : public NuttyITransformer 
	{
	public: 
		NuttyTransformer(NuttyECS* _ecs, NuttyPhysics* _physics, NuttyResourceManager* _resourceManager);
		~NuttyTransformer();
		void Init() override;
		void Update(float _dt) override;

		//these communicate with physics
		void SetEntityPosition(glm::vec3 position, NuttyEntity& _entity,bool _localChange = false) override;
		void SetEntityRotation(glm::vec3 _angles, NuttyEntity& _entity, bool _localChange = false)override;
		void SetEntityScale(glm::vec3 _scale, NuttyEntity& _entity, bool _localChange = false) override;
		



		void MakeEntityParentOf(const NuttyEntity& _parent,const NuttyEntity& _child) override;
		void RemoveEntityParent(NuttyEntity* _child) override;
	private:
		void UpdateTransform(NuttyEntity& _entity);
		Nutty::NuttyTransformComponent GetParentTransform(NuttyEntity* _entity);

		NuttyECS* ecs;
		NuttyPhysics* physics;
		NuttyResourceManager* resourceManager;
	};
}