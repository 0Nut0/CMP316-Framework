#pragma once
#include "glm/glm.hpp"
namespace Nutty 
{
	class IECS;
	class ITransformer;
	class IPhysics;
	class IInput;
	class IResourceManager;
	class ICameraSystem;
	class NuttyPlayerController;
	struct NuttyEntity;

	struct IPlayerSystem 
	{
	protected:
		
	public:
		virtual void Init(IECS* _ecs, ITransformer* _transformSystem, IPhysics* _physics, IInput* _input, IResourceManager* _resourceSystem, ICameraSystem* _cameraSystem) = 0;
		virtual void Shutdown() = 0;

		virtual void HandleInput() = 0;
		virtual void Update(float _dt) = 0;

		virtual void SetPosition(glm::vec3 _position) = 0;
		virtual void SetRotation(glm::vec3 _rotation) = 0;
		virtual void SetScale(glm::vec3 _scale) = 0;

			
		virtual NuttyPlayerController* GetPlayerControllerInstance(NuttyEntity& _playerEntity) =0;

		virtual NuttyEntity& GetPlayerEntity() = 0;

		virtual ~IPlayerSystem() = default;
	};
}