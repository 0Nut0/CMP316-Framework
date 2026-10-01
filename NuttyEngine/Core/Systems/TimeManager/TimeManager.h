
#pragma once 
#include "External/entt/entt.hpp"
#include "SharedInterfaces/INuttyTimeManager.h"

#include "SDL3/SDL_time.h"
namespace Nutty 
{
	class NuttyECS;
	class Logger;
	class NuttyTimeManager : public INuttyTimeManager
	{
	public:

		NuttyTimeManager();
		~NuttyTimeManager();

		void Init(NuttyECS* _ecs, Logger* _logger);
		void Shutdown();
		void Update();
		//time since application began
		float ElapsedTime() override;

		float GetConsumableTime();
		void SetConsumableTime(float _time);

		//Frames per second
		float FPS() override;

		float DeltaTime() override;
		float FixedDeltaTime() override;

		//listener function for the creation of time component
		void OnTimeComponentCreate(entt::registry& _reg, entt::entity _ent);


		void GetRealTime(SDL_Time* _ticks);


		void SetStepTime(bool _state) override;

	private:
		float elapsedTime;
		int fps;
		float deltaTime;
		float fixedDeltaTime;

		uint64_t prevTime;
		uint64_t currentTime;
		float consumableTime;
		bool stepTime;

		NuttyECS* ecs;
		Logger* logger;
	};
}