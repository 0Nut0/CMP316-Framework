#include "BoundingBoxShader.h"
#include "Systems/MeshSytem/BoundingBox.h"
#include "Systems/MeshSytem/Mesh.h"
namespace Nutty
{


	BoundingBoxShader::BoundingBoxShader() : BaseShader()
	{
	}

	BoundingBoxShader::~BoundingBoxShader()
	{
	}

	void BoundingBoxShader::SubmitToRenderer(NuttyMesh* _mesh, NuttyMaterial* _material, int _view)
	{
		NuttyBoundingBox& boundBox = _mesh->boundingBox;

		bgfx::TransientVertexBuffer vertexBuffer;
		bgfx::TransientIndexBuffer indexBuffer;

		bgfx::allocTransientVertexBuffer(&vertexBuffer, boundBox.asVertices.size(), layout);
		bgfx::allocTransientIndexBuffer(&indexBuffer, boundBox.indices.size(), true);

		memcpy(indexBuffer.data, boundBox.indices.data(), sizeof(uint32_t) * boundBox.indices.size());
		memcpy(vertexBuffer.data, boundBox.asVertices.data(), sizeof(Vertex) * boundBox.asVertices.size());

		bgfx::setVertexBuffer(0, &vertexBuffer);
		bgfx::setIndexBuffer(&indexBuffer);
		bgfx::setState(renderStates);
		bgfx::submit(_view, program);
	}
	
	
}