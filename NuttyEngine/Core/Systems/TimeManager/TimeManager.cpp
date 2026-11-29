#include "TimeManager.h"
#include "Components/TimeComponent.h"
#include "Systems/ECS/NuttyECS.h"
#include "SDL3/SDL.h"
#include <iostream>
#include "Systems/Logger/Logger.h"

namespace Nutty 
{
	NuttyTimeManager::NuttyTimeManager()
	{
		stepTime = true;
		prevTime = 0.f;
		currentTime = 0.f;
		deltaTime = 0.f;
		elapsedTime = 0.f;
		//fixedDeltaTime = 1.f / 60.f;
		fixedDeltaTime = 0.001f;
		consumableTime = 0.f;
	}

	NuttyTimeManager::~NuttyTimeManager()
	{
		
	}


	void NuttyTimeManager::Init(NuttyECS* _ecs) 
	{
		//add entt listener for the creation of a timeComponent
		/*entt::delegate<TimeComponent()> del;
			del.connect<NuttyTimeManager::OnTimeComponentCreate>();
		*/
		ecs = _ecs;

		ecs->SetCurrentRegistry(REGISTRY::MAIN); 
		ecs->Registry()->on_construct<Nutty::TimeComponent>().connect<&NuttyTimeManager::OnTimeComponentCreate>(this);
		//ecs->SetCurrentRegistry(REGISTRY::DEBUG);
		//ecs->Registry()->on_construct<TimeComponent>().connect<&NuttyTimeManager::OnTimeComponentCreate>(this);


	}

	void NuttyTimeManager::Shutdown() 
	{
		ecs->SetCurrentRegistry(REGISTRY::MAIN);
		ecs->Registry()->on_construct<TimeComponent>().disconnect<&NuttyTimeManager::OnTimeComponentCreate>(this);
		//ecs->SetCurrentRegistry(REGISTRY::DEBUG);
		//ecs->Registry()->on_construct<TimeComponent>().disconnect<&NuttyTimeManager::OnTimeComponentCreate>(this);
	}

	void NuttyTimeManager::OnTimeComponentCreate(entt::registry& _reg, entt::entity _ent)
	{
		//save the start time of the time component
		TimeComponent* timeComponent = _reg.try_get<TimeComponent>(_ent);
		if (timeComponent) 
		{
			timeComponent->startTime = elapsedTime;
		}
	}

	void NuttyTimeManager::GetRealTime(SDL_Time* _ticks)
	{
		SDL_GetCurrentTime(_ticks);
	}



	void NuttyTimeManager::SetStepTime(bool _state)
	{
		stepTime = _state;
	}
	
	void NuttyTimeManager::Update() 
	{
		fps = 1.f / deltaTime;
			
		
		if (stepTime) {
		
			prevTime = currentTime;
			currentTime = SDL_GetTicks();
			
//			calculate delta time in seconds
			deltaTime = (currentTime - prevTime)/ 1000.f;
			
			std::cout << "\r DeltaTime" << deltaTime << " || Consumable Time" << consumableTime << " || ElapsedTime :" << elapsedTime << std::flush;
			elapsedTime += deltaTime;

			//consumable time. will allow for a fixed update rate of certain systems so on different machines they update at the same time

			//clamp dt if it ever runs over. good if you tab out so tabbign bac in doesnt break stuff
			if (deltaTime >= fixedDeltaTime)
				deltaTime = fixedDeltaTime;

			consumableTime +=deltaTime;

			//put a slight clamp on deltaTime 


			//std::cout << "deltaTime :" << deltaTime << std::endl;
			
			//check each time component to see if its target time has been met
			auto mainView = ecs->Registry()->view<TimeComponent>();

			for (auto[entity , timeComponent] : mainView.each())
			{
				//check target time first
				if ( !timeComponent.timeMet && timeComponent.currentTime >= timeComponent.targetTime) 
				{
					timeComponent.timeMet = true;
				}
				else //otherwise step the time on the time component
				{
					timeComponent.currentTime += (elapsedTime - timeComponent.currentTime);
				}
			}



		}

	}

	void NuttyTimeManager::Reset()
	{
		elapsedTime = 0;
		deltaTime = 0;
		consumableTime = 0;
		currentTime = 0;
		prevTime = 0;
	}

	float NuttyTimeManager::ElapsedTime()
	{
		return deltaTime;
	}

	float NuttyTimeManager::GetConsumableTime()
	{
		return consumableTime;
	}

	void NuttyTimeManager::SetConsumableTime(float _time)
	{
		consumableTime = _time;
	}

	float NuttyTimeManager::FPS()
	{
		return fps;
	}

	float NuttyTimeManager::DeltaTime()
	{
		return deltaTime;
	}
	float NuttyTimeManager::FixedDeltaTime()
	{
		return fixedDeltaTime;
	}
}

