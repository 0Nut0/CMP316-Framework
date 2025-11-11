
#pragma once
#include "d3d11.h"
#include <wrl.h>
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
		ComPtr<ID3D11ShaderResourceView> albedo; // basic colour texture of object
	};
	//store pointers to vertexBuffer, indexBuffer and material
	struct MeshComponent 
	{
		ComPtr<ID3D11Buffer> vertexBuffer;
		ComPtr<ID3D11Buffer> indexBuffer;

		Material material;
		MeshType type;
		D3D11_PRIMITIVE_TOPOLOGY topology;

		char* resourceGUID;


		int indexCount = 0;
		int vertexCount = 0;
	};
	struct MeshModelComponent 
	{
		std::vector<MeshComponent> meshes;
	};
}