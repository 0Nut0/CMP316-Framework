#include "BaseShader.h"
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
		matrixArray = bgfx::createUniform("u_Matrices", bgfx::UniformType::Mat4, 4U);
		matrices = new glm::mat4[4]();

		


	}

	void BaseShader::ShutDown() 
	{
		delete matrices;
	}

	void BaseShader::loadShaders(const char* _vs, const char* _ps)
	{
		//open the shader files and read out their data into a bgfx::Memory object
		FILE* vertexShader = std::fopen(_vs,"r");
		FILE* pixelShader = std::fopen(_ps,"r");

		//bgfx::Memory* vShader = 
	}

	void BaseShader::SetMatrices(glm::mat4 _world, glm::mat4 _view, glm::mat4 _projection)
	{
		//might need transposition
		matrices[0] = _world;
		matrices[1] = _view;
		matrices[2] = _projection;
	}
	void BaseShader::SubmitToRenderer()
	{
		//set active shader handles and submit all data to the shader pipeline

	}
}
