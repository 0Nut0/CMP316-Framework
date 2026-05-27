#pragma once
//#include "INuttyResourceManager.h"

#include "bgfx/bgfx.h"
#include <map>
#include "External/OBJL/OBJ_Loader.h"
#include "Systems/MeshSytem/Mesh.h"
#include "External/OBJL/NuttyOBJL/NuttyOBJL.h"
namespace Nutty 
{
	struct NuttyMeshComponent;
	struct NuttyMaterialComponent;

	class NuttyResourceManager 
	{
	public:
		NuttyResourceManager();
		~NuttyResourceManager();

		//loads data directly into the model/texture map
		void LoadTexture(char* _resourceID,NuttyMaterialComponent* _materialComp);
		void LoadModel(char* _resourceID,NuttyMeshComponent* _meshComp);

		std::shared_ptr<NuttyMesh> GetTexture(char* _resourceID);
		std::shared_ptr<NuttyMaterial> GetModel(char* _resourceID);

	private:
		std::multimap<char*, NuttyMesh, NuttyMaterial> resources;

		Nutty::NuttyOBJLoader* nutty_OBJLoader;
	};
}