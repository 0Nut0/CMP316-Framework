#pragma once



namespace Nutty 
{
	
	struct NuttyEntity;

	struct INuttyResourceManager 
	{
		virtual ~INuttyResourceManager() = default;
		virtual void LoadSingleTexture(char* _resourceID, char* _fileLocation, bool _isMemoryPersistent, Nutty::NuttyEntity& _entity) = 0;
		virtual void LoadModel(char* _resourceID, char* _fileLocation, bool _isMemoryPersistent, Nutty::NuttyEntity& _entity) = 0;
	};
}