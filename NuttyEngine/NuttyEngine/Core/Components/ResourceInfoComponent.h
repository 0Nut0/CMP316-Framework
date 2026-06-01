#pragma once

namespace Nutty 
{
	//info for use with any system that needs to contact the resource manager for getting a mesh or texture
	struct NuttyResourceInfoComponent 
	{
		const char* resourceID;
		size_t resourceSize;
	};
}