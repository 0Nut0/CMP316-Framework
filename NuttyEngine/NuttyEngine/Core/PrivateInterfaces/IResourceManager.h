#pragma once



namespace Nutty 
{
	
	struct NuttyEntity;
	enum class NuttyMaterialStage;
	struct INuttyResourceManager 
	{
		virtual ~INuttyResourceManager() = default;
		virtual void LoadSingleTexture(const std::string& _resourceID, const std::string& _fileLocation, bool _isMemoryPersistent, NuttyMaterialStage _stage) = 0;
		virtual void LoadModel(const std::string& _resourceID, const std::string& _fileLocation, bool _isMemoryPersistent, Nutty::NuttyEntity& _entity) = 0;
		virtual void LoadPlane(const std::string& _resourceID, int rows, int columns, NuttyEntity& _entity) = 0;
	};
}