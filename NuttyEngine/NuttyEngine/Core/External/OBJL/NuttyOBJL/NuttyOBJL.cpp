
#include "NuttyOBJL.h"
#include "Systems/MeshSytem/Mesh.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/NuttyRendererBGFX.h"
#include "External/STB/NuttyTextureLoader/NuttyTextureLoader.h"
#include "Systems/MeshSytem/BoundingBox.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/Vertex.h"
#include "glm/ext.hpp"
namespace Nutty 
{
	Nutty::NuttyOBJLoader::NuttyOBJLoader(NuttyRendererBGFX* _renderer, NuttyTextureLoader* _textureLoader)
	{
		objloader = new objl::Loader();
		textureLoader = _textureLoader;
		renderer = _renderer;
	}

	Nutty::NuttyOBJLoader::~NuttyOBJLoader()
	{
	}
	
	void Nutty::NuttyOBJLoader::Init() 
	{
		//call to logger
	}

	void Nutty::NuttyOBJLoader::Shutdown() 
	{
		//call to logger
	}

	void Nutty::NuttyOBJLoader::LoadModel(const std::string& _resourceID , const std::string& _filePath, std::map<std::string, NuttyResource<NuttyMesh>*>* _modelContainer)
	{
		if (_modelContainer->contains(_resourceID)) 
		{
			//call to logger
			return;
		}
		//load model

		std::string filepath = _filePath;
		bool loaded = objloader->LoadFile(filepath);

		if (!loaded) 
		{
			//call to logger to assert
			return;
		}

		//remember to flip v in UV and also reverse indices

		uint32_t size = 0;
		std::vector<uint32_t>* indices = &objloader->LoadedIndices;
		std::vector<objl::Vertex>* vertices = &objloader->LoadedVertices;
		std::vector<Vertex> newVertices;

		size = sizeof(uint32_t) * indices->size();
		const bgfx::Memory* indexbuffer = bgfx::alloc(size);
		std::memcpy(indexbuffer->data, indices->data(), size);

		for (size_t i = 0; i < vertices->size(); i++)
		{
			Vertex v;
			objl::Vertex oV = vertices->at(i);
		
			v.position = glm::vec3(oV.Position.X, oV.Position.Y, oV.Position.Z);
			v.normal = glm::vec3(oV.Normal.X, oV.Normal.Y, oV.Normal.Z);
			v.UV = glm::vec2(oV.TextureCoordinate.X,  1.f - oV.TextureCoordinate.Y);

			newVertices.push_back(v);
		}


		size = sizeof(Vertex) * newVertices.size();
		const bgfx::Memory* vertexbuffer = bgfx::alloc(size);
		std::memcpy(vertexbuffer->data, newVertices.data(), size);

	
		_modelContainer->insert(std::pair<std::string, NuttyResource<NuttyMesh>*>(_resourceID, new NuttyResource<NuttyMesh>()));

		_modelContainer->at(_resourceID)->GetPtr()->indexBuffer = bgfx::createIndexBuffer(indexbuffer, BGFX_BUFFER_INDEX32);
		_modelContainer->at(_resourceID)->GetPtr()->vertexBuffer = bgfx::createVertexBuffer(vertexbuffer,*renderer->GetVertexLayout());

		GenerateBoundingVolume(newVertices, _modelContainer->at(_resourceID)->GetPtr());

	}

	void NuttyOBJLoader::LoadModelTexture(const std::string& _resourceID,std::map<std::string, NuttyResource<NuttyMaterial>*>* _textureContainer)
	{
		if (_textureContainer->contains(_resourceID)) 
		{
			//call to log to make aware of attempt at creating a duped asset
			return; 
		}

		objl::Material objlMaterial = objloader->LoadedMaterials.at(0);

		bgfx::TextureHandle albedoTexture = textureLoader->LoadTexture(objlMaterial.map_Kd.c_str(), 1024, 1024);

		bgfx::TextureHandle bumpTexture = textureLoader->LoadTexture(objlMaterial.map_bump.c_str(), 1024, 1024);
		
		bgfx::TextureHandle specularTexture = textureLoader->LoadTexture(objlMaterial.map_Ns.c_str(), 1024, 1024);
		
		bgfx::TextureHandle occlusionTexture = textureLoader->LoadTexture(objlMaterial.map_Ka.c_str(), 1024, 1024);
		
		bgfx::TextureHandle roughnessTexture = textureLoader->LoadTexture(objlMaterial.map_Ks.c_str(), 1024, 1024);

		_textureContainer->insert(std::pair<std::string, NuttyResource<NuttyMaterial>*>(_resourceID, new NuttyResource<NuttyMaterial>()));

		_textureContainer->at(_resourceID)->GetPtr()->albedo = albedoTexture;
		_textureContainer->at(_resourceID)->GetPtr()->normal = bumpTexture;
		_textureContainer->at(_resourceID)->GetPtr()->reflection = specularTexture;
		_textureContainer->at(_resourceID)->GetPtr()->occlusion = occlusionTexture;
		_textureContainer->at(_resourceID)->GetPtr()->roughness = roughnessTexture;
	
	}


	void NuttyOBJLoader::LoadPlane(const std::string& _resourceID,int _rows, int _columns, std::map<std::string, NuttyResource<NuttyMesh>*>* _modelContainer)
	{
		std::vector<Vertex> vertices;
		std::vector<uint32_t> indices;

		//plane will be centred on the origin, based on this value if the size is set to 1 the plane will run from -0.5 to 0.5, if set to 2 it will run from -1 to 1
		float size = 2;
		float step = size / _columns;//step size used to make sure each grid square is the same size (distance between each vertex)

		for (size_t i = 0; i < _columns + 1; i++)
		{
			for (size_t j = 0; j < _rows + 1; j++)
			{
				Vertex v;
				float x, y, z;

				//each position is just the step size offset with the current positions based on i and j
				x = step * i - (size / 2);
				z = step * j - (size / 2);
				v.position = { x,0,z };
				v.UV = { 1.f / float(_rows) * i, 1.f / float(_rows) * j };

				//push the vertex back into the buffer, this plane uses shared vertices as we want to make use of smooth shading when calculating normals later after the plane is deformed
				vertices.push_back(v);
			}
		}

		for (size_t i = 0; i < _columns; i++)
		{
			for (size_t j = 0; j < _rows; j++)
			{
				int a1 = i * (_rows + 1) + j;//top left of the quad
				int a2 = (i * (_rows + 1) + j) + 1;//top right
				int a3 = (i + 1) * (_rows + 1) + j;//bottom Left
				int a4 = (i + 1) * (_rows + 1) + j + 1;//bottomRight

				//first triangle
				indices.push_back(a1);
				indices.push_back(a3);
				indices.push_back(a4);

				//second triangle
				indices.push_back(a4);
				indices.push_back(a2);
				indices.push_back(a1);

			}
		}

		//copy vertex and index data into bgfx types

		uint32_t vertexSize = sizeof(Vertex) * vertices.size();
		const bgfx::Memory* vertexMem = bgfx::alloc(vertexSize);
		memcpy(vertexMem->data, vertices.data(), vertexSize);

		uint32_t indexSize = sizeof(uint32_t) * indices.size();
		const bgfx::Memory* indexMem = bgfx::alloc(indexSize);
		memcpy(indexMem->data, indices.data(), indexSize);



		_modelContainer->insert(std::pair<std::string, NuttyResource<NuttyMesh>*>(_resourceID, new NuttyResource<NuttyMesh>()));
		_modelContainer->at(_resourceID)->GetPtr()->vertexBuffer = bgfx::createVertexBuffer(vertexMem, *renderer->GetVertexLayout());
		_modelContainer->at(_resourceID)->GetPtr()->indexBuffer = bgfx::createIndexBuffer(indexMem);

		GenerateBoundingVolume(vertices, _modelContainer->at(_resourceID)->GetPtr());
	}

	void NuttyOBJLoader::LoadCube(const std::string& _resourceID, std::map<std::string, NuttyResource<NuttyMesh>*>* _modelContainer, bool _flip)
	{

		//load a cube and place into the resource map
		std::vector<Vertex> vertices;
		std::vector<uint32_t> indices;


		vertices = {

			Vertex({-0.5f,-0.5f,0.5f},{0,0,0},{0,1},{1,1,1,1}), 
			Vertex({0.5f,-0.5f,0.5f},{0,0,0}, {1,1},{1,1,1,1}), 
			Vertex({0.5f,0.5f,0.5f},{0,0,0},  {1,0},{1,1,1,1}), 
			Vertex({-0.5f,0.5f,0.5f},{0,0,0}, {0,0},{1,1,1,1}), 

			Vertex({-0.5f,-0.5f,-0.5f},{0,0,0},{0,1},{1,1,1,1}), 
			Vertex({-0.5f,-0.5f,0.5f},{0,0,0}, {1,1},{1,1,1,1}), 
			Vertex({-0.5f,0.5f,0.5f},{0,0,0},  {1,0},{1,1,1,1}), 
			Vertex({-0.5f,0.5f,-0.5f},{0,0,0}, {0,0},{1,1,1,1}), 
			
			Vertex({0.5f,-0.5f,-0.5f},{0,0,0}, {0,1},{1,1,1,1}),
			Vertex({-0.5f,-0.5f,-0.5f},{0,0,0},{1,1},{1,1,1,1}),
			Vertex({-0.5f,0.5f,-0.5f},{0,0,0}, {1,0},{1,1,1,1}),
			Vertex({0.5f,0.5f,-0.5f},{0,0,0},  {0,0},{1,1,1,1}),

			Vertex({0.5f,-0.5f,0.5f},{0,0,0}, {0,1},{1,1,1,1}), 
			Vertex({0.5f,-0.5f,-0.5f},{0,0,0},{1,1},{1,1,1,1}), 
			Vertex({0.5f,0.5f,-0.5f},{0,0,0}, {1,0},{1,1,1,1}), 
			Vertex({0.5f,0.5f,0.5f},{0,0,0},  {0,0},{1,1,1,1}), 

			Vertex({-0.5f,-0.5f,0.5f},{0,0,0}, {0,1},{1,1,1,1}), 
			Vertex({0.5f,-0.5f,0.5f},{0,0,0},  {1,1},{1,1,1,1}), 
			Vertex({0.5f,-0.5f,-0.5f},{0,0,0}, {1,0},{1,1,1,1}), 
			Vertex({-0.5f,-0.5f,-0.5f},{0,0,0},{0,0},{1,1,1,1}), 

			Vertex({-0.5f,0.5f,0.5f},{0,0,0}, {0,1},{1,1,1,1}), 
			Vertex({0.5f,0.5f,0.5f},{0,0,0},  {1,1},{1,1,1,1}), 
			Vertex({0.5f,0.5f,-0.5f},{0,0,0}, {1,0},{1,1,1,1}), 
			Vertex({-0.5f,0.5f,-0.5f},{0,0,0},{0,0},{1,1,1,1})


		};

		indices =
		{
	  		0, 2, 1, 0, 3, 2,
			4, 6, 5, 4, 7, 6,
			8, 10, 9, 8, 11, 10,
			12, 14, 13, 12, 15, 14,
			17,19,16,17,18,19,
			20, 22, 21, 20, 23, 22
		};



		if (_flip)
			std::reverse(indices.begin(), indices.end());

		uint32_t vertexSize = sizeof(Vertex) * vertices.size();
		const bgfx::Memory* vertexMem = bgfx::alloc(vertexSize);
		memcpy(vertexMem->data, vertices.data(), vertexSize);

		uint32_t indexSize = sizeof(uint32_t) * indices.size();
		const bgfx::Memory* indexMem = bgfx::alloc(indexSize);
		memcpy(indexMem->data, indices.data(), indexSize);

		_modelContainer->insert(std::pair<std::string, NuttyResource<NuttyMesh>*>(_resourceID, new NuttyResource<NuttyMesh>()));
		_modelContainer->at(_resourceID)->GetPtr()->vertexBuffer = bgfx::createVertexBuffer(vertexMem, *renderer->GetVertexLayout());
		_modelContainer->at(_resourceID)->GetPtr()->indexBuffer = bgfx::createIndexBuffer(indexMem,BGFX_CAPS_INDEX32);
		GenerateBoundingVolume(vertices, _modelContainer->at(_resourceID)->GetPtr());


	}

	void NuttyOBJLoader::LoadSphere(const std::string& _resourceID, std::map<std::string, NuttyResource<NuttyMesh>*>* _modelContainer, bool _flip)
	{

		// clear memory of prev arrays
		float radius = 2.f;
		float PI = glm::pi<float>();
		float sectorCount = 30;
		float stackCount = 30;

		std::vector<Vertex> vertices;
		std::vector<uint32_t> indices;

		float xy;                              // vertex position
		float nx, ny, nz, lengthInv = 1.0f / radius;    // vertex normal
		float s, t;                                     // vertex texCoord


		Vertex v;

		float sectorStep = 2 * PI / sectorCount;
		float stackStep = PI / stackCount;
		float sectorAngle, stackAngle;

		for (int i = 0; i <= stackCount; ++i)
		{
			stackAngle = PI / 2 - i * stackStep;        // starting from pi/2 to -pi/2

			
			// add (sectorCount+1) vertices per stack
			// first and last vertices have same position and normal, but different tex coords
			for (int j = 0; j <= sectorCount; ++j)
			{
				sectorAngle = j * sectorStep;           // starting from 0 to 2pi

				v.position.x = (radius * cosf(stackAngle)) * cosf(sectorAngle);
				v.position.z = (radius * cosf(stackAngle)) * sinf(sectorAngle);
				v.position.y = (radius * sinf(stackAngle));
				
				nx = v.position.x * lengthInv;
				ny = v.position.y * lengthInv;
				nz = v.position.z * lengthInv;

				v.normal.x = nx;
				v.normal.y = ny;
				v.normal.z = nz;


				s = (float)j / sectorCount;
				t = (float)i / stackCount;
				v.UV.x = s;
				v.UV.y = t;

				vertices.push_back(v);
			}
		}

		int k1, k2;
		for (int i = 0; i < stackCount; ++i)
		{
			k1 = i * (sectorCount + 1);     // beginning of current stack
			k2 = k1 + sectorCount + 1;      // beginning of next stack

			for (int j = 0; j < sectorCount; ++j, ++k1, ++k2)
			{
				// 2 triangles per sector excluding first and last stacks
				// k1 => k2 => k1+1
				if (i != 0)
				{
					indices.push_back(k1);
					indices.push_back(k2);
					indices.push_back(k1 + 1);
				}

				// k1+1 => k2 => k2+1
				if (i != (stackCount - 1))
				{
					indices.push_back(k1 + 1);
					indices.push_back(k2);
					indices.push_back(k2 + 1);
				}
			}
		}

		if (_flip)
			std::reverse(indices.begin(), indices.end());

		uint32_t vertexSize = sizeof(Vertex) * vertices.size();
		const bgfx::Memory* vertexMem = bgfx::alloc(vertexSize);
		memcpy(vertexMem->data, vertices.data(), vertexSize);

		uint32_t indexSize = sizeof(uint32_t) * indices.size();
		const bgfx::Memory* indexMem = bgfx::alloc(indexSize);
		memcpy(indexMem->data, indices.data(), indexSize);

		_modelContainer->insert(std::pair<std::string, NuttyResource<NuttyMesh>*>(_resourceID, new NuttyResource<NuttyMesh>()));
		_modelContainer->at(_resourceID)->GetPtr()->vertexBuffer = bgfx::createVertexBuffer(vertexMem, *renderer->GetVertexLayout());
		_modelContainer->at(_resourceID)->GetPtr()->indexBuffer = bgfx::createIndexBuffer(indexMem, BGFX_CAPS_INDEX32);

		GenerateBoundingVolume(vertices, _modelContainer->at(_resourceID)->GetPtr());

	}

	void NuttyOBJLoader::GenerateBoundingVolume(std::vector<Vertex>& _vertices, NuttyMesh* _mesh)
	{
		//loop over each vertex, perform shrinkwrapping on the positions until a suitable boundary is formed
		NuttyBoundingBox boundBox;

		for (auto& it : _vertices) 
		{
			//use max and min of vertex positions to "shrinkwrap" the boundary around the object
			boundBox.maxX = std::max (it.position.x, boundBox.maxX);
			boundBox.minX = std::min(it.position.x, boundBox.minX);
			
			boundBox.maxY = std::max(it.position.y, boundBox.maxY);
			boundBox.minY = std::min(it.position.y, boundBox.minY);
			
			boundBox.maxZ = std::max(it.position.z, boundBox.maxZ);
			boundBox.minZ = std::min(it.position.z,boundBox.minZ);
			

		}
		//size of the bounding box gained from max - min, size vector is the diagonal running from the smallest corner to farthest
		boundBox.size = glm::vec3(boundBox.maxX - boundBox.minX, boundBox.maxY - boundBox.minY, boundBox.maxZ - boundBox.minZ);
		boundBox.centre = glm::vec3(boundBox.minX + boundBox.maxX, boundBox.minY + boundBox.maxY, boundBox.minZ + boundBox.maxZ) / 2.f;
		//also create vertices and indices for the bounding volume to allow for rendering its wireframe;

		boundBox.asVertices =
		{
			Vertex({boundBox.minX,boundBox.maxY,boundBox.minZ},{0.f,0.f,0.f},{0.f,0.f}, { 1.f,0.f,0.f,1.f }),//front top left //3
			Vertex({boundBox.minX,boundBox.minY,boundBox.minZ},{0.f,0.f,0.f},{0.f,0.f}, { 1.f,0.f,0.f,1.f }),//front bottom left //0
			Vertex({boundBox.maxX,boundBox.minY,boundBox.minZ},{0.f,0.f,0.f},{0.f,0.f}, { 1.f,0.f,0.f,1.f }),//front bottom right //1
			Vertex({boundBox.maxX,boundBox.maxY,boundBox.minZ},{0.f,0.f,0.f},{0.f,0.f}, { 1.f,0.f,0.f,1.f }),//front top right //2

			Vertex({boundBox.minX,boundBox.maxY,boundBox.maxZ},{0.f,0.f,0.f},{0.f,0.f}, { 1.f,0.f,0.f,1.f }),//back top left // 7
			Vertex({boundBox.minX,boundBox.minY,boundBox.maxZ},{0.f,0.f,0.f},{0.f,0.f}, { 1.f,0.f,0.f,1.f }),//back bottom left // 4
			Vertex({boundBox.maxX,boundBox.minY,boundBox.maxZ},{0.f,0.f,0.f},{0.f,0.f}, { 1.f,0.f,0.f,1.f }),//back bottom right // 5 
			Vertex({boundBox.maxX,boundBox.maxY,boundBox.maxZ},{0.f,0.f,0.f},{0.f,0.f}, { 1.f,0.f,0.f,1.f })//back top right // 6 

		};

		boundBox.indices =
		{
			//uses line topology so indices connect the edges of the cubeoid instead of defining triangles
			0, 1, 
			1, 2, 
			2, 3, 
			3, 0,
			4, 5, 
			5, 6, 
			6, 7, 
			7, 4, 
			0, 4, 
			1, 5, 
			2, 6, 
			3, 7  
		};
		
		boundBox.preScaledSize = boundBox.size;
		_mesh->boundingBox = boundBox;
		
	}
}



