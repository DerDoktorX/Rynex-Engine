#include <rypch.h>
#include "Buffer.h"


#include <Rynex/Renderer/Rendering/Renderer.h>
#include <Platform/OpenGL/OpenGLBuffer.h>


namespace Rynex {


	Shared<VertexBuffer> VertexBuffer::Create(uint32_t byteSize)
	{
		
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return CreateShared<OpenGLVertexBuffer>(byteSize);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<VertexBuffer> VertexBuffer::Create(const void* vextices, uint32_t byteSize)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return  CreateShared<OpenGLVertexBuffer>(vextices, byteSize);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}


	Shared<VertexBuffer> VertexBuffer::Create(const void* vertices, uint32_t byteSize, BufferFlagGPU flag)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return  CreateShared<OpenGLVertexBuffer>(vertices, byteSize, flag);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<VertexBuffer> VertexBuffer::Create(const void* vertices, uint32_t byteSize, BufferFlagGPU flag, const BufferLayout& layout)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return  CreateShared<OpenGLVertexBuffer>(vertices, byteSize, flag, layout);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

    Shared<VertexBuffer> VertexBuffer::Create(Span<const Byte> data, BufferFlagGPU flag, const BufferLayout& layout)
	{

	    switch (Renderer::GetAPI())
	    {
	    case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
	    case RendererAPI::API::OpenGL: return CreateShared<OpenGLVertexBuffer>(data.data(), data.size(), flag, layout);
	    }
	    RY_CORE_ASSERT(false, "Unknown RenderAPI!");
	    return nullptr;
	}

	Shared<VertexBuffer> VertexBuffer::CreateAsync(std::vector<unsigned char>&& data, uint32_t byteSize, BufferFlagGPU flag, const BufferLayout& layout)
	{

		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return CreateShared<OpenGLVertexBuffer>(std::move(data), byteSize, flag, layout);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}



	Shared<VertexBuffer> VertexBuffer::Default()
	{
		static Shared<VertexBuffer> DefaultVertexBuffer;
		if (!DefaultVertexBuffer)
		{
			float vertecies[] = {
				-1.0f, -1.0f, 
				 1.0f,  1.0f, 
				 1.0f, -1.0f
			};
			DefaultVertexBuffer = Create(
				vertecies, sizeof(float) * 6, 
				BufferFlag::None,
				BufferLayout({
					{ShaderDataType::Float2,	"a_Postion"}
				}, 0u)
			);
		} 
		return DefaultVertexBuffer;
	}

	Shared<IndexBuffer> IndexBuffer::Create(const uint32_t* indices, uint32_t count, BufferFlagGPU flag)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return CreateShared<OpenGLIndexBuffer>(indices, count, flag);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<IndexBuffer> IndexBuffer::Create(const uint16_t* indices, uint32_t count, BufferFlagGPU flag)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return  CreateShared<OpenGLIndexBuffer>(indices, count, flag);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<IndexBuffer> IndexBuffer::CreateAsync(std::vector<uint32_t>&& data, uint32_t size, BufferFlagGPU flag)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return  CreateShared<OpenGLIndexBuffer>(std::move(data), size, flag);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}


	Shared<StorageBuffer> StorageBuffer::Create(const void* data, uint32_t byteSize, BufferType bufferType, BufferFlagGPU flag)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!") return nullptr;
		case RendererAPI::API::OpenGL: return  CreateShared<OpenGLStorageBuffer>(data, byteSize, bufferType, flag);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<StorageBuffer> StorageBuffer::Create(uint32_t byteSize, BufferFlagGPU flag)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!") return nullptr;
		case RendererAPI::API::OpenGL: return  CreateShared<OpenGLStorageBuffer>(byteSize, flag);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<StorageBuffer> StorageBuffer::Create(const void* data, uint32_t byteSize, BufferFlagGPU flag)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return  CreateShared<OpenGLStorageBuffer>(data,byteSize, flag);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}



    Shared<UniformBuffer> UniformBuffer::Create( uint32_t byteSize)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return CreateShared<OpenGLUniformBuffer>(byteSize);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<UniformBuffer> UniformBuffer::Create(const void* data, uint32_t byteSize)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return CreateShared<OpenGLUniformBuffer>(data, byteSize);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<UniformBuffer> UniformBuffer::Create(const void* data, uint32_t byteSize, const BufferLayout& layout)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return CreateShared<OpenGLUniformBuffer>(data, byteSize, layout);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}


	Shared<UniformBuffer> UniformBuffer::Create(const void* data, uint32_t byteSize, const BufferLayout& layout, BufferFlagGPU flag)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return CreateShared<OpenGLUniformBuffer>(data, byteSize, layout, flag);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<UniformBuffer> UniformBuffer::CreateAsync(std::vector<unsigned char>&& data, const BufferLayout& layout, BufferFlagGPU flag)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: return CreateShared<OpenGLUniformBuffer>(std::move(data), layout, flag);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}


	Shared<UniformBuffer> UniformBuffer::CreateCopy(const Shared<UniformBuffer>& uniformBuffer)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!"); return nullptr;
		case RendererAPI::API::OpenGL: 
		{
			Shared<OpenGLUniformBuffer> uniformBufferOpenGL = std::static_pointer_cast<OpenGLUniformBuffer, UniformBuffer>(uniformBuffer);
			return CreateShared<OpenGLUniformBuffer>(uniformBufferOpenGL);
		}
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	
	
	Shared<IndirectBuffer> IndirectBuffer::Create(const void* data, uint32_t byteSize)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!") return nullptr;
		case RendererAPI::API::OpenGL: return CreateShared<OpenGLIndirectBuffer>(data, byteSize);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<IndirectBuffer> IndirectBuffer::Create(const DrawElementsIndirectCommand* data, uint32_t count)
	{
		uint32_t byteSize = count * sizeof(DrawElementsIndirectCommand);
		const void* ptr = reinterpret_cast<const void*>(data);
		return Create(ptr, byteSize);
	}

	Shared<IndirectBuffer> IndirectBuffer::Create(uint32_t byteSize)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!") return nullptr;
		case RendererAPI::API::OpenGL: return  CreateShared<OpenGLIndirectBuffer>(byteSize);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<IndirectBuffer> IndirectBuffer::Create(const void* data, uint32_t byteSize, const BufferLayout& layout)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!") return nullptr;
		case RendererAPI::API::OpenGL: return CreateShared<OpenGLIndirectBuffer>(data, byteSize, layout);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Shared<IndirectBuffer> IndirectBuffer::Create(uint32_t byteSize, const BufferLayout& layout)
	{
		switch (Renderer::GetAPI())
		{
		case RendererAPI::API::None: RY_CORE_ASSERT(false, "RendererAPI::None is not supported!") return nullptr;
		case RendererAPI::API::OpenGL: return  CreateShared<OpenGLIndirectBuffer>(byteSize, layout);
		}
		RY_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}



	

	

}