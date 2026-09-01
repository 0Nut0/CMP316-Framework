
#pragma once 
#include "External/entt/entt.hpp"
namespace Nutty 
{
	class NuttyECS;
	class NuttyTimeManager 
	{
	public:

		NuttyTimeManager();
		~NuttyTimeManager();

		void Init(NuttyECS* _ecs);
		void Shutdown();
		void Update();
		//time since application began
		float ElapsedTime();
		//Frames per second
		float FPS();

		float DeltaTime();

		//listener function for the creation of time component
		void OnTimeComponentCreate(entt::registry& _reg, entt::entity _ent);

		void SetStepTime(bool _state);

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