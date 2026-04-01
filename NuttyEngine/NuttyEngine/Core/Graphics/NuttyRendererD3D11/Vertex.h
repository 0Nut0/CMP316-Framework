
#pragma once 
#include "DirectXMath.h"
#include <vector>
struct Vertex
{
	Vertex() = default;
	Vertex(DirectX::XMFLOAT4 _position,DirectX::XMFLOAT2 _texCoord, DirectX::XMFLOAT3 _normal)
	{
		position = _position;
		normal = _normal;
		texCoord = _texCoord;
	}
	DirectX::XMFLOAT4 position;
	DirectX::XMFLOAT3 normal;
	DirectX::XMFLOAT2 texCoord;

};

struct VertexBufferType 
{
	std::vector<Vertex> vertexBuffer;
};

struct IndexBufferType 
{
	std::vector<unsigned long> indexBuffer;
};

