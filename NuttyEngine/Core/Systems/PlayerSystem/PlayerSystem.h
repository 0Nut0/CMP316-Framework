#pragma once
#include "SharedInterfaces/INuttyPlayerSystem.h"
#include "Systems/ECS/NuttyEntity.h"

namespace Nutty 
{
	struct NuttyPlayerComponent;
	class NuttyPlayerSystem : public INuttyPlayerSystem
	{
	public:
		NuttyPlayerSystem();
		~NuttyPlayerSystem();

		void Init(NuttyECS* _ecs, NuttyTransformer* _transformSystem,NuttyPhysics* _physics, NuttyInput* _input, NuttyResourceManager* _resourceSystem, NuttyCameraSystem* _cameraSystem) override;
		void Shutdown() override;

		 void HandleInput(float _dt) override;
		 void Update(float _dt) override;

		void SetPosition(glm::vec3 _position) override;
		void SetRotation(glm::vec3 _rotation) override;
		void SetScale(glm::vec3 _scale) override;

		NuttyEntity* CreatePlayerEntity(const std::string& _name, float _health, float _moveSpeed, glm::vec3 _position, glm::vec3 _rotation, glm::vec3 _scale) override;
		void SetPlayerState(PlayerState _state);
		NuttyEntity& GetPlayerEntity() override;

	private:
		NuttyEntity playerEntity;
		NuttyECS* ecs;
		NuttyTransformer* transformSystem;
		NuttyPhysics* physics;
		NuttyInput* input;
		NuttyResourceManager* resourceSystem;
		NuttyCameraSystem* camSystem;
	};

}