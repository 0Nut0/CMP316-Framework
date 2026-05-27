
#include "bgfx/bgfx.h"
#include <vector>
namespace Nutty 
{

	/*enum class NuttyMeshType 
	{
		CUBE
	};*/

	struct NuttyMaterial 
	{
		bgfx::TextureHandle albedo;
		bgfx::TextureHandle normal;
		bgfx::TextureHandle reflection;
		bgfx::TextureHandle roughness;
		bgfx::TextureHandle occlusion;

	};

	struct NuttyMesh 
	{
		bgfx::VertexBufferHandle vertexBuffer;
		bgfx::VertexBufferHandle indexBuffer;
		bgfx::Topology topology;
		NuttyMaterial  material;
	};
}