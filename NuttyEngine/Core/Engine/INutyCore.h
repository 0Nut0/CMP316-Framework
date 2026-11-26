#pragma once

namespace Nutty 
{
	//interface for use in the entry point
	struct INuttyCore 
	{
		virtual void Init(float _displayWidth, float _displayHeight, float _renderNearPlane, float _renderFarPlane) = 0;
		virtual void Shutdown() = 0;
		virtual bool Run() = 0;
	};
}