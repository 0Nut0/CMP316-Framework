#include "BaseShader.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "ResourceManager/NuttyFileLoader.h"
#include "bx/filepath.h"
#include "Components/ResourceInfoComponent.h"
#include "ResourceManager/ResourceManager.h"
#include "Components/RenderInfoComponent.h"
#include "Systems/ECS/ECS.h"
namespace Nutty 
{
	BaseShader::BaseShader() 
	{
	
	}
	BaseShader::~BaseShader() 
	{

	}

	void BaseShader::Init() 
	{
		//create shaderUniforms
		u_worldMatrix = bgfx::createUniform("u_worldMatrix", bgfx::UniformType::Mat4);
		u_viewMatrix = bgfx::createUniform("u_viewMatrix", bgfx::UniformType::Mat4);
		u_projectionMatrix = bgfx::createUniform("u_projectionMatrix", bgfx::UniformType::Mat4);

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
		vsh = bgfx::createShader(vertexShaderMem);


		//do the same forthe pixel shader
		_fileLoader->LoadFile(&pixelShaderPath);
		const bgfx::Memory* pixelShaderMem = _fileLoader->GetLoadedFile();
		psh = bgfx::createShader(pixelShaderMem);

		//creates a program handle to tie both the vertex and pixel shaders into a single shader program
		program = bgfx::createProgram(vsh, psh, true);


	

	}

	void BaseShader::SetParameters(glm::mat4 _world, glm::mat4 _view, glm::mat4 _projection)
	{
		//might need transposition, pack matrices into a uniform for the shader
		bgfx::setUniform(u_worldMatrix, &_world);
		bgfx::setUniform(u_viewMatrix, &_view);
		bgfx::setUniform(u_worldMatrix, &_projection);
		
	}
	void BaseShader::SubmitToRenderer(NuttyEntity* _entity,NuttyResourceManager* _resourceManager,NuttyRendererBGFX* _renderer, NuttyECS* _ecs)
	{
		//using the resource info, communicate with the resource manager to get all meshes/textures associated with the ID and use for render pass

		NuttyEntity* entity = _entity;

		auto* resourceInfo = _ecs->GetComponent<NuttyResourceInfoComponent>(entity->ent);
		

		//obtain any mesh, material or single texture related to this entities resource ID and submit to the shader
		NuttyMesh* mesh = _resourceManager->GetModel(resourceInfo->resourceID)->GetPtr();
		NuttyMaterial* meshMaterial = _resourceManager->GetModelMaterial(resourceInfo->resourceID)->GetPtr();
		//bgfx::TextureHandle* singleTexture = _resourceManager->GetTexture(resourceInfo->resourceID)->GetPtr();

		if (mesh && meshMaterial) 
		{
			bgfx::setVertexBuffer(0, mesh->vertexBuffer);
			bgfx::setIndexBuffer(mesh->indexBuffer);
			bgfx::setTexture(0, u_sampler, mesh->material.albedo);
			bgfx::setTexture(1, u_sampler, mesh->material.normal);
			bgfx::setTexture(2, u_sampler, mesh->material.occlusion);
			bgfx::setTexture(3, u_sampler, mesh->material.reflection);
			bgfx::setTexture(4, u_sampler, mesh->material.roughness);
			
			bgfx::submit(0, program);
		}
			







	}
}
