#pragma once



namespace Nutty 
{
	
	struct NuttyEntity;

	struct INuttyResourceManager 
	{
		virtual ~INuttyResourceManager() = default;
		virtual void LoadSingleTexture(const char* _resourceID, const char* _fileLocation, bool _isMemoryPersistent, Nutty::NuttyEntity& _entity) = 0;
		virtual void LoadModel(const char* _resourceID, const char* _fileLocation, bool _isMemoryPersistent, Nutty::NuttyEntity& _entity) = 0;
		virtual void LoadPlane(const char* _resourceID, int rows, int columns, NuttyEntity& _entity) = 0;
	};
}