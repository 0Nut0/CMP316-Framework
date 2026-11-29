#pragma once
#include <string>
namespace Nutty
{
	enum class Topology 
	{
		TRI_LIST,
		TRI_STRIP,
		TRI_FAN,
		LINE,
		POINT
	};

	struct RenderInfoComponent 
	{
		std::string shader = "DefaultShader";
		bool visible = true;
		bool depth = true;
		Topology topology = Topology::TRI_LIST;

	};
}
