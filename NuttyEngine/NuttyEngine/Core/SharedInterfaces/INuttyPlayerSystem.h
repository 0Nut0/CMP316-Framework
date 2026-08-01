#pragma once
#include "glm/glm.hpp"
#include <string>
namespace Nutty 
{
	class NuttyECS;
	class NuttyTransformer;
	class NuttyPhysics;
	class NuttyInput;
	class NuttyResourceManager;
	class NuttyCameraSystem;
	struct NuttyEntity;
	enum class PlayerState;
	struct INuttyPlayerSystem 
	{
		virtual void Init(NuttyECS* _ecs, NuttyTransformer* _transformSystem, NuttyPhysics* _physics, NuttyInput* _input, NuttyResourceManager* _resourceSystem, NuttyCameraSystem* _cameraSystem) = 0;
		virtual void Shutdown() = 0;

		virtual void HandleInput(float _dt) = 0;
		virtual void Update(float _dt) = 0;

		virtual void SetPosition(glm::vec3 _position) = 0;
		virtual void SetRotation(glm::vec3 _rotation) = 0;
		virtual void SetScale(glm::vec3 _scale) = 0;

		//helper for quickly making a player entity and its physics body
		virtual NuttyEntity* CreatePlayerEntity(const std::string& _name, float _health, float _moveSpeed, glm::vec3 _position, glm::vec3 _rotation, glm::vec3 _scale) = 0;
		virtual void SetPlayerState(PlayerState _state) = 0;

		virtual NuttyEntity& GetPlayerEntity() = 0;

		virtual ~INuttyPlayerSystem() = default;
	};
}