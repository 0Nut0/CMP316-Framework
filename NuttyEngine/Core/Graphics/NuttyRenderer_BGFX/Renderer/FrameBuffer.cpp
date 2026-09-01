#include "FrameBuffer.h"

Nutty::NuttyFrameBuffer::NuttyFrameBuffer(int width, int height)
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

Nutty::NuttyFrameBuffer::~NuttyFrameBuffer()
{
}

bgfx::FrameBufferHandle Nutty::NuttyFrameBuffer::GetFrameBufferHandle()
{
	return frameBufferHandle;
}

bgfx::TextureHandle Nutty::NuttyFrameBuffer::GetColourTexture()
{
	return colourTexture;
}

bgfx::TextureHandle Nutty::NuttyFrameBuffer::GetDepthTexture()
{
	return depthTexture;
}
