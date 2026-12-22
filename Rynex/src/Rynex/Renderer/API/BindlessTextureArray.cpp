#include <rypch.h>
#include "BindlessTextureArray.h"

#include <Rynex/Renderer/Rendering/Renderer.h>
#include <Platform/OpenGL/OpenGLBindlessTextureArray.h>

namespace Rynex {


	Shared<BindlessTextureArray> BindlessTextureArray::CreateBindlessTextureArray(uint32_t initCount)
	{
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None:	RY_CORE_ASSERT(false, "RendererAPI::None is Currently not supported"); return nullptr;
			case RendererAPI::API::OpenGL:	return CreateShared<OpenGLBindlessTextureArray>(initCount);
				
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}
	Shared<BindlessTextureArray> BindlessTextureArray::CreateBindlessTextureArray(std::vector<Shared<Texture>>&& texture)
	{ 
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None:	RY_CORE_ASSERT(false, "RendererAPI::None is Currently not supported"); return nullptr;
			case RendererAPI::API::OpenGL:	return CreateShared<OpenGLBindlessTextureArray>(std::move(texture));
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}
	Shared<BindlessTextureArray> BindlessTextureArray::CreateBindlessTextureArray(std::initializer_list<Shared<Texture>> texture)
	{
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None:	RY_CORE_ASSERT(false, "RendererAPI::None is Currently not supported"); return nullptr;
			case RendererAPI::API::OpenGL:	return CreateShared<OpenGLBindlessTextureArray>(texture);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;

	}
	Shared<BindlessTextureArray> BindlessTextureArray::CreateBindlessTextureArray()
	{
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None:	RY_CORE_ASSERT(false, "RendererAPI::None is Currently not supported"); return nullptr;
			case RendererAPI::API::OpenGL:	return CreateShared<OpenGLBindlessTextureArray>();
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}
}