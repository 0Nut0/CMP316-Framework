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





	//custome shared pointer like class to enable ref counts for some objects that need it and allow persistence for others
	template <typename T>
	class NuttyResourcePointer 
	{
	public:
		NuttyResourcePointer() 
		{
			init = true;
			resource = new T();
			base = resource;
		};
		~NuttyResourcePointer() 
		{
			delete base;
		};
		//remember to deref
		T* GetPtr() {return T };
		uint64_t refCount() { return refs; }

		void operator =(T* _resource) 
		{
			if (init) 
			{
				init = false;
				return;
			}

			std::type_info info = typeid(_resource);
			std::type_info this_info = typeid(this);

			//here we make sure we arent attempting to assign a mesh to a material and vice versa
			
			if ((info.name() == "NuttyMesh" && this_info.name() == "NuttyMaterial") || (info.name == "NuttyMaterial" && this_info.name == "NuttyMesh"))
			{
				return;
			}
			
			resource = _resource;
			refs++;
			
		}

		bool canBeDeleted;
	private:
		T* resource;
		T* base;
		uint64_t refs;
		bool init;

	};


	class NuttyResourceManager 
	{
	public:
		NuttyResourceManager();
		~NuttyResourceManager();

		//loads data directly into the model/texture map
		void LoadTexture(char* _resourceID,NuttyMaterialComponent* _materialComp,bool _isMemoryPersistent);
		void LoadModel(char* _resourceID,NuttyMeshComponent* _meshComp, bool _isMemoryPersistent);

		std::shared_ptr<NuttyMesh> GetTexture(char* _resourceID);
		std::shared_ptr<NuttyMaterial> GetModel(char* _resourceID);

		void ScanForUnusedAssets();
		float GetLastScanTimeSeconds();

	private:
		std::multimap<char*, std::pair<NuttyResourcePointer<NuttyMesh>*, NuttyResourcePointer<NuttyMaterial>*>> resourceMap;

		Nutty::NuttyOBJLoader* nutty_OBJLoader;
		float timeSinceLastScan;
	};
}