#pragma once
#include <string>
namespace bgfx 
{
	class TextureHandle;
}

namespace Nutty 
{
	
	struct NuttyEntity;
	enum class NuttyMaterialStage;
	struct NuttyMaterial;
	struct INuttyResourceManager 
	{
		virtual ~INuttyResourceManager() = default;

		virtual void LoadSingleTexture(const std::string& _resourceID, const std::string& _fileLocation, bool _isMemoryPersistent, NuttyMaterialStage _stage) = 0;
		virtual void LoadModel(const std::string& _resourceID, const std::string& _fileLocation, bool _isMemoryPersistent, Nutty::NuttyEntity& _entity) = 0;
		virtual void LoadPlane(const std::string& _resourceID, int rows, int columns, NuttyEntity& _entity) = 0;
		virtual void LoadCube(const std::string& _resourceID, const NuttyEntity& _entity, bool _flip) = 0;
		virtual void LoadSphere(const std::string& _resourceID, NuttyEntity& _entity, bool _flip) = 0;
		virtual void SetMaterialStage(NuttyMaterial* _material, NuttyMaterialStage _stage, bgfx::TextureHandle _texture) =0;
		
	};
}