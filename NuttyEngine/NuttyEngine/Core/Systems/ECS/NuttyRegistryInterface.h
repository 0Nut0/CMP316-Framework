
#pragma once


namespace Nutty
{
	struct INuttyRegistry 
	{
		virtual void AddComponent()
		virtual ~INuttyRegistry() = default;
	};
}