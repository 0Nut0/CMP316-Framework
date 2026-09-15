#pragma once
#include "SharedInterfaces/INuttyPlayerSystem.h"
#include "Systems/ECS/NuttyEntity.h"
//#include "NuttyPlayerController.h"
namespace Nutty 
{
	class NuttyPlayerSystem : public INuttyPlayerSystem
	{
	public:
		NuttyPlayerSystem();
		~NuttyPlayerSystem();

		void Init(INuttyECS* _ecs, NuttyITransformer* _transformSystem, INuttyPhysics* _physics, NuttyIInput* _input, INuttyResourceManager* _resourceSystem, NuttyICameraSystem* _cameraSystem) override;
		void Shutdown() override;

		 void HandleInput() override;
		 void Update(float _dt) override;

		void SetPosition(glm::vec3 _position) override;
		void SetRotation(glm::vec3 _rotation) override;
		void SetScale(glm::vec3 _scale) override;

		void CreatePlayerControllerInstance(NuttyEntity& _playerEntity) override;
		NuttyPlayerController* GetPlayerControllerInstance(NuttyEntity& _playerEntity) override;

		NuttyEntity& GetPlayerEntity() override;

	private:
		NuttyEntity playerEntity;
		INuttyECS* ecs;
		NuttyITransformer* transformSystem;
		INuttyPhysics* physics;
		NuttyIInput* input;
		INuttyResourceManager* resourceSystem;
		NuttyICameraSystem* camSystem;


		//std::map<entt::entity, std::unique_ptr<NuttyPlayerController>> playerControllers;
	};

}