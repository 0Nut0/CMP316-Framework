
#pragma once 
#include "bgfx/bgfx.h"
#include <vector>
namespace Nutty 
{
	//wrapper class for a bgfx frame buffer. Needed to allow for renderign our scene to this frame buffer instead of straight to the back buffer, this allows for post processing later
	class NuttyFrameBuffer 
	{
	public:
		NuttyFrameBuffer(int width, int height);
		~NuttyFrameBuffer();

		bgfx::FrameBufferHandle GetFrameBufferHandle();
		bgfx::TextureHandle GetColourTexture();
		bgfx::TextureHandle GetDepthTexture();
	private:
		bgfx::FrameBufferHandle frameBufferHandle;
		std::vector<bgfx::Attachment> attatchments;

		//This is the Frame
		bgfx::TextureHandle colourTexture;
		bgfx::TextureHandle depthTexture;
	};

}
