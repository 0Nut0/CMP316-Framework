
#pragma once
#include <string>


namespace Nutty 
{

	struct NuttyMesh;
	enum class NuttyMeshType;
	struct NuttyMaterial;

	struct MeshComponent 
	{
		std::vector<NuttyMesh*> meshes;
		NuttyMeshType type;
		NuttyMaterial* material;
		std::string location;
	};
}