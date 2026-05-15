//#include "ResourceManager.h"
//
//Nutty::ResourceManager::ResourceManager(ID3D11Device* _device,ID3D11DeviceContext* _context)
//{
//	device = _device;
//	context = _context;
//	//loader = new objl::Loader();
//
//
//}
//
//Nutty::ResourceManager::~ResourceManager()
//{
//
//}
//
//void Nutty::ResourceManager::LoadTexture2D(wchar_t* _rID, wchar_t* _location)
//{
//	//https://stackoverflow.com/questions/51052263/directx11-loading-texture
//	//create a new resource in the resource map as a shared pointer
//	textureMap[_rID] = std::make_unique<TextureResource>();
//
//	std::shared_ptr<TextureResource> res = textureMap[_rID];//copying steps the ref count of it
//	
//	DirectX::TexMetadata meta;
//	DirectX::ScratchImage imageScratch;
//	//load image data from dds file, into a scratch and metaData
//	HRESULT result = DirectX::LoadFromDDSFile(_location, DirectX::DDS_FLAGS_FORCE_RGB, &meta,imageScratch);
//
//
//	//get the image from the scratch, 2d texture means we need no mips , no slices and its at the start of array
//	const DirectX::Image* image = imageScratch.GetImage(0, 0, 0);
//
//	uint8_t* rawData = image->pixels; // raw data
//	size_t rowBytes = image->rowPitch; // bytes in a single row of the image
//	size_t columnBytes = image->slicePitch;// bytes in the slice, in this case, whole image 
//
//	//transfer metadata to tex2D description
//	D3D11_TEXTURE2D_DESC tex;
//	tex.Format = meta.format;
//	tex.ArraySize = meta.arraySize;
//	tex.Width = meta.width;
//	tex.Height = meta.height;
//	tex.MipLevels = meta.mipLevels;
//	tex.SampleDesc.Count = 1;
//
//	tex.Usage = D3D11_USAGE_IMMUTABLE;
//	tex.BindFlags = D3D11_BIND_SHADER_RESOURCE;
//	tex.CPUAccessFlags = 0;
//	tex.MiscFlags = 0;
//	
//	//use to initialise a subresource and create on the device, storing this texture in the map as a single resource, can be accessed later to store a reference
//	D3D11_SUBRESOURCE_DATA sr;
//	sr.pSysMem = rawData;
//	sr.SysMemPitch = rowBytes;
//	sr.SysMemSlicePitch = columnBytes;
//
//	
//	device->CreateTexture2D(&tex, &sr, res->texture.GetAddressOf());
//
//
//
//	
//}
//
//void Nutty::ResourceManager::LoadModel(wchar_t* _rID, wchar_t* _location)
//{
//	//use the obj loader to load the model into the model map, mesher can then look at this map before creating a new model and just use a reference to copy the vB and iB data
//
//}
//
//std::shared_ptr<Nutty::TextureResource> Nutty::ResourceManager::GetTexture(wchar_t* _rID)
//{
//	//return a shared pointer of the requested texture this will step the ref counter
//	return textureMap[_rID];
//}
//
//void Nutty::ResourceManager::GetModel(wchar_t* _rID)
//{
//
//}
