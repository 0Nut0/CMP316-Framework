#pragma once
//#include "SharedInterfaces/INuttyPlayerSystem.h"
#include "Systems/ECS/NuttyEntity.h"
//#include "NuttyPlayerController.h"
#include "Helpers/NuttySearchHelpers.h"
namespace Nutty 
{
	class INuttyECS;
	class NuttyITransformer;
	class INuttyPhysics;
	class NuttyIInput;
	class INuttyResourceManager;
	class NuttyICameraSystem;
	struct NuttyEntity;

	class NuttyPlayerSystem
	{
	public:
		NuttyPlayerSystem();
		~NuttyPlayerSystem();

		void Init(INuttyECS* _ecs, NuttyITransformer* _transformSystem, INuttyPhysics* _physics, NuttyIInput* _input, INuttyResourceManager* _resourceSystem, NuttyICameraSystem* _cameraSystem);
		void Shutdown() ;

		 void HandleInput() ;
		 void Update(float _dt) ;

		void SetPosition(glm::vec3 _position);
		void SetRotation(glm::vec3 _rotation);
		void SetScale(glm::vec3 _scale);

		template<typename ControllerType>
		requires std::derived_from<ControllerType, NuttyPlayerController>
		void CreatePlayerControllerInstance(NuttyEntity& _playerEntity);


		template<typename ControllerType>
		requires std::derived_from<ControllerType, NuttyPlayerController>
		ControllerType* GetPlayerControllerInstance(NuttyEntity& _playerEntity);


		NuttyEntity& GetPlayerEntity() ;

	private:
		NuttyEntity playerEntity;
		INuttyECS* ecs;
		NuttyITransformer* transformSystem;
		INuttyPhysics* physics;
		NuttyIInput* input;
		INuttyResourceManager* resourceSystem;
		NuttyICameraSystem* camSystem;


		//would like to use flat_map but My current MSVC version does not allow it. instead a vector with combined 
		std::vector<NuttyPlayerController*> playerControllers;
	};

}