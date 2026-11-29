#pragma once

namespace Nutty 
{
	struct INuttyTimeManager 
	{
		virtual ~INuttyTimeManager() = default;
		virtual float ElapsedTime() = 0;
		virtual float GetConsumableTime() = 0;
		virtual void SetConsumableTime(float _time) = 0;
		virtual float FPS() = 0;
		virtual float DeltaTime() = 0;
		virtual float FixedDeltaTime() = 0;
		virtual void SetStepTime(bool _state) = 0;
		virtual void Reset() = 0;
	};
}