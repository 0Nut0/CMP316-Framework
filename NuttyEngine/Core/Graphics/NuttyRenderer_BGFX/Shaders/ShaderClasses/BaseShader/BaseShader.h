
#pragma once
#define GLM_FORCE_DEPTH_ZERO_TO_ONE // brings ndc from -1 to 1 to 0 to 1 which directx uses
#include "bgfx/bgfx.h"
#include "glm/glm.hpp"


namespace Nutty 
{
	class NuttyRendererBGFX;
	class NuttyFileLoader;
	class NuttyResourceManager;
	class NuttyECS;

	struct NuttyResourceInfoComponent;
	struct NuttyEntity;
	struct NuttyMesh;
	struct NuttyMaterial;


	class BaseShader 
	{
	public:
		BaseShader();
		~BaseShader();
		
		void SetWorldMatrix(glm::mat4& _world);
		void SetViewTransform(glm::mat4& _view, glm::mat4& _proj, bgfx::ViewId _id);

		void SetState(uint64_t _state);
		void SetSamplerState(uint64_t _state);
		//void DrawMeshBounds(glm::mat4 _world,int _view, NuttyMesh* _mesh);
		void SetVertexLayout(const bgfx::VertexLayout& _vertexLayout);

		virtual void SubmitToRenderer(NuttyMesh* _mesh, NuttyMaterial* _material, bgfx::ViewId _view);
		void Init();
		void ShutDown();
		void loadShaders(const char* _vs, const char* _ps, NuttyFileLoader* _fileLoader);
	protected:

		uint64_t renderStates;
		uint64_t samplerStates;
		bgfx::UniformHandle u_mvp;

		bgfx::UniformHandle u_sampler;

		bgfx::VertexLayout layout;

		bgfx::ShaderHandle vsh;
		bgfx::ShaderHandle psh;

		bgfx::ProgramHandle program;

		bool isActive;

		const bgfx::Memory* vMem;
		const bgfx::Memory* pMem;
	};

}