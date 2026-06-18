#pragma once
#include <string>
namespace Nutty 
{
	struct NuttyRenderInfoComponent 
	{
		std::string shader;
		bool visible;
		uint64_t renderState;
	};
}
