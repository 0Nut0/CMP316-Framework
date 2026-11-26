#include "BaseShader.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "ResourceManager/NuttyFileLoader.h"
#include "bx/filepath.h"
#include "Components/ResourceInfoComponent.h"
#include "ResourceManager/ResourceManager.h"
#include "Components/RenderInfoComponent.h"
#include "glm/gtc/type_ptr.hpp"
//#include "Graphics/NuttyRenderer_BGFX/Renderer/Vertex.h"

namespace Nutty 
{
	BaseShader::BaseShader() 
	{
		vsh.idx = 0;
		psh.idx = 0;
	}
	BaseShader::~BaseShader() 
	{

	}

	void BaseShader::Init() 
	{
		//create shaderUniforms
		//u_mvp = bgfx::ateUniform("u_modelViewProj", bgfx::UniformType::Mat4);
		u_sampler = bgfx::createUniform("u_Sampler", bgfx::UniformType::Sampler);
	}

	void BaseShader::ShutDown() 
	{
	}

	void BaseShader::loadShaders(const char* _vs, const char* _ps, NuttyFileLoader* _fileLoader)
	{
		//open the shader files and read out their data into a bgfx::Memory object

		bx::FilePath vertexShaderPath = _vs;
		bx::FilePath pixelShaderPath = _ps;

		//load vertexShader and get a reference to memory containing its data
		_fileLoader->LoadFile(&vertexShaderPath);
		const bgfx::Memory* vertexShaderMem = _fileLoader->GetLoadedFile();

		vMem = bgfx::alloc(vertexShaderMem->size);
		memcpy(vMem->data, vertexShaderMem->data, vertexShaderMem->size);
		
		vsh = bgfx::createShader(vMem);


		//do the same forthe pixel shader
		_fileLoader->LoadFile(&pixelShaderPath);
		const bgfx::Memory* pixelShaderMem = _fileLoader->GetLoadedFile();
		
		pMem = bgfx::alloc(pixelShaderMem->size);
		memcpy(pMem->data, pixelShaderMem->data, pixelShaderMem->size);
		
		psh = bgfx::createShader(pMem);




		//creates a program handle to tie both the vertex and pixel shaders into a single shader program
		program = bgfx::createProgram(vsh, psh, true);


	

	}

	void BaseShader::SetWorldMatrix(glm::mat4& _world)
	{
		bgfx::setTransform(glm::value_ptr(_world));
	}
	
	void BaseShader::SetViewTransform(glm::mat4& _view, glm::mat4& _proj, bgfx::ViewId _id)
	{
		bgfx::setViewTransform(_id, glm::value_ptr(_view),glm::value_ptr(_proj));
	}

	void BaseShader::SetState(uint64_t _state)
	{
		renderStates = _state;
	}

	void BaseShader::SetSamplerState(uint64_t _state) 
	{
		samplerStates = _state;
	}
	

	void BaseShader::SetVertexLayout(const bgfx::VertexLayout& _vertexLayout)
	{
		layout = _vertexLayout;
	}

	//void BaseShader::DrawMeshBounds(glm::mat4 _world, int _view, NuttyMesh* _mesh)
	//{
	//		NuttyBoundingBox& boundBox = _mesh->boundingBox;

	//		bgfx::TransientVertexBuffer vertexBuffer;
	//		bgfx::TransientIndexBuffer indexBuffer;

	//		bgfx::allocTransientVertexBuffer(&vertexBuffer, boundBox.asVertices.size(), layout);
	//		bgfx::allocTransientIndexBuffer(&indexBuffer, boundBox.indices.size(), true);

	//		memcpy(indexBuffer.data, boundBox.indices.data(), sizeof(uint32_t) * boundBox.indices.size());
	//		memcpy(vertexBuffer.data, boundBox.asVertices.data(), sizeof(Vertex) * boundBox.asVertices.size());

	//		bgfx::setVertexBuffer(0, &vertexBuffer);
	//		bgfx::setIndexBuffer(&indexBuffer);
	//		bgfx::setState(BGFX_DEBUG_WIREFRAME | BGFX_STATE_CULL_CCW);
	//		bgfx::setTransform(glm::value_ptr(_world));
	//		bgfx::submit(_view, program);
	//}

	void BaseShader::SubmitToRenderer(NuttyMesh* _mesh, NuttyMaterial* _meshMaterial, bgfx::ViewId _view)
	{
		//using the resource info, communicate with the resource manager to get all meshes/textures associated with the ID and use for render pass
		//obtain any mesh, material or single texture related to this entities resource ID and submit to the shader

		if (_mesh) 
		{
			bgfx::setVertexBuffer(0, _mesh->vertexBuffer);
			
			bgfx::setIndexBuffer(_mesh->indexBuffer);
			
			if (_meshMaterial) 
			{
				if(bgfx::isValid(_meshMaterial->albedo))
					bgfx::setTexture(0, u_sampler, _meshMaterial->albedo, samplerStates);

				if (bgfx::isValid(_meshMaterial->normal))
					bgfx::setTexture(1, u_sampler, _meshMaterial->normal, samplerStates);

				if (bgfx::isValid(_meshMaterial->reflection))
					bgfx::setTexture(2, u_sampler, _meshMaterial->reflection, samplerStates);

				if (bgfx::isValid(_meshMaterial->roughness))
					bgfx::setTexture(3, u_sampler, _meshMaterial->roughness, samplerStates);

				if (bgfx::isValid(_meshMaterial->occlusion))
					bgfx::setTexture(4, u_sampler, _meshMaterial->occlusion, samplerStates);

			}

			bgfx::setState(renderStates);
			bgfx::submit(_view, program);



		}
		samplerStates = 0;
		renderStates = 0;
	}
}
