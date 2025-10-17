#pragma	once
#include "Vertex.h"
#include <vector>
struct InstanceData
{
	//pointers to mesh data o here to be passed to gpu 
	ComPtr<ID3D11Buffer> vertexBuffer;
	ComPtr<ID3D11Buffer> indexBuffer;

	D3D11_PRIMITIVE_TOPOLOGY top;
	char* resourceGUID;
};