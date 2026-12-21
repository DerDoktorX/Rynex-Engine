#include <rypch.h>
#include "Framebuffer.h"

#include <Rynex/Renderer/Rendering/Renderer.h>
#include <Platform/OpenGL/OpenGLFramebuffer.h>

namespace Rynex {
	Shared<Framebuffer> Framebuffer::Create(const FramebufferSpecification& spec)
	{
		switch (Renderer::GetAPI())
		{
			case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!") return nullptr;
			case RendererAPI::API::OpenGL: 
			{
				Shared<OpenGLFramebuffer> frambufferOpenGL = CreateShared<OpenGLFramebuffer>(spec);
				frambufferOpenGL->AddTextureParentToTextures();
				return frambufferOpenGL;
			}
				
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;

	}
}