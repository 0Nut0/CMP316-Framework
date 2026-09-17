#pragma once
//#include "SharedInterfaces/INuttyPlayerSystem.h"
#include "Systems/ECS/NuttyEntity.h"
#include "Helpers/NuttySearchHelpers.h"
namespace Nutty 
{
	class INuttyECS;
	class NuttyITransformer;
	class INuttyPhysics;
	class NuttyIInput;
	class NuttyICameraSystem;

	struct NuttyEntity;
	struct INuttyResourceManager;

	class NuttyPlayerSystem
	{
	public:
		NuttyPlayerSystem();
		~NuttyPlayerSystem();

		void Init(INuttyECS* _ecs, NuttyITransformer* _transformSystem, INuttyPhysics* _physics, NuttyIInput* _input, INuttyResourceManager* _resourceSystem, NuttyICameraSystem* _cameraSystem);
		void Shutdown();

		 void HandleInput();
		 void Update(float _dt);

		void SetPosition(glm::vec3 _position);
		void SetRotation(glm::vec3 _rotation);
		void SetScale(glm::vec3 _scale);

		template<typename ControllerType>
		requires std::derived_from<ControllerType, NuttyPlayerController>
		inline void CreatePlayerControllerInstance(NuttyEntity& _playerEntity) 
		{
			//push back a player controller instance and assign its id to the player so the player can access that controllers data, controllers will be handled based on the player GameObject making a call to the system to handleInput passing id of the controller to handle
			//called inside of the player gameobject passing its entity
			playerControllers.emplace_back(new ControllerType(input, physics, ecs, &_playerEntity));
			playerControllers.back()->Init();
		};

		template<typename ControllerType>
		requires std::derived_from<ControllerType, NuttyPlayerController>
		ControllerType* GetPlayerControllerInstance(NuttyEntity& _playerEntity) 
		{
			return (ControllerType*)NuttySearchHelper::ControllerBinarySearch(playerControllers, _playerEntity.ent);

		};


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