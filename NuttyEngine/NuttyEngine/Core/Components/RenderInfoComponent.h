#pragma once
#include <string>
namespace Nutty
{
	enum class NuttyTopology 
	{
		TRI_LIST,
		TRI_STRIP,
		TRI_FAN,
		LINE,
		POINT
	};

	struct NuttyRenderInfoComponent 
	{
		std::string shader;
		bool visible;

		NuttyTopology topology;

	};
}
