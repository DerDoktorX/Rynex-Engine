#include <rypch.h>
#include "BindlessTextureArray.h"

#include <Rynex/Renderer/Rendering/Renderer.h>
#include <Platform/OpenGL/OpenGLBindlessTextureArray.h>

namespace Rynex {


	Shared<BindlessTextureArray> BindlessTextureArray::CreateBindlesTextureArray(uint32_t initCount)
	{
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None:	RY_CORE_ASSERT(false, "RendererAPI::None is Curently not supportet"); return nullptr;
			case RendererAPI::API::OpenGL:	return CreateShared<OpenGLBindlessTextureArray>(initCount);
				
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}
	Shared<BindlessTextureArray> BindlessTextureArray::CreateBindlesTextureArray(std::vector<Shared<Texture>>&& tex)
	{ 
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None:	RY_CORE_ASSERT(false, "RendererAPI::None is Curently not supportet"); return nullptr;
			case RendererAPI::API::OpenGL:	return CreateShared<OpenGLBindlessTextureArray>(std::move(tex));
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}
	Shared<BindlessTextureArray> BindlessTextureArray::CreateBindlesTextureArray(std::initializer_list<Shared<Texture>> tex)
	{
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None:	RY_CORE_ASSERT(false, "RendererAPI::None is Curently not supportet"); return nullptr;
			case RendererAPI::API::OpenGL:	return CreateShared<OpenGLBindlessTextureArray>(tex);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;

	}
	Shared<BindlessTextureArray> BindlessTextureArray::CreateBindlesTextureArray()
	{
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None:	RY_CORE_ASSERT(false, "RendererAPI::None is Curently not supportet"); return nullptr;
			case RendererAPI::API::OpenGL:	return CreateShared<OpenGLBindlessTextureArray>();
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}
}