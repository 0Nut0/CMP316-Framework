
#pragma once 
#include "External/entt/entt.hpp"
#include "SharedInterfaces/INuttyTimeManager.h"
#include <DirectXMath.h>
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
		double ElapsedTime() override;

		double GetConsumableTime();
		void SetConsumableTime(double _time);

		//Frames per second
		float FPS() override;

		float DeltaTime() override;

		//listener function for the creation of time component
		void OnTimeComponentCreate(entt::registry& _reg, entt::entity _ent);



		void SetStepTime(bool _state) override;

	private:
		double elapsedTime;
		int fps;
		double deltaTime;
		double frameTime;

		float prevTime;
		float currentTime;
		float consumableTime;
		bool stepTime;

		NuttyECS* ecs;
	};
}