#pragma once

namespace Nutty 
{
	struct INuttyApp 
	{
		virtual void Init() = 0;
		virtual void Shutdown() = 0;

		virtual ~INuttyApp() = default;
	};
}