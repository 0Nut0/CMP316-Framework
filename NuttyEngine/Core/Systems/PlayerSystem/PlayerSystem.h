#pragma once
//#include "SharedInterfaces/INuttyPlayerSystem.h"

#ifdef COMPILING
	#define PLAYERSYSTEM_API __declspec(dllexport)
#else
	#define PLAYERSYSTEM_API __declspec(dllimport)

#endif // COMPILING


#include "Systems/ECS/NuttyEntity.h"
#include "Helpers/NuttySearchHelpers.h"
namespace Nutty 
{
	class IECS;
	class ITransformer;
	class IPhysics;
	class IInput;
	class ICameraSystem;

	struct NuttyEntity;
	struct IResourceManager;

	class NuttyPlayerSystem
	{
	public:
		NuttyPlayerSystem();
		~NuttyPlayerSystem();

		void Init(IECS* _ecs, ITransformer* _transformSystem, IPhysics* _physics, IInput* _input, IResourceManager* _resourceSystem, ICameraSystem* _cameraSystem);
		void Shutdown();

		 void HandleInput();
		 void Update(float _dt);

		//since not player system interface anymore, we export these methods to this dll files export library so the linker can find the function 
		//bodies inside of the game 
		void PLAYERSYSTEM_API SetPosition(glm::vec3 _position,NuttyEntity& _playerEntity);
		void PLAYERSYSTEM_API SetRotation(glm::vec3 _rotation, NuttyEntity& _playerEntity);
		void PLAYERSYSTEM_API SetScale(glm::vec3 _scale, NuttyEntity& _playerEntity);

		//inline functions do not require exporting as the compiler copies them directly into the games translation unit
		template<typename ControllerType>
		requires std::derived_from<ControllerType, NuttyPlayerController>
		inline ControllerType* CreatePlayerControllerInstance(NuttyEntity& _playerEntity) 
		{
			//push back a player controller instance and assign its id to the player so the player can access that controllers data, controllers will be handled based on the player GameObject making a call to the system to handleInput passing id of the controller to handle
			//called inside of the player gameobject passing its entity
			playerControllers.emplace_back(new ControllerType(input, physics, transformSystem, ecs, _playerEntity));
			playerControllers.back()->Init();
			return (ControllerType*)playerControllers.back();
		};

		template<typename ControllerType>
		requires std::derived_from<ControllerType, NuttyPlayerController>
		ControllerType* GetPlayerControllerInstance(NuttyEntity& _playerEntity) 
		{
			return (ControllerType*)NuttySearchHelper::ControllerBinarySearch(playerControllers, _playerEntity.ent);

		};

		//delete later
		NuttyEntity& GetPlayerEntity();

	private:
		//delete later
		NuttyEntity playerEntity;
		IECS* ecs;
		ITransformer* transformSystem;
		IPhysics* physics;
		IInput* input;
		IResourceManager* resourceSystem;
		ICameraSystem* camSystem;


		//would like to use flat_map but My current MSVC version does not allow it. instead a vector with combined 
		std::vector<NuttyPlayerController*> playerControllers;
	};

}