#pragma once

namespace Nutty 
{
	struct INuttyTimeManager 
	{
		virtual ~INuttyTimeManager() = default;
		virtual double ElapsedTime() = 0;
		virtual double AccumulatedTime() = 0;
		virtual void SetAccumulatedTime(double _time) = 0;
		virtual float FPS() = 0;
		virtual float DeltaTime() = 0;
		virtual void SetStepTime(bool _state) = 0;
	};
}