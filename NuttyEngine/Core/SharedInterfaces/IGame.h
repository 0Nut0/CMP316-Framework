#pragma once
namespace Nutty 
{
	struct IGame 
	{
		virtual void Init() = 0;
		virtual ~IGame() = default;
	};
}