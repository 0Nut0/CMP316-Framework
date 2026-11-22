#pragma once
#include "glm/glm.hpp"



namespace Nutty 
{
	struct NuttyEntity;
	class NuttyITransformer 
	{
	public:
		virtual void Init() = 0;
		virtual void Update(float _dt) = 0;
		virtual ~NuttyITransformer() = default;

		virtual void SetEntityPosition(glm::vec3 position, NuttyEntity& _entity, bool _localChange = false) =0;
		virtual void SetEntityRotation(glm::vec3 _angles ,NuttyEntity& _entity, bool _localChange = false) =0;
		virtual void SetEntityScale(glm::vec3 position, NuttyEntity& _entity, bool _localChange = false) = 0;

		virtual void MakeEntityParentOf(const NuttyEntity& _parent, const NuttyEntity& _child) = 0;
		virtual void RemoveEntityParent(NuttyEntity* _child) = 0;

	};
}