#include <rypch.h>
#include "OpenGLShaderStorageBuffer.h"

#include <Platform/OpenGL/OpenGLBase.h>
#include <Rynex/Core/Application.h>

namespace Rynex {
#pragma region OpenGLShaderStorageBuffer

	OpenGLShaderStorageBuffer::OpenGLShaderStorageBuffer(uint32_t target, std::nullptr_t, uint32_t byteSize, uint32_t flags)
		: m_FenceObject()
		, m_RendererID(0u)
		, m_ByteSize(byteSize)
		, m_Flags(flags)
	{
		CopyMemoryData(nullptr, byteSize);
		InvalidData(target);
	}

	OpenGLShaderStorageBuffer::OpenGLShaderStorageBuffer(uint32_t target, const uint8_t* dataPtr, uint32_t byteSize, uint32_t flags)
		: m_FenceObject()
		, m_RendererID(0u)
		, m_ByteSize(byteSize)
		, m_Flags(flags)
	{
		CopyMemoryData(dataPtr, byteSize);
		InvalidData(target);
	}

	OpenGLShaderStorageBuffer::OpenGLShaderStorageBuffer(uint32_t target, std::vector<uint8_t>&& data, uint32_t flags)
		: m_Data(std::move(data))
		, m_FenceObject()
		, m_RendererID(0u)
		, m_Flags(flags)
	{
		m_ByteSize = m_Data.size();
		RY_CORE_ASSERT(0u != m_ByteSize, "Size not Set!");
		InvalidData(target);
	}

	OpenGLShaderStorageBuffer::OpenGLShaderStorageBuffer(uint32_t target, const OpenGLShaderStorageBuffer& buffer)
		: m_Data(buffer.m_Data)
		, m_FenceObject()
		, m_RendererID(0u)
		, m_ByteSize(buffer.m_ByteSize)
		, m_Flags(buffer.m_Flags)
	{
		RY_CORE_ASSERT(0u != m_ByteSize, "Size not Set!");
		InvalidData(target);
	}


	OpenGLShaderStorageBuffer::~OpenGLShaderStorageBuffer()
	{
		DestroyID();
	}

	void OpenGLShaderStorageBuffer::Bind(uint32_t target) const
	{
		RY_CORE_ASSERT(0u != target);
		RY_CORE_ASSERT(0u != m_RendererID);
		OpenGLRenderCommand::BindBuffer(target, m_RendererID);
	}

	void OpenGLShaderStorageBuffer::UnBind(uint32_t target) const
	{
		GL_CHECK_LOOP();

		RY_CORE_ASSERT(0u != target);
		RY_CORE_ASSERT(0u != m_RendererID);
		OpenGLRenderCommand::BindBuffer(target, 0u);
		GL_CHECK_LOOP();

	}

	void OpenGLShaderStorageBuffer::BindSlot(uint32_t target, uint32_t slot) const
	{
		GL_CHECK_LOOP();

		RY_CORE_ASSERT(0u != target);
		RY_CORE_ASSERT(0u != m_RendererID);

		OpenGLRenderCommand::BindBufferSlot(target, slot, m_RendererID);
		GL_CHECK_LOOP();
	}

	void OpenGLShaderStorageBuffer::UnBindSlot(uint32_t target, uint32_t slot) const
	{
		GL_CHECK_LOOP();

		RY_CORE_ASSERT(0u != target);
		RY_CORE_ASSERT(0u != m_RendererID);

		OpenGLRenderCommand::BindBufferSlot(target, slot, 0u);

		GL_CHECK_LOOP();
	}



    void OpenGLShaderStorageBuffer::SetBufferFlag(uint32_t target, uint32_t flags)
    {
	    DestroyID();
	    m_Flags = flags;
	    InvalidData(target);
    }

    void OpenGLShaderStorageBuffer::SetData(uint32_t target, const uint8_t* dataPtr, uint32_t offset, uint32_t byteSize)
	{
		RY_CORE_ASSERT(0u != target);
		RY_CORE_ASSERT(0u != m_RendererID);
		RY_CORE_ASSERT(0u != byteSize, "It's  not allow to set 0 bytes data!");
		CopyOffsetMemoryData(dataPtr, offset, byteSize);
		GL_CHECK();
		const uint8_t* dataOffsetPtr = m_Data.data() + offset;

		glNamedBufferSubData(m_RendererID, offset, byteSize, dataOffsetPtr);

		GL_CHECK_LOOP();
	}

    void OpenGLShaderStorageBuffer::ResizeData(uint32_t target, uint32_t byteSize)
    {
	    m_Data.resize(byteSize);
	    m_ByteSize = byteSize;

	    InvalidData(target);
    }

    void OpenGLShaderStorageBuffer::ResizeData(uint32_t target, const uint8_t* dataPtr, uint32_t byteSize, uint32_t flags)
    {
	    CopyMemoryData(dataPtr, byteSize);
	    m_Flags = flags;
	    InvalidData(target);
    }

    void OpenGLShaderStorageBuffer::ResizeDataSoft(uint32_t target, uint32_t byteSize)
	{
#ifdef RY_GRAFIC_BUFFER_COPY_MEMORY_DATA_ONLY_LARGER_DATA
	    CopyMemoryData(data.data(), data.size());
#else
	    if (m_Data.size() < byteSize)
	    {
	        m_Data.resize(byteSize);
	        m_ByteSize = byteSize;
	    }
#endif

		InvalidData(target);
	}

	void OpenGLShaderStorageBuffer::ResizeDataSoft(uint32_t target, const uint8_t* dataPtr, uint32_t byteSize, uint32_t flags)
	{
		m_Flags = flags;
#ifdef RY_GRAFIC_BUFFER_COPY_MEMORY_DATA_ONLY_LARGER_DATA
	    CopyMemoryData(data.data(), data.size());
#else
	    if (m_Data.size() < byteSize)
	    {
	        m_Data.resize(byteSize);
	        m_ByteSize = byteSize;
	    }
	    CopyOffsetMemoryData(dataPtr, 0u, byteSize);
#endif
		InvalidData(target);


		GL_CHECK();
	}

	bool OpenGLShaderStorageBuffer::IsTransferred()
	{
		return m_FenceObject.IsTransferred();
	}

	void OpenGLShaderStorageBuffer::SetupFence()
	{
		if (OpenGLThreadContext::IsActive())
			return;

		m_FenceObject.SetupFence();
		uint32_t byteSize = m_Data.size();
		int64_t pastTime = m_FenceObject.StoppThreadUntlieLoded();
		RY_CORE_INFO("Data OpenGLShaderStorageBuffer Transferred! off {} bytesComplete. Time waiting {} Nanosecond", byteSize, pastTime);
		m_FenceObject.DestroyID();
	}

	void OpenGLShaderStorageBuffer::CreateID(uint32_t target)
	{
		DestroyID();

		RY_CORE_ASSERT(0u == m_RendererID, "Render-ID Not Removed!");
		RY_CORE_ASSERT(0u != target);

		RY_OPENGL_BUFFER_ID_SCOPE_LOCK();
		glCreateBuffers(1u, &m_RendererID);

		GL_CHECK();

		RY_CORE_ASSERT(0u != m_RendererID, "Render-ID Not Created!");

	}


	void OpenGLShaderStorageBuffer::DestroyID()
	{
		if (m_RendererID != 0)
		{
			RY_OPENGL_BUFFER_ID_SCOPE_LOCK();

			glDeleteBuffers(1, &m_RendererID);
			m_RendererID = 0;
		}
		GL_CHECK();

		RY_CORE_ASSERT(0u == m_RendererID, "Not Removed!");
	}

	void OpenGLShaderStorageBuffer::InvalidData(uint32_t target)
	{
		RY_EXE_ON_MAIN_THREAD_RESUME_ARGS(OpenGLShaderStorageBuffer::InvalidData, target);
		RY_CORE_ASSERT(0u != m_ByteSize);

		if(m_ByteSize != m_Data.size())
		{
		    RY_CORE_ERROR("Resize to match the expected Gpu Size");
		    m_Data.resize(m_ByteSize);
		}

		CreateID(target);

		const uint8_t* dataPtr = m_Data.data();
		uint32_t byteSize = m_Data.size();
		
		if(m_Data.empty())
		{
			RY_CORE_FATAL("To saml Byte Size Alloc buffer withe 1 byte and data as nullptr!");
			byteSize = 1u;
			m_ByteSize = 1u;
			dataPtr = nullptr;
		}
		RY_CORE_ASSERT(0u != m_RendererID);

		glNamedBufferStorage(m_RendererID, byteSize, dataPtr, m_Flags);
		
		GL_CHECK();

		SetupFence();

	}



	void OpenGLShaderStorageBuffer::AddCopyMemoryData(const uint8_t* dataPtr, const uint32_t byteSize)
	{
		const uint32_t offset = m_ByteSize;
		const uint32_t newByteSize = offset + byteSize;

		m_ByteSize += byteSize;
		m_Data.resize(newByteSize);
		CopyOffsetMemoryData(dataPtr, offset, byteSize);
	}

	void OpenGLShaderStorageBuffer::CopyMemoryData(const uint8_t* dataPtr, const uint32_t byteSize)
	{
	    const uint32_t byteSizeBuffer = m_Data.size();

#ifdef RY_GRAFIC_BUFFER_COPY_MEMORY_DATA_ONLY_LARGER_DATA
		if (byteSizeBuffer < byteSize)
		{
#else
	    RY_CORE_WARN_IF(byteSize < byteSizeBuffer, "in the past we woude not resize all the data!");
	    if (byteSizeBuffer != byteSize)
	    {
#endif


			m_Data.resize(byteSize);
			m_ByteSize = byteSize;

		}


		CopyOffsetMemoryData(dataPtr, 0u, byteSize);
	}

	void OpenGLShaderStorageBuffer::CopyOffsetMemoryData(const uint8_t* dataPtr, const uint32_t offset, const uint32_t byteSize)
	{
		const uint32_t expectSize = offset + byteSize;
		RY_CORE_ASSERT(expectSize <= m_ByteSize);
	    RY_CORE_ASSERT(m_ByteSize == m_Data.size(), "cpu memory size mismatch!");
		if (nullptr == dataPtr)
			return;

		uint8_t* offsetDataDstPtr = m_Data.data() + offset;
		std::memcpy(offsetDataDstPtr, dataPtr, byteSize);
	}

	void OpenGLShaderStorageBuffer::LoadGpuDataOnCpu()
	{
		RY_CORE_ASSERT(0u != m_RendererID, "Render-ID not valid!");

	    if (m_ByteSize != m_Data.size())
	    {
	        RY_CORE_ERROR("Resize to match the expected Gpu Size");
	        m_Data.resize(m_ByteSize);
	    }
		uint32_t byteSize = m_Data.size();
		uint8_t* dataPtr = m_Data.data();
	    RY_CORE_ASSERT(m_ByteSize == m_Data.size(),"gpu bytesize not matching expected size cpu memory!");
		glGetNamedBufferSubData(m_RendererID, 0u, byteSize, dataPtr);
		GL_CHECK();
		RY_CORE_WARN("Get GPU Data on CPU is an performance intensive action!");
	}

	void OpenGLShaderStorageBuffer::ClearLocaleDataStore()
	{
		m_Data.clear();
		m_Data.shrink_to_fit();
	}




#pragma endregion

}
