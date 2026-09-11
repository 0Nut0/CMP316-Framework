#pragma once 

namespace Nutty 
{
	struct TimeComponent 
	{
		float targetTime = 0.f;
		float currentTime = 0.f;

		float startTime = 0.f;
		bool timeMet = false;
	};
}