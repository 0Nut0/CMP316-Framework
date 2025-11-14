#pragma once
#include "INuttyResourceManager.h"
#include "d3d11.h"
#include "OBJL/OBJ_Loader.h"
#include <map>
#include <wrl.h>
#include <DirectXTex.h>
using namespace Microsoft::WRL;

namespace Nutty 
{
	//resource instance created per mesh, contains the originals of any textures or models associatedwith the mesh, will be loaded once, the mesher will
	//check for an exisiting model here first before loading it again, resources here will be freed when this class is the only class to hold a reference to the texture
	//meshes material struct will get its pointers from here
	class Mesh;
	struct ModelResource 
	{
		Mesh* model;
	};
	struct TextureResource 
	{
		ComPtr<ID3D11Texture2D> texture;
	};

	class ResourceManager : public INuttyResourceManager 
	{
	public:
		ResourceManager(ID3D11Device* device, ID3D11DeviceContext* _context);
		~ResourceManager();

		

		void LoadTexture2D(wchar_t* _rID, wchar_t* _location) override;
		void LoadModel(wchar_t* _rID, wchar_t* _location) override;
		std::shared_ptr<TextureResource> GetTexture(wchar_t* _rID) override;

	private:
		void GetModel(wchar_t* _rID);
		ID3D11Device* device;
		ID3D11DeviceContext* context;
		objl::Loader* loader;

		std::map<wchar_t*, std::shared_ptr<TextureResource>> textureMap;
		std::map<wchar_t*, std::shared_ptr<ModelResource>> modelMap;
		//make obj loader live here and the d3d11 device and device cont
	};
}