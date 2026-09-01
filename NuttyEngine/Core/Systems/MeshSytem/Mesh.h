
#include "bgfx/bgfx.h"
#include <vector>
#include "Systems/MeshSytem/BoundingBox.h"
namespace Nutty 
{

	/*enum class NuttyMeshType 
	{
		CUBE
	};*/



	struct NuttyMaterial 
	{
		bgfx::TextureHandle albedo = BGFX_INVALID_HANDLE;
		bgfx::TextureHandle normal = BGFX_INVALID_HANDLE;
		bgfx::TextureHandle reflection = BGFX_INVALID_HANDLE;
		bgfx::TextureHandle roughness = BGFX_INVALID_HANDLE;
		bgfx::TextureHandle occlusion = BGFX_INVALID_HANDLE;

	};

	struct NuttyMesh 
	{
		bgfx::VertexBufferHandle vertexBuffer;
		bgfx::IndexBufferHandle indexBuffer;
		bgfx::Topology topology;
		NuttyBoundingBox boundingBox;

		
	};
}