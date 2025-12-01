
#pragma once
#include "d3d11.h"
#include <wrl.h>
#include <string>
using namespace Microsoft::WRL;

namespace Nutty 
{
	enum MeshType 
	{
		CUBE,
		SPHERE,
		PLANE,
		MODEL
	};
	struct Material 
	{
		//textures
		//ComPtr<ID3D11ShaderResourceView> albedo; // basic colour texture of object
		char* resourceGUID;

	};
	//store pointers to vertexBuffer, indexBuffer and material
	struct Mesh 
	{
		ComPtr<ID3D11Buffer> vertexBuffer;
		ComPtr<ID3D11Buffer> indexBuffer;

		D3D11_PRIMITIVE_TOPOLOGY topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

		int indexCount = 0;
		int vertexCount = 0;
	};
	struct MeshComponent 
	{
		std::vector<Mesh> meshes;
		MeshType type;
		Material material;
		//if model
		std::string location;
	};
}