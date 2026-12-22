#include <rypch.h>
#include "OpenGLBuffer.h"

#include <Platform/OpenGL/OpenGLBase.h>
#include <Platform/OpenGL/OpenGLVertexArray.h>
#include <Platform/OpenGL/OpenGLContext.h>
#include <Rynex/Core/Application.h>



#define RY_USE_OLD_OPENGL 0



namespace Rynex {


	namespace Utils {

		static GLenum GetFlagsFromFlagTypes(BufferFlagGPU flag)
		{
			return GL_DYNAMIC_STORAGE_BIT;
		}

		static GLenum GetTarget(BufferType target)
		{
			switch (target)
			{
				RY_CASE_RETURN(BufferType::None, 0u);
				RY_CASE_RETURN(BufferType::ShaderStorage, GL_SHADER_STORAGE_BUFFER);
				RY_CASE_RETURN(BufferType::Index, GL_ELEMENT_ARRAY_BUFFER);
				RY_CASE_RETURN(BufferType::Vertex, GL_ARRAY_BUFFER);
				RY_CASE_RETURN(BufferType::DrawIndirect, GL_DRAW_INDIRECT_BUFFER);
				RY_CASE_RETURN(BufferType::Uniform, GL_UNIFORM_BUFFER);
			default:
				RY_CORE_ASSERT(false, "BufferData, GL_STATIC_DRAW");
				return 0u;
			}
			return 0u;
		}

		static GLint GetMaxUniforms()
		{
			GLint maxUniformBlockSize = 0;
			glGetIntegerv(GL_MAX_UNIFORM_BLOCK_SIZE, &maxUniformBlockSize);
			return maxUniformBlockSize;
		}

	}

#pragma region VertexBuffer


	OpenGLVertexBuffer::OpenGLVertexBuffer(const uint32_t size)
		: m_Buffer(s_Target, nullptr, size, Utils::GetFlagsFromFlagTypes(BufferFlag::None))
		, m_Flag(BufferFlag::None)
	{
	}


	OpenGLVertexBuffer::OpenGLVertexBuffer(const void* vertices, uint32_t size, BufferFlagGPU flag)
		: m_Buffer(s_Target, static_cast<const uint8_t*>(vertices), size, Utils::GetFlagsFromFlagTypes(flag))
		, m_Flag(flag)
	{
	}


	OpenGLVertexBuffer::OpenGLVertexBuffer(const void* vertices, uint32_t size, BufferFlagGPU flag, const BufferLayout& layout)
		: m_Layout(layout)
		, m_Buffer(s_Target, static_cast<const uint8_t*>(vertices), size, Utils::GetFlagsFromFlagTypes(flag))
		, m_Flag(flag)
	{
	}

	OpenGLVertexBuffer::OpenGLVertexBuffer(std::vector<unsigned char>&& data, uint32_t size, BufferFlagGPU flag, const BufferLayout& layout)
		: m_Layout(layout)
		, m_Buffer(s_Target, std::move(data), Utils::GetFlagsFromFlagTypes(flag))
		, m_Flag(flag)
	{
	}

	
	OpenGLVertexBuffer::OpenGLVertexBuffer(const void* vertices, const uint32_t size)
		: m_Buffer(s_Target, static_cast<const uint8_t*>(vertices), size, Utils::GetFlagsFromFlagTypes(BufferFlag::None))
		, m_Flag(BufferFlag::None)
	{
	}

	

	OpenGLVertexBuffer::~OpenGLVertexBuffer()
	{
		RY_CORE_ASSERT(OpenGLThreadContext::IsActive());
	}

    void OpenGLVertexBuffer::SetBufferFlag(const BufferFlagGPU flag)
    {
	    if (flag == m_Flag)
	        return;

	    m_Flag = flag;
	    const uint32_t typeFlag = Utils::GetFlagsFromFlagTypes(m_Flag);
	    m_Buffer.SetBufferFlag(s_Target, typeFlag);
    }

    bool OpenGLVertexBuffer::IsTransferred()
	{
		RY_CORE_NOT_IMPL();
		return false;
	}

	void OpenGLVertexBuffer::Bind() const
	{
		m_Buffer.Bind(s_Target);
	}

	void OpenGLVertexBuffer::UnBind() const
	{
		m_Buffer.UnBind(s_Target);
	}

	void OpenGLVertexBuffer::SetData(const void* data, uint32_t byteSize)
	{
		uint32_t offestByteSize = 0;
		m_Buffer.SetData(s_Target, static_cast<const uint8_t*>(data), offestByteSize, byteSize);
		OnDataChangeCall();
	}

	void OpenGLVertexBuffer::ResizeBuffer(const void* data, uint32_t byteSize)
	{
		uint32_t flag = Utils::GetFlagsFromFlagTypes(m_Flag);
		m_Buffer.ResizeData(s_Target, static_cast<const uint8_t*>(data), byteSize, flag);
		OnSpecificationChangeCall();
	}

	void OpenGLVertexBuffer::CopyData(uint32_t fromPoint, uint32_t toPoint, uint32_t byteSize, Shared<VertexBuffer> vb)
	{
		RY_EXE_ON_MAIN_THREAD_RESUME_ARGS(OpenGLVertexBuffer::CopyData, fromPoint, toPoint, byteSize, vb);

		Shared<OpenGLVertexBuffer> vbOpenGL = std::static_pointer_cast<OpenGLVertexBuffer>(vb);
		uint32_t readVB_ID = vbOpenGL->GetRenderID();
		uint32_t size = vbOpenGL->GetByteSize();
		int32_t space = byteSize + fromPoint;
		RY_CORE_ASSERT(space <= size);
		int32_t space2 = byteSize + toPoint;
		RY_CORE_ASSERT(space2 <= m_Buffer.GetByteSize(), "Write Buffer is not large enough");

		uint32_t rendererID = m_Buffer.GetRenderID();
		glCopyNamedBufferSubData(readVB_ID, rendererID, fromPoint, toPoint, byteSize);
		m_Buffer.LoadGpuDataOnCpu();

		RY_CORE_TRACE("Copy Action Finished!");
		OnDataChangeCall();
	}

	void OpenGLVertexBuffer::AddCopyData( Shared<VertexBuffer> vb)
	{
		RY_EXE_ON_MAIN_THREAD_RESUME_ARGS(OpenGLVertexBuffer::AddCopyData, vb);

		Shared<OpenGLVertexBuffer> vbOpenGL = std::static_pointer_cast<OpenGLVertexBuffer>(vb);
		uint32_t readVB_ID = vbOpenGL->GetRenderID();
		uint32_t sizeRead = vbOpenGL->GetByteSize();
		uint32_t oldSizeWrite = m_Buffer.GetByteSize();

		m_Buffer.LoadGpuDataOnCpu();
		{
			std::vector<uint8_t> data = m_Buffer.GetData();
			RY_CORE_ASSERT(data.size() == oldSizeWrite);
			const uint32_t resizeToByteSize = oldSizeWrite + sizeRead;
			data.resize(resizeToByteSize);

			const uint32_t flag = Utils::GetFlagsFromFlagTypes(m_Flag);
			const uint8_t* dataPtr = data.data();
			m_Buffer.ResizeData(GL_ARRAY_BUFFER, dataPtr, resizeToByteSize, flag);

			OnSpecificationChangeCall();
		}
		const uint32_t rendererID = m_Buffer.GetRenderID();
		glCopyNamedBufferSubData(readVB_ID, rendererID, 0u, oldSizeWrite, sizeRead);
		m_Buffer.LoadGpuDataOnCpu();
		RY_CORE_TRACE("Add Copy New Data Action Finished!");
		OnDataChangeCall();
	}



	const std::vector<unsigned char>& OpenGLVertexBuffer::GetBufferData() const
	{
		return m_Buffer.GetData();
	}

	void OpenGLVertexBuffer::FreeCpuBufferData()
	{
	    m_Buffer.ClearLocaleDataStore();
	}

    void OpenGLVertexBuffer::LoadDataFromGpuToCpu()
    {
	    m_Buffer.LoadGpuDataOnCpu();
    }

    uint32_t OpenGLVertexBuffer::GetVertexCount() const
	{
		const uint32_t size = m_Buffer.GetByteSize() / m_Layout.GetStride();
		return size;
	}

	void OpenGLVertexBuffer::AddParent(OpenGLVertexArray* vertexArrayPtr)
	{


		Shared<OpenGLVertexArray> openGLVertexArrayShared = Asset::GetSharedInPlaceType(vertexArrayPtr);
		for (auto& parent : m_ParentVec)
		{
			if (std::visit([&openGLVertexArrayShared](auto& openGLWeak)-> bool
					{
						if constexpr (std::is_same_v<std::decay_t<decltype(openGLWeak)>, Weak<OpenGLVertexArray>>)
						{
							return openGLWeak.lock() == openGLVertexArrayShared;
						}
						return false;
					}, parent))
			{
				return;
			}
		}
		m_ParentVec.emplace_back(openGLVertexArrayShared);

	}

	void OpenGLVertexBuffer::RemoveParent(OpenGLVertexArray* vertexArrayPtr)
	{
		Shared<OpenGLVertexArray> openGLVertexArrayShared = Asset::GetSharedInPlaceType(vertexArrayPtr);
		uint32_t index = 0u;

		for (auto& parent : m_ParentVec)
		{
			if (std::visit([&openGLVertexArrayShared](auto& openGLWeak) -> bool
				{
					if constexpr (std::is_same_v<std::decay_t<decltype(openGLWeak)>, Weak<OpenGLVertexArray>>)
					{
						return openGLWeak.lock() == openGLVertexArrayShared;
					}
					return false;
				}, parent))
			{
				break;
			}
			index++;
		}
		if (m_ParentVec.size() == index)
			return;

		m_ParentVec.erase(m_ParentVec.begin() + index);

	}

	void OpenGLVertexBuffer::OnSpecificationChangeCall()
	{
		for (auto& parent : m_ParentVec)
		{
			std::visit(
				[vertexBufferClass = this](auto& openGLWeak)-> void
				{
					if (auto openGLShared = openGLWeak.lock())
					{
						openGLShared->OnChildSpecificationChange(vertexBufferClass);
					}
				}
			, parent);
			
			
		}

	}

	void OpenGLVertexBuffer::OnDataChangeCall()
	{
		for (auto& parent : m_ParentVec)
		{
			std::visit(
				[vertexBufferClass = this](auto& openGLWeak)-> void
				{
					if (auto openGLShared = openGLWeak.lock())
					{
						openGLShared->OnChildDataChange(vertexBufferClass);
					}
				}
			, parent);


		}
	}

	void OpenGLVertexBuffer::OnDestroyCall()
	{
		for (auto& parent : m_ParentVec)
		{
			std::visit(
				[vertexBufferClass = this](auto& openGLWeak)-> void
				{
					if (auto openGlShared = openGLWeak.lock())
					{
						openGlShared->OnChildDestroy(vertexBufferClass);
					}
				}
			, parent);


		}
	}
	

#pragma endregion

	
#pragma region IndexBuffer


	OpenGLIndexBuffer::OpenGLIndexBuffer(const uint32_t* indices, const uint32_t count, const BufferFlagGPU flag)
		: m_EllementByte(sizeof(uint32_t))
		, m_Buffer(s_Target, reinterpret_cast<const uint8_t*>(indices), count * sizeof(uint32_t), Utils::GetFlagsFromFlagTypes(flag))
		, m_Flag(flag)
	{
	}

	OpenGLIndexBuffer::OpenGLIndexBuffer(const uint16_t* indices, const uint32_t count, const BufferFlagGPU flag)
		: m_EllementByte(sizeof(uint16_t))
		, m_Buffer(s_Target, reinterpret_cast<const uint8_t*>(indices), count * sizeof(uint16_t), Utils::GetFlagsFromFlagTypes(flag))
		, m_Flag(flag)
	{

	}


	OpenGLIndexBuffer::OpenGLIndexBuffer(std::vector<uint32_t>&& data, const uint32_t count, const BufferFlagGPU flag)
		: m_EllementByte(sizeof(uint32_t))
		, m_Buffer(s_Target, nullptr, count * sizeof(uint32_t), Utils::GetFlagsFromFlagTypes(flag))
		, m_Flag(flag)
	{
		std::vector<uint32_t> dataMove = std::move(data);
		const uint32_t* indices = dataMove.data();
		const uint32_t offset = 0u;
		const uint32_t bytesSize = count * sizeof(uint32_t);
		m_Buffer.SetData(s_Target, reinterpret_cast<const uint8_t*>(indices), offset, bytesSize);


	}

	

	OpenGLIndexBuffer::~OpenGLIndexBuffer()
	{
		RY_CORE_ASSERT(OpenGLThreadContext::IsActive());
	}

    void OpenGLIndexBuffer::SetBufferFlag(const BufferFlagGPU flag)
    {
	    if (flag == m_Flag)
	        return;

	    m_Flag = flag;
	    const uint32_t typeFlag = Utils::GetFlagsFromFlagTypes(m_Flag);
	    m_Buffer.SetBufferFlag(s_Target, typeFlag);
    }


    void OpenGLIndexBuffer::SetData(const uint32_t* indices, uint32_t count)
	{ 
		m_EllementByte = sizeof(uint32_t);
		const uint32_t byteSize = count * m_EllementByte;

		if(byteSize <= m_Buffer.GetByteSize())
		{
			const uint32_t offset = 0u;
			m_Buffer.SetData(s_Target, reinterpret_cast<const uint8_t*>(indices), offset, byteSize);

		}
		else
		{
			const GLenum flag = Utils::GetFlagsFromFlagTypes(m_Flag);
			m_Buffer.ResizeData(s_Target, reinterpret_cast<const uint8_t*>(indices), byteSize, flag);
		}
		OnSpecifcationChangeCall();
	}

	void OpenGLIndexBuffer::SetData(const uint16_t* indices, uint32_t count)
	{
		m_EllementByte = sizeof(uint16_t);
		const uint32_t byteSize = count * m_EllementByte;

		if (byteSize <= m_Buffer.GetByteSize())
		{
			const uint32_t offset = 0u;
			m_Buffer.SetData(s_Target, reinterpret_cast<const uint8_t*>(indices), offset, byteSize);
		}
		else
		{
			const GLenum flag = Utils::GetFlagsFromFlagTypes(m_Flag);
			m_Buffer.ResizeData(s_Target, reinterpret_cast<const uint8_t*>(indices), byteSize, flag);
		}

		OnSpecifcationChangeCall();
	}

	void OpenGLIndexBuffer::CopyData(uint32_t fromPoint, uint32_t toPoint, uint32_t byteSize, Shared<IndexBuffer> ib)
	{
		RY_EXE_ON_MAIN_THREAD_RESUME_ARGS(OpenGLIndexBuffer::CopyData, fromPoint, toPoint, byteSize, ib);
		RY_CORE_ASSERT(0u != m_Buffer.GetRenderID(), "Not set Buffer ID!");

		Shared<OpenGLIndexBuffer> vbOpenGL = std::static_pointer_cast<OpenGLIndexBuffer>(ib);
		const uint32_t readVB_ID = vbOpenGL->GetRenderID();
		RY_CORE_ASSERT(0u != readVB_ID, "Not set Buffer ID!");
		const uint32_t byteSizeRead = vbOpenGL->GetByteSize();
		const int32_t spaceRead = byteSize + fromPoint;
		RY_CORE_ASSERT(spaceRead <= byteSizeRead);
		const int32_t spaceWrite = byteSize + toPoint;
		RY_CORE_ASSERT(spaceWrite <= GetByteSize(), "Write Buffer is not large enough");

		glCopyNamedBufferSubData(readVB_ID, m_Buffer.GetRenderID(), fromPoint, toPoint, byteSize);		

		std::vector<uint8_t>& byteVec = m_Buffer.GetData();
		uint8_t* dataBytePtr = byteVec.data();
		glGetNamedBufferSubData(m_Buffer.GetRenderID(), 0, GetByteSize(), dataBytePtr);

		RY_CORE_TRACE("Copy Action finished!");
		OnSpecifcationChangeCall();
	}

	void OpenGLIndexBuffer::AddCopyData(Shared<IndexBuffer> ib)
	{
		RY_EXE_ON_MAIN_THREAD_RESUME_ARGS(OpenGLIndexBuffer::AddCopyData, ib);

		Shared<OpenGLIndexBuffer> vbOpenGL = std::static_pointer_cast<OpenGLIndexBuffer>(ib);
		uint32_t readVB_ID = vbOpenGL->GetRenderID();
		RY_CORE_ASSERT(0u != m_Buffer.GetRenderID(), "Not set Buffer ID!");
		RY_CORE_ASSERT(0u != readVB_ID, "Not set Buffer ID!");

		uint32_t countRead = vbOpenGL->GetCount();
		uint32_t byteSizeRead = vbOpenGL->GetByteSize();
		uint32_t oldCountWrite = GetCount();
		uint32_t oldByteSizeWrite = GetByteSize();

		std::vector<uint8_t>& byteVec = m_Buffer.GetData();
		uint8_t* dataBytePtr = byteVec.data();
		glGetNamedBufferSubData(m_Buffer.GetRenderID(), 0u, oldByteSizeWrite, dataBytePtr);

		uint32_t newByteSizeWhrit = GetByteSize();

		glNamedBufferStorage(m_Buffer.GetRenderID(), newByteSizeWhrit, dataBytePtr, Utils::GetFlagsFromFlagTypes(m_Flag));
		glCopyNamedBufferSubData(readVB_ID, m_Buffer.GetRenderID(), 0u, oldByteSizeWrite, byteSizeRead);
		glGetNamedBufferSubData(m_Buffer.GetRenderID(), 0u, GetByteSize(), dataBytePtr);


		RY_CORE_TRACE("Add Copy New Data Action Finished!");
		OnSpecifcationChangeCall();
	}

    void OpenGLIndexBuffer::LoadDataFromGpuToCpu()
    {
	    m_Buffer.LoadGpuDataOnCpu();
    }


    const std::vector<uint8_t>& OpenGLIndexBuffer::GetBufferData() const
	{
		return m_Buffer.GetData();
	}

	void OpenGLIndexBuffer::FreeCpuBufferData()
	{
		RY_CORE_NOT_IMPL();

	}


	bool OpenGLIndexBuffer::IsTransferred()
	{
		RY_CORE_NOT_IMPL();
		return false;
	}

	void OpenGLIndexBuffer::Bind() const
	{
		m_Buffer.Bind(s_Target);
	}

	void OpenGLIndexBuffer::UnBind() const
	{
		m_Buffer.UnBind(GL_ELEMENT_ARRAY_BUFFER);
	}

	

	void OpenGLIndexBuffer::AddParent(OpenGLVertexArray* vertexArrayPtr)
	{
		Shared<OpenGLVertexArray> openGLStorageBufferShared = Asset::GetSharedInPlaceType(vertexArrayPtr);
		for (Weak<OpenGLVertexArray>& openGLStorageBufferWeek : m_ParentVec)
		{
			if (openGLStorageBufferWeek.lock() == openGLStorageBufferShared)
				return;
		}
		m_ParentVec.emplace_back(openGLStorageBufferShared);
	}

	void OpenGLIndexBuffer::RemoveParent(OpenGLVertexArray* vertexArrayPtr)
	{
		Shared<OpenGLVertexArray> openGLVertexArrayShared = Asset::GetSharedInPlaceType(vertexArrayPtr);
		uint32_t index = 0u;
		for (Weak<OpenGLVertexArray>& openGLVertexArrayWeek : m_ParentVec)
		{
			if (openGLVertexArrayWeek.lock() == openGLVertexArrayShared)
				return;
		}
		if (index == m_ParentVec.size())
			return;

		m_ParentVec.erase(m_ParentVec.begin() + index);
	}

	void OpenGLIndexBuffer::OnSpecifcationChangeCall()
	{
		for (Weak<OpenGLVertexArray>& vertexAttributeObjectWeak : m_ParentVec)
		{
			if (Shared<OpenGLVertexArray> vertexAttributeObjectShared = vertexAttributeObjectWeak.lock())
			{
				vertexAttributeObjectShared->OnChildSpecificationChange(this);
			}
		}
	}

	void OpenGLIndexBuffer::OnDataChangeCall()
	{
		for (Weak<OpenGLVertexArray>& vertexAttributeObjectWeak : m_ParentVec)
		{
			if (Shared<OpenGLVertexArray> vertexAttributeObjectShared = vertexAttributeObjectWeak.lock())
			{
				vertexAttributeObjectShared->OnChildDataChange(this);
			}
		}
	}

	void OpenGLIndexBuffer::OnDestroyCall()
	{
		for (Weak<OpenGLVertexArray>& vertexAttributeObjectWeak : m_ParentVec)
		{
			if (Shared<OpenGLVertexArray> vertexAttributeObjectShared = vertexAttributeObjectWeak.lock())
			{
				vertexAttributeObjectShared->OnChildDestroy(this);
			}
		}
	}

#pragma endregion


#pragma region StorageBuffer

	OpenGLStorageBuffer::OpenGLStorageBuffer(uint32_t byteSize, BufferFlagGPU flag)
		: m_Buffer(GL_SHADER_STORAGE_BUFFER, nullptr, byteSize, Utils::GetFlagsFromFlagTypes(flag))
		, m_Target(GL_SHADER_STORAGE_BUFFER)
		, m_FlagTypes(flag)
	{
	}

	OpenGLStorageBuffer::OpenGLStorageBuffer(const void* dataPtr, uint32_t byteSize, BufferType buffertype, BufferFlagGPU flag)
		: m_Buffer(Utils::GetTarget(buffertype), static_cast<const uint8_t*>(dataPtr), byteSize, Utils::GetFlagsFromFlagTypes(flag))
		, m_Target(Utils::GetTarget(buffertype))
		, m_FlagTypes(flag)
	{
	}

	OpenGLStorageBuffer::OpenGLStorageBuffer(const void* dataPtr, uint32_t byteSize, BufferFlagGPU flag)
		: m_Buffer(GL_SHADER_STORAGE_BUFFER, static_cast<const uint8_t*>(dataPtr), byteSize, Utils::GetFlagsFromFlagTypes(flag))
		, m_Target(GL_SHADER_STORAGE_BUFFER)
		, m_FlagTypes(flag)
	{
	}
	
	OpenGLStorageBuffer::~OpenGLStorageBuffer()
	{
		RY_CORE_ASSERT(OpenGLThreadContext::IsActive());
	}

    void OpenGLStorageBuffer::SetBufferFlag(const BufferFlagGPU flag)
    {
	    if (flag == m_FlagTypes)
	        return;

	    m_FlagTypes = flag;

	    const uint32_t flagType = Utils::GetFlagsFromFlagTypes(m_FlagTypes);
	    m_Buffer.SetBufferFlag(m_Target, flagType);
    }

    void OpenGLStorageBuffer::SetBufferFlag(const BufferType type, const BufferFlagGPU flag)
    {
	    const uint32_t target = Utils::GetTarget(type);
	    if (target == m_Target && flag == m_FlagTypes)
	        return;

	    m_Target = target;
	    m_FlagTypes = flag;

	    const uint32_t flagType = Utils::GetFlagsFromFlagTypes(m_FlagTypes);
	    m_Buffer.SetBufferFlag(m_Target, flagType);
    }

	bool OpenGLStorageBuffer::IsTransferred()
	{
		return m_Buffer.IsTransferred();
	}

	void OpenGLStorageBuffer::Bind(uint32_t slot)
	{
		m_Buffer.BindSlot(m_Target, slot);
	}

	void OpenGLStorageBuffer::UnBind(uint32_t slot)
	{
		m_Buffer.UnBindSlot(m_Target, slot);
	}


	

	void OpenGLStorageBuffer::SetData(const void* dataPtr, uint32_t byteSize)
	{
		m_Buffer.SetData(m_Target, static_cast<const uint8_t*>(dataPtr), 0u, byteSize);
	}

	void OpenGLStorageBuffer::SetData(const void* dataPtr, uint32_t offset, uint32_t byteSize)
	{
		m_Buffer.SetData(m_Target, static_cast<const uint8_t*>(dataPtr), offset, byteSize);
	}



    void OpenGLStorageBuffer::ResizeBuffer(uint32_t byteSize)
	{
		m_Buffer.ResizeData(m_Target, byteSize);
	}

	void OpenGLStorageBuffer::ResizeBuffer(const void* dataPtr, uint32_t byteSize)
	{
		uint32_t falgs = m_Buffer.GetFlags();
		m_Buffer.ResizeData(m_Target, static_cast<const uint8_t*>(dataPtr), byteSize, falgs);
	}

	void OpenGLStorageBuffer::OnChildSpecificationChange(OpenGLUniformBuffer* uniformBufferPtr)
	{
		RY_CORE_NOT_IMPL();
	}

	void OpenGLStorageBuffer::OnChildDataChange(OpenGLUniformBuffer* uniformBufferPtr)
	{
		RY_CORE_NOT_IMPL();
	}

	void OpenGLStorageBuffer::OnChildDestroy(OpenGLUniformBuffer* uniformBufferPtr)
	{
		RY_CORE_NOT_IMPL();
	}

	void OpenGLStorageBuffer::OnChildSpecificationChange(OpenGLVertexBuffer* vertexBufferPtr)
	{
		RY_CORE_NOT_IMPL();
	}

	void OpenGLStorageBuffer::OnChildDataChange(OpenGLVertexBuffer* vertexBufferPtr)
	{
		RY_CORE_NOT_IMPL();
	}

	void OpenGLStorageBuffer::OnChildDestroy(OpenGLVertexBuffer* vertexBufferPtr)
	{
		RY_CORE_NOT_IMPL();
	}

#pragma endregion


#pragma region UniformBuffer

	OpenGLUniformBuffer::OpenGLUniformBuffer(std::vector<uint8_t>&& data, const BufferLayout& layout, BufferFlagGPU flag)
		: m_Layout(layout)
		, m_Buffer(s_Target, std::move(data), Utils::GetFlagsFromFlagTypes(flag))
		, m_FlagTypes(flag)
	{
		RY_CORE_ASSERT(m_Buffer.GetByteSize() % 16 == 0, "OpenGL UniformBuffer need to be 16 bytes");
	}

	OpenGLUniformBuffer::OpenGLUniformBuffer(uint32_t byteSize)
		: m_Layout()
		, m_Buffer(s_Target, nullptr,byteSize, Utils::GetFlagsFromFlagTypes(BufferFlag::Dynamic))
		, m_FlagTypes(BufferFlag::Dynamic)
	{
		
		RY_CORE_ASSERT(m_Buffer.GetByteSize() % 16 == 0, "OpenGL UniformBuffer need to be 16 bytes");
	}

	OpenGLUniformBuffer::OpenGLUniformBuffer(const void* data, uint32_t byteSize)
		: m_Layout()
		, m_Buffer(s_Target, static_cast<const uint8_t*>(data), byteSize, Utils::GetFlagsFromFlagTypes(BufferFlag::Dynamic))
		, m_FlagTypes(BufferFlag::Dynamic)

	{
		RY_CORE_ASSERT(m_Buffer.GetByteSize() < Utils::GetMaxUniforms(), "to large!");
		RY_CORE_ASSERT(m_Buffer.GetByteSize() % 16 == 0, "OpenGL UniformBuffer need to be 16 bytes");
		
		CheckLayout();
	}

	OpenGLUniformBuffer::OpenGLUniformBuffer(const void* data, uint32_t byteSize, const BufferLayout& layout)
		: m_Layout(layout)
		, m_Buffer(s_Target, static_cast<const uint8_t*>(data), byteSize, Utils::GetFlagsFromFlagTypes(BufferFlag::Dynamic))
		, m_FlagTypes(BufferFlag::Dynamic)
	{
		RY_CORE_ASSERT(m_Buffer.GetByteSize() % 16 == 0, "OpenGL UniformBuffer need to be 16 bytes");
	}

	OpenGLUniformBuffer::OpenGLUniformBuffer(const void* data, uint32_t byteSize, const BufferLayout& layout, BufferFlagGPU flag)
		: m_Layout(layout)
		, m_Buffer(s_Target, static_cast<const uint8_t*>(data), byteSize, Utils::GetFlagsFromFlagTypes(flag))
		, m_FlagTypes(flag)
	{
		RY_CORE_ASSERT(m_Buffer.GetByteSize() % 16 == 0, "OpenGL UniformBuffer need to be 16 bytes");
	}

	OpenGLUniformBuffer::OpenGLUniformBuffer(const Shared<OpenGLUniformBuffer>& uniformBufferOpenGL)
		: m_Layout(uniformBufferOpenGL->m_Layout)
		, m_Buffer(s_Target, uniformBufferOpenGL->m_Buffer)
		, m_FlagTypes(uniformBufferOpenGL->m_FlagTypes)
	{
	}

	OpenGLUniformBuffer::~OpenGLUniformBuffer()
	{
		RY_CORE_ASSERT(OpenGLThreadContext::IsActive());
	}

    void OpenGLUniformBuffer::SetBufferFlag(const BufferFlagGPU flag)
    {

	    if (flag == m_FlagTypes)
	        return;

	    m_FlagTypes = flag;
	    const uint32_t typeFlag = Utils::GetFlagsFromFlagTypes(m_FlagTypes);
        m_Buffer.SetBufferFlag(s_Target,typeFlag);

    }


    bool OpenGLUniformBuffer::IsTransferred()
	{
		return m_Buffer.IsTransferred();
	}


	void OpenGLUniformBuffer::Bind(uint32_t slot)
	{
		m_Buffer.BindSlot(s_Target, slot);
	}

	void OpenGLUniformBuffer::UnBind(uint32_t slot)
	{
		m_Buffer.BindSlot(s_Target, slot);
	}

	void OpenGLUniformBuffer::SetData(const void* data, uint32_t byteSize)
	{
		SetData(data, 0u, byteSize);
	}

	void OpenGLUniformBuffer::SetData(const void* data, uint32_t offset, uint32_t byteSize)
	{
		m_Buffer.SetData(s_Target, static_cast<const uint8_t*>(data), offset, byteSize);
	}

    void OpenGLUniformBuffer::SetData(const Span<const Byte> dataBlock)
    {
	    constexpr uint32_t byteOffset = 0u;
	    SetData(dataBlock, byteOffset);
    }

    void OpenGLUniformBuffer::SetData(const Span<const Byte> dataBlock, const uint32_t offset)
    {
	    const Byte* dataByte = dataBlock.data();
	    const uint8_t* dataPtr = reinterpret_cast<const uint8_t*>(dataByte);
	    const uint32_t byteSize = dataBlock.size();
	    m_Buffer.SetData(s_Target, dataPtr, offset, byteSize);
    }

    void OpenGLUniformBuffer::LoadDataFromGpuToCpu()
    {
	    m_Buffer.LoadGpuDataOnCpu();
    }

	const std::vector<uint8_t>& OpenGLUniformBuffer::GetBufferData()const
	{
		return m_Buffer.GetData();
	}

	void OpenGLUniformBuffer::FreeCpuBufferData()
	{
		auto& vecData = m_Buffer.GetData();
		vecData.clear();
	}


	void OpenGLUniformBuffer::AddParent(OpenGLStorageBuffer* storageBufferPtr)
	{	
		Shared<OpenGLStorageBuffer> openGLStorageBufferRef = Asset::GetSharedInPlaceType(storageBufferPtr);
		for (Weak<OpenGLStorageBuffer>& openGLStorageBufferWeek : m_ParentVec)
		{
			if (openGLStorageBufferWeek.lock() == openGLStorageBufferRef)
				return;
		}
		m_ParentVec.emplace_back(openGLStorageBufferRef);

	}

	

	void OpenGLUniformBuffer::RemoveParent(OpenGLStorageBuffer* storageBufferPtr)
	{
		Shared<OpenGLStorageBuffer> openGLStorageBufferRef = Asset::GetSharedInPlaceType(storageBufferPtr);
		uint32_t index = 0u;
		for (Weak<OpenGLStorageBuffer>& openGLStorageBufferWeek : m_ParentVec)
		{
			if (openGLStorageBufferWeek.lock() == openGLStorageBufferRef)
				break;
			index++;
		}
		if (index == m_ParentVec.size())
			return;

		m_ParentVec.erase(m_ParentVec.begin() + index);
	}

	void OpenGLUniformBuffer::CheckLayout()
	{
		uint32_t size = 0ul;
		for (const BufferElement& element : m_Layout)
		{
			size += element.m_Size;
			uint8_t size16 = size % 16;
      		RY_CORE_ASSERT(!(element.m_Size > 16 && size16 != 0));

		}
	}

#pragma endregion

#pragma region IndrectBuffer

	OpenGLIndirectBuffer::OpenGLIndirectBuffer(uint32_t byteSize)
		: m_Buffer(s_Target, nullptr, byteSize, s_FlagsOptimize)
		, m_Layout({
			{ShaderDataType::Uint, "Count"},
			{ShaderDataType::Uint, "InstanceCount"},
			{ShaderDataType::Uint, "FirstIndex"},
			{ShaderDataType::Int, "BaseVertex"},
			{ShaderDataType::Uint, "BaseInstance"}
		}, 0u)
	{
		uint32_t byteSizeBuffer = GetByteSize();
		uint32_t stride = m_Layout.GetStride();
		uint32_t byteModuleStride = byteSizeBuffer % stride;
		RY_CORE_ASSERT(16u <= byteSizeBuffer, "OpenGL IndirectBuffer need to be 16 bytes (or more)");
		RY_CORE_ASSERT(0u == byteModuleStride, "OpenGL IndirectBuffer");

	}

	OpenGLIndirectBuffer::OpenGLIndirectBuffer(uint32_t byteSize, const BufferLayout& layout)
		: m_Buffer(s_Target, nullptr, byteSize, s_FlagsOptimize)
		, m_Layout(layout)
	{
		uint32_t byteSizeBuffer = GetByteSize();
		uint32_t stride = m_Layout.GetStride();
		uint32_t byteModuleStride = byteSizeBuffer % stride;
		RY_CORE_ASSERT(16u <= byteSizeBuffer, "OpenGL IndirectBuffer need to be 16 bytes (or more)");
		RY_CORE_ASSERT(0u == byteModuleStride, "OpenGL IndirectBuffer");

	}

	OpenGLIndirectBuffer::OpenGLIndirectBuffer(const void* data, uint32_t byteSize)
		: m_Buffer(s_Target, static_cast<const uint8_t*>(data), byteSize, s_FlagsOptimize)
		, m_Layout({
			{ShaderDataType::Uint, "Count"},
			{ShaderDataType::Uint, "InstanceCount"},
			{ShaderDataType::Uint, "FirstIndex"},
			{ShaderDataType::Int, "BaseVertex"},
			{ShaderDataType::Uint, "BaseInstance"}
		}, 0u)
	{
		uint32_t byteSizeBuffer = GetByteSize();
		uint32_t stride = m_Layout.GetStride();
		uint32_t byteModuleStride = byteSizeBuffer % stride;
		RY_CORE_ASSERT(16u <= byteSizeBuffer, "OpenGL IndirectBuffer need to be 16 bytes (or more)");
		RY_CORE_ASSERT(0u == byteModuleStride, "OpenGL IndirectBuffer");
	}

	OpenGLIndirectBuffer::OpenGLIndirectBuffer(const void* data, uint32_t byteSize, const BufferLayout& layout)
		: m_Buffer(s_Target, static_cast<const uint8_t*>(data), byteSize, s_FlagsOptimize)
		, m_Layout(layout)
	{
		uint32_t byteSizeBuffer = GetByteSize();
		uint32_t stride = m_Layout.GetStride();
		uint32_t byteModuleStride = byteSizeBuffer % stride;
		RY_CORE_ASSERT(16u <= byteSizeBuffer, "OpenGL IndirectBuffer need to be 16 bytes (or more)");
		RY_CORE_ASSERT(0u == byteModuleStride, "OpenGL IndirectBuffer");
	}

	OpenGLIndirectBuffer::~OpenGLIndirectBuffer()
	{
	}

    void OpenGLIndirectBuffer::SetBufferFlag(BufferFlagGPU flag)
    {
	    const uint32_t typeFlag = Utils::GetFlagsFromFlagTypes(flag);
	    if (m_Flag == typeFlag)
	        return;

	    m_Flag = typeFlag;
	    m_Buffer.SetBufferFlag(s_Target, m_Flag);
    }

    bool OpenGLIndirectBuffer::IsTransferred()
	{
		return m_Buffer.IsTransferred();
	}

	void OpenGLIndirectBuffer::Bind() const
	{
		m_Buffer.Bind(s_Target);
	}

	void OpenGLIndirectBuffer::UnBind() const
	{
		m_Buffer.UnBind(s_Target);
	}

	

	void OpenGLIndirectBuffer::SetData(const void* data, uint32_t byteSize)
	{
		const uint8_t* byteDataPtr = static_cast<const uint8_t*>(data);
		m_Buffer.SetData(s_Target, byteDataPtr, 0u, byteSize);
	}



	void OpenGLIndirectBuffer::ResizeBuffer(uint32_t byteSize)
	{
		m_Buffer.ResizeData(s_Target, byteSize);
	}

	void OpenGLIndirectBuffer::ResizeBuffer(const void* data, uint32_t byteSize)
	{
		const uint8_t* byteDataPtr = static_cast<const uint8_t*>(data);
		m_Buffer.ResizeData(s_Target, byteDataPtr, byteSize, s_FlagsOptimize);
	}

	void OpenGLIndirectBuffer::SetLayout(const BufferLayout& layout)
	{
		m_Layout = layout;
		uint32_t byteSizeBuffer = GetByteSize();
		uint32_t stride = m_Layout.GetStride();
		uint32_t byteModuleStride = byteSizeBuffer % stride;
		RY_CORE_ASSERT(16u <= byteSizeBuffer, "OpenGL IndirectBuffer need to be 16 bytes (or more)");
		RY_CORE_ASSERT(0u == byteModuleStride, "OpenGL IndirectBuffer");
	}


#pragma endregion
	
}