
#pragma once 
#include "DirectXMath.h"

struct Vertex
{
	Vertex(float x, float y, float z) : position(x, y, z) 
	{};

	DirectX::XMFLOAT3 position;

};