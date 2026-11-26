#include "NuttyGuiShader.h"
#include "imgui.h"
#include "Graphics/NuttyRenderer_BGFX/Renderer/Vertex.h"
#include "External/STB/NuttyTextureLoader/NuttyTextureLoader.h"
Nutty::NuttyGUIShader::NuttyGUIShader() : BaseShader()
{
	//new vertex layout as imGui uses slightly different order and packing of its vertex struct than the Engines default one
	layout.begin()
		.add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
		.add(bgfx::Attrib::TexCoord0, 2, bgfx::AttribType::Float)
		.add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8,true)
		.end();
	


}
Nutty::NuttyGUIShader::~NuttyGUIShader()
{
}

void Nutty::NuttyGUIShader::SubmitToRenderer(NuttyMesh* _mesh, NuttyMaterial* _material, bgfx::ViewId _view)
{
	//GUI needs to make use of a different submit call for rendering UI, params for _resource manager and resource info are not needed, we simply just want to make use of BaseShader without mesh render calls

	ImDrawData* dat = ImGui::GetDrawData();
	
	if (dat->CmdListsCount == 0)
		return;


	
	for(size_t i =0; i < dat->CmdListsCount; i++)
	{
		bgfx::TransientVertexBuffer tVBuffer;
		bgfx::TransientIndexBuffer tIBuffer;
		uint32_t indexSize = 0;
		uint32_t vertexSize = 0;

		ImVector<ImDrawVert>ImVertexBuffer;
		ImVector<ImDrawIdx>ImIndexBuffer;
		std::vector<Nutty::Vertex> vertices;
		//copy imgui data into bgfx compatible types, using transient buffers as this will happen every frame
		ImVertexBuffer = dat->CmdLists[i]->VtxBuffer;
		ImIndexBuffer = dat->CmdLists[i]->IdxBuffer;
		//manually copy imgui verts into 3 component format, in order to keep using the same varying def file in the shader
		for (size_t j = 0; j < ImVertexBuffer.Size; j++) 
		{
			Nutty::Vertex v;
			ImDrawVert imV = ImVertexBuffer[j];

			v.position = glm::vec3(imV.pos.x, imV.pos.y, 0);
			
			//using bitshifting to unpack the imgui 32 bit int for colour into normalised floats from 0 to 1 for each colour channel
			float r = static_cast<float>((imV.col) >> 0 & 0xFF) /255.f;
			float g = static_cast<float>((imV.col) >> 8 & 0xFF) / 255.f;
			float b = static_cast<float>((imV.col) >> 16 & 0xFF) / 255.f;
			float a = static_cast<float>((imV.col) >> 24 & 0xFF) / 255.f;

			v.colour = glm::vec4(r, g, b, a);
			v.UV = glm::vec2(imV.uv.x, imV.uv.y);

			vertices.push_back(v);
		}

		indexSize = sizeof(ImDrawIdx)* ImIndexBuffer.Size;
		vertexSize = sizeof(Nutty::Vertex) * vertices.size();
		bgfx::allocTransientVertexBuffer(&tVBuffer, ImVertexBuffer.Size, layout);
		bgfx::allocTransientIndexBuffer(&tIBuffer, ImIndexBuffer.Size);

		//copy data into the bgfx transient buffer
		memcpy(tVBuffer.data, vertices.data(), vertexSize);
		memcpy(tIBuffer.data, ImIndexBuffer.Data, indexSize);

		bgfx::setVertexBuffer(0, &tVBuffer);
		bgfx::setIndexBuffer(&tIBuffer);
		
		bgfx::setState(renderStates);

		bgfx::setTexture(0, u_sampler, fontAtlas, samplerStates);//gui font atlas
		bgfx::submit(_view, program);
	}
	
	
	//samplerStates = 0;
	//set the buffers


}

void Nutty::NuttyGUIShader::SetVertexLayout(const bgfx::VertexLayout& _layout)
{
	layout = _layout;
}

void Nutty::NuttyGUIShader::CreateFontAtlasHandle()
{
	//next the imGui font texture needs converted into a bgfx::texture handle
	ImGuiIO& io = ImGui::GetIO();

	unsigned char* data;
	int width;
	int height;
	io.Fonts->GetTexDataAsRGBA32(&data, &width, &height);

	//size is number of pixels times 4 as each pixel has 4 channels: R G B A
	uint32_t size = width * height * 4;
	const bgfx::Memory* fontMem = bgfx::alloc(size);
	memcpy(fontMem->data, data, size);
	fontAtlas = bgfx::createTexture2D(width, height, false, 1, bgfx::TextureFormat::RGBA8,BGFX_TEXTURE_NONE, fontMem);
}

