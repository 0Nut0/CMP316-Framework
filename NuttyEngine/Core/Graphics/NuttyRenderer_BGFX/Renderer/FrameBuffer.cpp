#include "FrameBuffer.h"

Nutty::FrameBuffer::FrameBuffer(int width, int height)
{
	colourTexture = bgfx::createTexture2D(width, height, false, 1, bgfx::TextureFormat::RGBA8, BGFX_TEXTURE_RT);
	depthTexture = bgfx::createTexture2D(width, height, false, 1, bgfx::TextureFormat::D24S8, BGFX_TEXTURE_RT);

	bgfx::Attachment colourAttatchment;
	bgfx::Attachment depthStencilAttatchment;

	colourAttatchment.init(colourTexture, bgfx::Access::ReadWrite);
	depthStencilAttatchment.init(depthTexture, bgfx::Access::ReadWrite);

	attatchments.push_back(colourAttatchment);
	attatchments.push_back(depthStencilAttatchment);

	frameBufferHandle = bgfx::createFrameBuffer(2, attatchments.data());
}

Nutty::FrameBuffer::~FrameBuffer()
{
}

bgfx::FrameBufferHandle Nutty::FrameBuffer::GetFrameBufferHandle()
{
	return frameBufferHandle;
}

bgfx::TextureHandle Nutty::FrameBuffer::GetColourTexture()
{
	return colourTexture;
}

bgfx::TextureHandle Nutty::FrameBuffer::GetDepthTexture()
{
	return depthTexture;
}
