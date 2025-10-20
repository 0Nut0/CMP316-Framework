#pragma	once
#include "Vertex.h"
#include <vector>
#include <wrl.h>

using namespace Microsoft::WRL;
struct InstanceData
{
	//pointers to mesh data o here to be passed to gpu 
	//meshData
	ComPtr<ID3D11Buffer> vertexBuffer;
	ComPtr<ID3D11Buffer> indexBuffer;
	int indexCount;
	int vertexCount;

	DirectX::XMMATRIX WorldMatrix;
	DirectX::XMMATRIX OrthoMatrix;
	DirectX::XMMATRIX viewMatrix;


	char* resourceGUID;
	D3D11_PRIMITIVE_TOPOLOGY top;

	//imGuiRelated
	DirectX::XMFLOAT3 position;


};