#pragma once
#include "glm/glm.hpp"
namespace Nutty 
{
	class INuttyECS;
	class NuttyITransformer;
	class INuttyPhysics;
	class NuttyIInput;
	class INuttyResourceManager;
	class NuttyICameraSystem;
	class NuttyPlayerController;
	struct NuttyEntity;

	struct INuttyPlayerSystem 
	{
	protected:
		
	public:
		virtual void Init(INuttyECS* _ecs, NuttyITransformer* _transformSystem, INuttyPhysics* _physics, NuttyIInput* _input, INuttyResourceManager* _resourceSystem, NuttyICameraSystem* _cameraSystem) = 0;
		virtual void Shutdown() = 0;

		virtual void HandleInput() = 0;
		virtual void Update(float _dt) = 0;

		virtual void SetPosition(glm::vec3 _position) = 0;
		virtual void SetRotation(glm::vec3 _rotation) = 0;
		virtual void SetScale(glm::vec3 _scale) = 0;

		//helper for quickly making a player entity and its physics body

		//virtual void CreatePlayerControllerInstance(NuttyEntity& _entity) = 0;
	
		
		
		virtual NuttyPlayerController* GetPlayerControllerInstance(NuttyEntity& _playerEntity) =0;

		virtual NuttyEntity& GetPlayerEntity() = 0;

		virtual ~INuttyPlayerSystem() = default;
	};
}