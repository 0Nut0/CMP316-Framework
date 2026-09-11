
#pragma once 
#include "External/entt/entt.hpp"
#include "SharedInterfaces/INuttyTimeManager.h"
namespace Nutty 
{
	class NuttyECS;
	class NuttyTimeManager : public INuttyTimeManager
	{
	public:

		NuttyTimeManager();
		~NuttyTimeManager();

		void Init(NuttyECS* _ecs);
		void Shutdown();
		void Update();
		//time since application began
		float ElapsedTime() override;
		//Frames per second
		float FPS() override;

		float DeltaTime() override;

		//listener function for the creation of time component
		void OnTimeComponentCreate(entt::registry& _reg, entt::entity _ent);

		void SetStepTime(bool _state) override;

	private:
		float elapsedTime;
		float fps;
		float deltaTime;

		float prevTime;
		float currentTime;

		bool stepTime;

		NuttyECS* ecs;
	};
}