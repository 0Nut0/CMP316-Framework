#pragma once

namespace Nutty 
{
	struct INuttyCore 
	{
		virtual void Init(float _displayWidth, float _displayHeight, float _renderNearPlane, float _renderFarPlane) = 0;
		virtual void Shutdown() = 0;
		virtual bool Run() = 0;
	};
}