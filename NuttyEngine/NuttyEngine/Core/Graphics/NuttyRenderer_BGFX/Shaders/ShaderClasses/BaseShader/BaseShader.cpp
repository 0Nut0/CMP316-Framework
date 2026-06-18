#include "BaseShader.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "ResourceManager/NuttyFileLoader.h"
#include "bx/filepath.h"
#include "Components/ResourceInfoComponent.h"
#include "ResourceManager/ResourceManager.h"
#include "Components/RenderInfoComponent.h"
#include "Systems/ECS/ECS.h"
#include "glm/gtc/type_ptr.hpp"
namespace Nutty 
{
	BaseShader::BaseShader() 
	{
		vsh.idx = 0;
		psh.idx = 0;
	}

	/*void BaseShader::U_SetMVP(glm::mat4 _world, glm::mat4 _view, glm::mat4 _projection)
	{
	
		glm::mat4 mvp = _world * _view * _projection;
		bgfx::setUniform(u_mvp, &mvp);
	}*/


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
		bgfx::setState(_state);
	}

	void BaseShader::SubmitToRenderer(NuttyResourceInfoComponent* _resourceInfo,NuttyResourceManager* _resourceManager, int _stream)
	{
		//using the resource info, communicate with the resource manager to get all meshes/textures associated with the ID and use for render pass
		//obtain any mesh, material or single texture related to this entities resource ID and submit to the shader
		NuttyMesh* mesh = _resourceManager->GetModel(_resourceInfo->resourceID)->GetPtr();
		NuttyMaterial* meshMaterial = _resourceManager->GetModelMaterial(_resourceInfo->resourceID)->GetPtr();
		//bgfx::TextureHandle* singleTexture = _resourceManager->GetTexture(resourceInfo->resourceID)->GetPtr();

		if (mesh) 
		{
			bgfx::setVertexBuffer(_stream, mesh->vertexBuffer);
			
			bgfx::setIndexBuffer(mesh->indexBuffer);
			
			if ( meshMaterial && bgfx::isValid(meshMaterial->albedo)) 
			{
				bgfx::setTexture(0, u_sampler, meshMaterial->albedo);
			}

	/*		if (bgfx::isValid(meshMaterial->normal))
				bgfx::setTexture(1, u_sampler, meshMaterial->normal);
			
			if (bgfx::isValid(meshMaterial->occlusion))
				bgfx::setTexture(2, u_sampler, meshMaterial->occlusion);
			
			if (bgfx::isValid(meshMaterial->reflection))
				bgfx::setTexture(3, u_sampler, meshMaterial->reflection);
			
			if (bgfx::isValid(meshMaterial->roughness))
				bgfx::setTexture(4, u_sampler, meshMaterial->roughness);*/
			
			bgfx::submit(0, program);
		}
			







	}
}
