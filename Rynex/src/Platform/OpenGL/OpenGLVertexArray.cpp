#include <rypch.h>
#include "OpenGLVertexArray.h"

#include <Platform/OpenGL/OpenGLBase.h>
#include <Platform/OpenGL/OpenGLBuffer.h>

#include <glad/glad.h>

namespace Rynex {
#define RY_OPENGL_VERTEX_OLD 0
#define RY_OPENGL_VAO_ABSTRACTION_DISABLE 0
	namespace Utils{

		static GLenum ShaderDaterTyToOpenGLBaseType(ShaderDataType type)
		{
			switch (type)
			{
				case ShaderDataType::Float:
				case ShaderDataType::Float2:
				case ShaderDataType::Float3:
				case ShaderDataType::Float4:
				case ShaderDataType::Float3x3:
				case ShaderDataType::Float4x4:
					return GL_FLOAT;
					//caseShaderDataType::FloatArray:	return 4;
				case ShaderDataType::Int:
				case ShaderDataType::Int2:
				case ShaderDataType::Int3:
				case ShaderDataType::Int4:
				case ShaderDataType::Int3x3:	
				case ShaderDataType::Int4x4:	
					return GL_INT;
				//case ShaderDataType::IntArray:	return 4;
				case ShaderDataType::Uint:
				case ShaderDataType::Uint2:
				case ShaderDataType::Uint3:
				case ShaderDataType::Uint4:
					return GL_UNSIGNED_INT;
			}
			RY_CORE_ASSERT(false, "No, Valid enum Type!");
			return GL_UNSIGNED_INT;
		}

		static bool ShaderDaterTypeSameType(ShaderDataType typeA, ShaderDataType typeB)
		{
			return ShaderDaterTyToOpenGLBaseType(typeA) == ShaderDaterTyToOpenGLBaseType(typeB);
		}

		static uint32_t PrimitvVertxCount( const VertexArray::Primitive& primitv, uint32_t vertexCount)
		{
			switch (primitv)
			{
			case VertexArray::Primitive::Triangle:		return vertexCount / 3u;
			case VertexArray::Primitive::TriangleStrips:	return vertexCount - 2u;
			case VertexArray::Primitive::TriangleFan:		return vertexCount - 2u;
			case VertexArray::Primitive::Line:			return vertexCount / 2u;
			case VertexArray::Primitive::LineLoop:		return vertexCount - 2u;
			case VertexArray::Primitive::LineStrips:		return vertexCount - 2u;
			case VertexArray::Primitive::Points:			return vertexCount;
			case VertexArray::Primitive::Patches:			return vertexCount;
			default: return 0u;
			}
		}

		static uint32_t VertexCount(const std::vector<OpenGLVertexArray::VertexElements>& vertexElements, const Shared<IndexBuffer>& index, const VertexArray::Primitive& primitv)
		{
			if (!vertexElements.empty() && index)
			{
				return PrimitvVertxCount(primitv, index->GetCount());
			}
			return 0;
		}

		static GLenum PrimitiveGL(VertexArray::Primitive primitive)
		{
			switch (primitive)
			{
				RY_INTERNLE_GET_OPENGL_MACRO_CASE(VertexArray::Primitive::Triangle, GL_TRIANGLES);
				RY_INTERNLE_GET_OPENGL_MACRO_CASE(VertexArray::Primitive::TriangleStrips, GL_TRIANGLE_STRIP);
				RY_INTERNLE_GET_OPENGL_MACRO_CASE(VertexArray::Primitive::TriangleFan, GL_TRIANGLE_FAN);
				RY_INTERNLE_GET_OPENGL_MACRO_CASE(VertexArray::Primitive::Line, GL_LINE);
				RY_INTERNLE_GET_OPENGL_MACRO_CASE(VertexArray::Primitive::LineLoop, GL_LINE);
				RY_INTERNLE_GET_OPENGL_MACRO_CASE(VertexArray::Primitive::LineStrips, GL_LINE_STRIP);
				RY_INTERNLE_GET_OPENGL_MACRO_CASE(VertexArray::Primitive::Points, GL_LINE_STRIP);
				RY_INTERNLE_GET_OPENGL_MACRO_CASE(VertexArray::Primitive::Patches, GL_PATCHES);
				RY_INTERNLE_GET_OPENGL_MACRO_DEFAULT(VertexArray::Primitv);
			}
		}
	}

	uint32_t OpenGLVertexArray::s_LastBindVAO = 0u;

	OpenGLVertexArray::OpenGLVertexArray()
		: m_Primitive(VertexArray::Primitive::Triangle)
		, m_PrimitiveGL(GL_TRIANGLES)
	{
		RY_PROFILE_FUNCTION();
		RY_EXE_ON_MAIN_THREAD_FUNCTION(OpenGLVertexArray::CreateID);

	}

	OpenGLVertexArray::~OpenGLVertexArray()
	{
		RY_CORE_ASSERT(OpenGLThreadContext::IsActive());
		DestroyID();

		for (VertexElements& vertexElements : m_VertexElements)
		{
			RY_DESTROY_REF(vertexElements.m_Buffer);
		}
		m_VertexElements.clear();
		RY_DESTROY_REF(m_IndexBuffer);
	}



	void OpenGLVertexArray::Bind() const
	{
		RY_CORE_ASSERT(0u != m_RendererID);
		OpenGLRenderCommand::BindVertexArray(m_RendererID);
	}

	void OpenGLVertexArray::UnBind() const
	{
		RY_CORE_ASSERT(0u != m_RendererID);
		OpenGLRenderCommand::BindVertexArray(0);
	}

	void OpenGLVertexArray::SetPrimitive(Primitive primitive)
	{
		m_Primitive = primitive;
		m_PrimitiveGL = Utils::PrimitiveGL(m_Primitive);
	}

	VertexArray::Primitive OpenGLVertexArray::GetPrimitive()
	{
		return m_Primitive;
	}

	void OpenGLVertexArray::ClearVertexBuffers()
	{
	    uint32_t i = 0;
	    for (VertexElements& vertexElements : m_VertexElements)
	    {
	        uint32_t size = vertexElements.m_UseLayout.GetLength();
	        glDisableVertexArrayAttrib(m_RendererID, i);
	        Shared<OpenGLVertexBuffer> vertexBufferOpenGL = std::static_pointer_cast<OpenGLVertexBuffer>(vertexElements.m_Buffer);
	        vertexBufferOpenGL->RemoveParent(this);
	        RY_DESTROY_REF(vertexElements.m_Buffer);
	        i++;
	    }

	    m_VertexElements.clear();
	}

	

	void OpenGLVertexArray::AddVertexBuffer(const Shared<VertexBuffer>& vertexBuffer)
	{
		Shared<VertexBuffer> vertexBufferCopy = vertexBuffer;
		BufferLayout layout = vertexBufferCopy->GetLayout();

		RY_EXE_ON_MAIN_THREAD_RESUME_ARGS(OpenGLVertexArray::AddVertexBufferToList, vertexBufferCopy, layout);

		
		RY_CORE_ASSERT(0u != m_RendererID);
		
		AddVertexBufferToList(vertexBufferCopy, layout);

		
	}

	void OpenGLVertexArray::AddVertexBuffer(const Shared<VertexBuffer>& vertexBuffer, const BufferLayout& layout)
	{
		const Shared<VertexBuffer>& vb = vertexBuffer;
#ifdef RY_OPENGL_MAIN_THREADE
		if (!OpenGLThreadContext::IsActive())
		{
			std::function<void()> func = std::bind(&OpenGLVertexArray::AddVertexBufferToList, this, vb, layout);
#if RY_GRAFIC_SUBMIT_TO_MAIN_THREAD_WITHE_OUT_WAIT
			Application::Get().SubmiteToMainThreedQueue(func);
#else
			Application::Get().SubmiteToMainThreedQueueWait(func);
#endif
			return;
		}
#else
		RY_EXE_ON_MAIN_THREAD_RESUME_ARGS(OpenGLVertexArray::AddVertexBufferToList, vb, layout);
#endif

		RY_CORE_ASSERT(0u != m_RendererID);

		AddVertexBufferToList(vb, layout);
	}

	void OpenGLVertexArray::SetIndexBuffer(const Shared<IndexBuffer>& indexBuffer)
	{
#ifdef RY_OPENGL_MAIN_THREADE
		if (!OpenGLThreadContext::IsActive())
		{
			std::function<void()> func = std::bind(&OpenGLVertexArray::SetIndexBuffer, this, indexBuffer);
#if RY_GRAFIC_SUBMIT_TO_MAIN_THREAD_WITHE_OUT_WAIT
			Application::Get().SubmiteToMainThreedQueue(func);
#else
			Application::Get().SubmiteToMainThreedQueueWait(func);
#endif
			return;
		}
#else
		RY_EXE_ON_MAIN_THREAD_RESUME_ARGS(OpenGLVertexArray::SetIndexBuffer, indexBuffer);
#endif

		RY_CORE_ASSERT(0u != m_RendererID);
		

		if (nullptr == m_IndexBuffer)
		{
			Shared<OpenGLIndexBuffer> indexBufferOpengGLOld = std::static_pointer_cast<OpenGLIndexBuffer>(indexBuffer);
			indexBufferOpengGLOld->RemoveParent(this);
		}
		m_IndexBuffer = indexBuffer;
#if RY_OPENGL_VAO_ABSTRACTION_DISABLE
		m_RenderPrimitivCount = Utils::VertexCount(m_VertexBuffers, m_DepthIAB, m_Primitive);
#else
		m_RenderPrimitivCount = Utils::VertexCount(m_VertexElements, m_IndexBuffer, m_Primitive);

#endif

#if RY_OPENGL_VERTEX_OLD
		glBindVertexArray(m_RendererID);
		m_DepthIAB->Bind();
		glBindVertexArray(0);
#else
		Shared<OpenGLIndexBuffer> indexBufferOpengGL = std::static_pointer_cast<OpenGLIndexBuffer>(indexBuffer);
		indexBufferOpengGL->AddParent(this);
		uint32_t indexBufferRenderID = indexBufferOpengGL->GetRenderID();
		glVertexArrayElementBuffer(m_RendererID, indexBufferRenderID);

#endif
		
	}

#if 1
	const Shared<IndexBuffer>& OpenGLVertexArray::GetIndexBuffer() const
	{
		return m_IndexBuffer;
	}
#endif

	void OpenGLVertexArray::SetVertexBufferNew(const Shared<VertexBuffer>& vertexBuffer)
	{
#ifdef RY_OPENGL_MAIN_THREADE
		if (!OpenGLThreadContext::IsActive())
		{
			Application::Get().SubmiteToMainThreedQueue(std::bind(&OpenGLVertexArray::SetVertexBufferNew, this, vertexBuffer));
			return;
		}
#else
		RY_EXE_ON_MAIN_THREAD_RESUME_ARGS(OpenGLVertexArray::SetVertexBufferNew, vertexBuffer);
#endif
		RY_CORE_ASSERT(0u != m_RendererID);


#if 1
		uint32_t bindIndex = 0u;
		uint32_t elementsCount = 0u;
		GLint absolutOffset = 0u;
		for (VertexElements& vElemt : m_VertexElements)
		{
			BufferLayout& layout = vElemt.m_UseLayout;
			Shared<VertexBuffer> vab = vElemt.m_Buffer;
			
			RY_CORE_ASSERT(nullptr != vab);
			if (vertexBuffer == vab)
			{
				Shared<OpenGLVertexBuffer> vertexBufferOpenGL = std::static_pointer_cast<OpenGLVertexBuffer>(vab);
				if (!SetupVertexBuffersToVertexAttributeObject(bindIndex, layout, vertexBufferOpenGL))
				{
					bindIndex++;
					continue;
				}
				if(IsLayoutEqual(layout, vertexBufferOpenGL))
				{
					bindIndex++;
					continue;
				}

				SetupVertexBuffersToLayoutVertexAttributeObject(bindIndex, elementsCount, layout, vertexBufferOpenGL);
				return;
			}
		    elementsCount += layout.GetLength();
			bindIndex++;
		}
		RY_CORE_ASSERT(false, "We didn't found this vertex buffer in the current List!");
#else
		Invalidate();
#endif
	}

	uint32_t OpenGLVertexArray::GetVertexBuffersCount() const
	{
		uint32_t count = static_cast<uint32_t>(m_VertexElements.size());
		return count;
	}

	

	

	void OpenGLVertexArray::SetBoxAABB(BufferElement positionElement)
	{		
		
#ifdef RY_OPENGL_MAIN_THREADE
		if (!OpenGLThreadContext::IsActive())
		{
			Application::Get().SubmiteToMainThreedQueue(std::bind(&OpenGLVertexArray::SetVertexBufferNew, this, vertexBuffer));
			return;
		}
#else
		RY_EXE_ON_MAIN_THREAD_RESUME_ARGS(OpenGLVertexArray::SetBoxAABB, positionElement);
#endif
		RY_CORE_ASSERT(0u != m_RendererID);

#if RY_OPENGL_VAO_ABSTRACTION_DISABLE
		for (auto& buffer : m_VertexBuffers)
		{
			m_Box.SetBoxAABB(buffer, positionElement);
		}
#else
		for (VertexElements& bufferEllements : m_VertexElements)
		{
			m_Box.SetBoxAABB(bufferEllements.m_Buffer, m_IndexBuffer, positionElement);
		}
#endif
	}

	


	uint32_t OpenGLVertexArray::GetTringleCount() const
	{
		return m_RenderPrimitivCount;
	}

	const char* OpenGLVertexArray::GetPrimitiveChar() const
	{
		switch (m_Primitive)
		{
			case VertexArray::Primitive::Triangle: return {"Traingle"};
			case VertexArray::Primitive::TriangleStrips: return {"TraingleStrips"};
			case VertexArray::Primitive::TriangleFan:		return {"TraingleFan"};
			case VertexArray::Primitive::Line:			return {"Line"};
			case VertexArray::Primitive::LineLoop:		return {"LineLoop"};
			case VertexArray::Primitive::LineStrips:		return {"LineStrips"};
			case VertexArray::Primitive::Points:			return {"Points"};
			default:
				break;
		}
		RY_CORE_ASSERT(false, "Not known Type! OpenGLVertexArray::GetPrimitiveChar()");

		return nullptr;
	}



	void OpenGLVertexArray::OnChildSpecificationChange(OpenGLVertexBuffer* vertexBufferPtr)
	{
		for (const VertexElements& vertexElements : m_VertexElements)
		{
			Shared<VertexBuffer> vertexAttributeBuffer = vertexElements.m_Buffer;
			Shared<OpenGLVertexBuffer> vertexBufferOpenGL = std::static_pointer_cast<OpenGLVertexBuffer>(vertexAttributeBuffer);

			if (vertexBufferOpenGL.get() == vertexBufferPtr)
			{
				Invalidate();
				return;
			}
		}
		RY_CORE_ASSERT(false, "VertexBuffer Not found!");

	}

	void OpenGLVertexArray::OnChildDataChange(OpenGLVertexBuffer* vertexBufferPtr)
	{
		// we are oly interested in specification change, like resizing.
	}

	void OpenGLVertexArray::OnChildDestroy(OpenGLVertexBuffer* vertexBufferPtr)
	{
		RY_CORE_ASSERT("This funktion in this class should never be to able get called!");
	}



	void OpenGLVertexArray::OnChildSpecificationChange(OpenGLIndexBuffer* indexBufferPtr)
	{
		Shared<OpenGLIndexBuffer> indexBufferOpenGL = std::static_pointer_cast<OpenGLIndexBuffer>(m_IndexBuffer);

		if (indexBufferOpenGL.get() == indexBufferPtr)
		{
			Invalidate();
			return;
		}
		RY_CORE_ASSERT(false, "VertexBuffer Not found!");

	}

	void OpenGLVertexArray::OnChildDataChange(OpenGLIndexBuffer* indexBufferPtr)
	{
		Shared<OpenGLIndexBuffer> indexBufferOpenGL = std::static_pointer_cast<OpenGLIndexBuffer>(m_IndexBuffer);

		if (indexBufferOpenGL.get() == indexBufferPtr)
		{
			Invalidate();
			return;
		}
		RY_CORE_ASSERT(false, "VertexBuffer Not found!");

	}

	void OpenGLVertexArray::OnChildDestroy(OpenGLIndexBuffer* vertexBufferPtr)
	{
		RY_CORE_ASSERT(false, "This funktion in this class should never be to able get called!");
	}

	void OpenGLVertexArray::AddVertexBufferToList(const Shared<VertexBuffer>& vb, const BufferLayout& layout)
	{
#if RY_OPENGL_VAO_ABSTRACTION_DISABLE
		m_VertexBuffers.emplace_back(vb);
#endif
		VertexElements& vertexElements = m_VertexElements.emplace_back<VertexElements>(VertexElements{ layout, vb });
		Shared<OpenGLVertexBuffer> openGlBuffer = std::static_pointer_cast<OpenGLVertexBuffer>(vertexElements.m_Buffer);
		openGlBuffer->AddParent(this);
		m_RenderPrimitivCount = Utils::VertexCount(m_VertexElements, m_IndexBuffer, m_Primitive);
		
		Invalidate();
	}

	void OpenGLVertexArray::CreateID()
	{ 
		DestroyID();

		RY_CORE_ASSERT(0u == m_RendererID);
		RY_OPENGL_VERTEX_ARRAY_ID_SCOPE_LOCK();

		glCreateVertexArrays(1, &m_RendererID);
	
	}

	void OpenGLVertexArray::DestroyID()
	{
		if (0u == m_RendererID)
			return;
		RY_OPENGL_VERTEX_ARRAY_ID_SCOPE_LOCK();
		glDeleteVertexArrays(1, &m_RendererID);
		m_RendererID = 0u;
	}

	void OpenGLVertexArray::Invalidate()
	{
		RY_EXE_ON_MAIN_THREAD_RESUME(OpenGLVertexArray::Invalidate);

		if (0u == m_RendererID)
		{
			CreateID();
		}

		uint32_t bindIndex = 0;
		uint32_t elementIndex = 0;
		
		
		for (VertexElements& vertexElements : m_VertexElements)
		{
			BufferLayout& layout = vertexElements.m_UseLayout;
			Shared<VertexBuffer> vab = vertexElements.m_Buffer;

			RY_CORE_ASSERT(nullptr != vab);
			Shared<OpenGLVertexBuffer> vertexBufferOpenGL = std::static_pointer_cast<OpenGLVertexBuffer>(vab);
			
			if (!SetupVertexBuffersToVertexAttributeObject(bindIndex, layout, vertexBufferOpenGL))
			{			
				bindIndex++;
				continue;
			}

			SetupVertexBuffersToLayoutVertexAttributeObject(bindIndex, elementIndex, layout, vertexBufferOpenGL);
			bindIndex++;
		}

		if(nullptr != m_IndexBuffer)
		{
			Shared<OpenGLIndexBuffer> indexBufferOpenGL = std::static_pointer_cast<OpenGLIndexBuffer>(m_IndexBuffer);
			uint32_t indexBufferRenderID = indexBufferOpenGL->GetRenderID();
			glVertexArrayElementBuffer(m_RendererID, indexBufferRenderID);
		}

	}

	uint32_t OpenGLVertexArray::AddFloatBufferElementToVertexAttributeObject(uint32_t& indexElement, const uint32_t bindIndex, const BufferElement& element, uint32_t renderPrimitivCount)
	{
	    //bytesPerCompent
		constexpr GLuint bytesPerComponent = sizeof(float);
		constexpr GLint maxCompontsCount = 4;
		const GLenum glType = Utils::ShaderDaterTyToOpenGLBaseType(element.m_Type);
		const GLint elementCount = element.GetCompontsCount() + renderPrimitivCount;
		const GLboolean normalize = element.m_Normalized ? GL_TRUE : GL_FALSE;
		const GLuint elementReserveComponentsBytes = renderPrimitivCount * bytesPerComponent;
		const GLuint relativeOffset = element.offset - elementReserveComponentsBytes;
		const GLuint expectedOffsetPos = element.m_Size + element.offset;

		GLint usedElementCount = 0;
		GLint notSetElementCount = elementCount;

		GLuint currentRelativeElementOffset = relativeOffset;
		uint32_t indexElementCount = 0u;
		GLint unUsedComponentCount = 0;
#if 1
		while (0 < notSetElementCount)
		{
			const GLint setElementCount = maxCompontsCount < notSetElementCount ? maxCompontsCount : notSetElementCount;
			const GLuint offsetBytesCount = setElementCount * bytesPerComponent;

			glEnableVertexArrayAttrib(m_RendererID, indexElement);
			glVertexArrayAttribFormat(m_RendererID, indexElement, setElementCount, glType, normalize, currentRelativeElementOffset);
			glVertexArrayAttribBinding(m_RendererID, indexElement, bindIndex);

			notSetElementCount -= setElementCount;
			usedElementCount += setElementCount;
			currentRelativeElementOffset += offsetBytesCount;
			indexElementCount++;

			const GLint elementCountUseAndUnusedAdded = notSetElementCount + usedElementCount;
			unUsedComponentCount = maxCompontsCount - setElementCount;
			RY_CORE_ASSERT(elementCountUseAndUnusedAdded == elementCount);
			indexElement++;
		}
		currentRelativeElementOffset += elementReserveComponentsBytes;

		RY_CORE_ASSERT(currentRelativeElementOffset == expectedOffsetPos);
		RY_CORE_ASSERT(0 == notSetElementCount);
		RY_CORE_ASSERT(usedElementCount == elementCount);
		RY_CORE_ASSERT(0u != indexElementCount);
#else
		glEnableVertexArrayAttrib(m_RendererID, indexElement);
		glVertexArrayAttribFormat(m_RendererID, indexElement, elementCount, glType, normalize, relativeOffset);
		glVertexArrayAttribBinding(m_RendererID, indexElement, bindIndex);
		indexElement++;
#endif

		return unUsedComponentCount;


	}

	uint32_t OpenGLVertexArray::AddIntBufferElementToVertexAttributeObject(uint32_t& indexElement, const uint32_t bindIndex, const BufferElement& element, const uint32_t elementReservedComponents)
	{
		constexpr GLuint bytesPerComponent = sizeof(int);
		constexpr GLint maxComponentsCount = 4;
		const GLenum glType = Utils::ShaderDaterTyToOpenGLBaseType(element.m_Type);
		const GLint bufferElementCount = element.GetCompontsCount() + ((maxComponentsCount - elementReservedComponents) % maxComponentsCount);
		const GLboolean normalize = element.m_Normalized ? GL_TRUE : GL_FALSE;
		const GLuint elementReserveComponentBytes = ((maxComponentsCount - elementReservedComponents) % maxComponentsCount ) * bytesPerComponent;
		const GLuint relativeOffset = element.offset - elementReserveComponentBytes;
		const GLuint expectedOffsetPos = element.m_Size + element.offset;

		GLint usedElementCount = 0;
		GLint notSetElementCount = bufferElementCount;

		GLuint currentRelativeElementOffset = relativeOffset;
		uint32_t indexElementCount = 0u;
		GLint unUsedComponentCount = 0;
#if 1
		while (0 < notSetElementCount)
		{
			const GLint setElementCount = maxComponentsCount < notSetElementCount ? maxComponentsCount : notSetElementCount;
			const GLuint offsetBytesCount = setElementCount * bytesPerComponent;
			glEnableVertexArrayAttrib(m_RendererID, indexElement);
			glVertexArrayAttribIFormat(m_RendererID, indexElement, setElementCount, glType, currentRelativeElementOffset);
			glVertexArrayAttribBinding(m_RendererID, indexElement, bindIndex);

			notSetElementCount -= setElementCount;
			usedElementCount += setElementCount;
			currentRelativeElementOffset += offsetBytesCount;
			indexElementCount++;

			const GLint elementCount = notSetElementCount + usedElementCount;
			unUsedComponentCount = maxComponentsCount - setElementCount;

			RY_CORE_ASSERT(elementCount == bufferElementCount);
			indexElement++;

		}
		RY_CORE_ASSERT(currentRelativeElementOffset == expectedOffsetPos);
		RY_CORE_ASSERT(0 == notSetElementCount);
		RY_CORE_ASSERT(usedElementCount == bufferElementCount);
		RY_CORE_ASSERT(0u != indexElementCount);
#else
		glEnableVertexArrayAttrib(m_RendererID, indexElement);
		glVertexArrayAttribIFormat(m_RendererID, indexElement, bufferElementCount, glType, relativeOffset);
		glVertexArrayAttribBinding(m_RendererID, indexElement, bindIndex);
		indexElement++;
#endif
		return unUsedComponentCount;
	}

	uint32_t OpenGLVertexArray::AddUintBufferElementToVertexAttributeObject(uint32_t& indexElement, const uint32_t bindIndex, const BufferElement& element, uint32_t renderPrimitivCount)
	{
		constexpr GLuint bytesPerComponent = sizeof(uint32_t);
		constexpr GLint maxComponentsCount = 4;
		const GLenum glType = Utils::ShaderDaterTyToOpenGLBaseType(element.m_Type);
		const GLint bufferElementCount = element.GetCompontsCount();
		const GLboolean normalize = element.m_Normalized ? GL_TRUE : GL_FALSE;
		const GLuint elementReservedComponentsBytes = renderPrimitivCount * bytesPerComponent;
		const GLuint relativeOffset = element.offset - elementReservedComponentsBytes;

		const GLuint expectedOffsetPos = element.m_Size + element.offset;

		GLint usedElementCount = 0;
		GLint notSetElementCount = bufferElementCount;

		GLuint currentRelativeElementOffset = relativeOffset;
		uint32_t indexElementCount = 0u;
		GLint unUsedComponentCount = 0;
#if 1

		while (0 < notSetElementCount)
		{
			const GLint setElementCount = maxComponentsCount < notSetElementCount ? maxComponentsCount : notSetElementCount;
			const GLuint offsetBytesCount = setElementCount * bytesPerComponent;
			

			glEnableVertexArrayAttrib(m_RendererID, indexElement);
			glVertexArrayAttribLFormat(m_RendererID, indexElement, setElementCount, glType, currentRelativeElementOffset);
			glVertexArrayAttribBinding(m_RendererID, indexElement, bindIndex);

			notSetElementCount -= setElementCount;
			usedElementCount += setElementCount;
			currentRelativeElementOffset += offsetBytesCount;
			indexElementCount++;

			const GLint elementCount = notSetElementCount + usedElementCount;
			unUsedComponentCount = maxComponentsCount - setElementCount;

			RY_CORE_ASSERT(elementCount == bufferElementCount);
			indexElement++;
		}
		currentRelativeElementOffset += elementReservedComponentsBytes;

		RY_CORE_ASSERT(currentRelativeElementOffset == expectedOffsetPos);
		RY_CORE_ASSERT(0 == notSetElementCount);
		RY_CORE_ASSERT(usedElementCount == bufferElementCount);
		RY_CORE_ASSERT(0u != indexElementCount);
#else
		glEnableVertexArrayAttrib(m_RendererID, indexElemment);
		glVertexArrayAttribLFormat(m_RendererID, indexElemment, bufferElementCount, glType, relativeOffset);
		glVertexArrayAttribBinding(m_RendererID, indexElemment, bindIndex);
		indexElemment++;
#endif

		return unUsedComponentCount;


	}


	bool OpenGLVertexArray::IsLayoutEqual(const BufferLayout& layout, const Shared<OpenGLVertexBuffer>& vertexBufferOpenGL)
	{
		const BufferLayout& layoutVertexBuffer = vertexBufferOpenGL->GetLayout();
		const bool result = layoutVertexBuffer == layout;
		return result;
	}

	bool OpenGLVertexArray::SetupVertexBuffersToVertexAttributeObject(const uint32_t bindIndex, const BufferLayout& layout, const Shared<OpenGLVertexBuffer>& vertexBufferOpenGL)
	{
		const uint32_t vertexBufferRenderID = vertexBufferOpenGL->GetRenderID();

		if (vertexBufferRenderID == 0)
		{
			RY_CORE_ASSERT(false, "not valid RenderID");
			return false;
		}
		const uint32_t strideSize = layout.GetStride();
		const uint32_t offestPtr = 0;
		glVertexArrayVertexBuffer(m_RendererID, bindIndex, vertexBufferRenderID, offestPtr, strideSize);
		return true;
	}

	void OpenGLVertexArray::SetupVertexBuffersToLayoutVertexAttributeObject(const uint32_t bindIndex, uint32_t& offsetElement, const BufferLayout& layout, const Shared<OpenGLVertexBuffer>& vertexBufferOpenGL)
	{
		const uint32_t divisor = layout.GetInstastancIncreas();
		uint32_t unUsedElementsPlaces = 0u;
		ShaderDataType lastShaderDataType = ShaderDataType::None;
		const bool compress = layout.AutoCompress();
		for (const BufferElement& elements : layout)
		{
			if (!elements.m_Active)
			{
				offsetElement++;
				continue;
			}

			if (compress && 0u != unUsedElementsPlaces
				&& Utils::ShaderDaterTypeSameType(elements.m_Type, lastShaderDataType)
				&& elements.GetCompontsCount() <= unUsedElementsPlaces)
			{
				offsetElement--;
			}
			else
			{
				unUsedElementsPlaces = 0;
			}

			switch (elements.m_Type)
			{
			case ShaderDataType::Float:
			case ShaderDataType::Float2:
			case ShaderDataType::Float3:
			case ShaderDataType::Float4:
			case ShaderDataType::Float3x3:
			case ShaderDataType::Float4x4:
				unUsedElementsPlaces = AddFloatBufferElementToVertexAttributeObject(offsetElement, bindIndex, elements, unUsedElementsPlaces);
				break;
			case ShaderDataType::Int:
			case ShaderDataType::Int2:
			case ShaderDataType::Int3:
			case ShaderDataType::Int4:
			case ShaderDataType::Int3x3:
			case ShaderDataType::Int4x4:
				unUsedElementsPlaces = AddIntBufferElementToVertexAttributeObject(offsetElement, bindIndex, elements, unUsedElementsPlaces);
				break;
			case ShaderDataType::Uint:
			case ShaderDataType::Uint2:
			case ShaderDataType::Uint3:
			case ShaderDataType::Uint4:
			case ShaderDataType::Uint3x3:
			case ShaderDataType::Uint4x4:
				unUsedElementsPlaces = AddUintBufferElementToVertexAttributeObject(offsetElement, bindIndex, elements, unUsedElementsPlaces);
				break;
			default:
				RY_CORE_ASSERT(false);
				break;
			}
			lastShaderDataType = elements.m_Type;
		}
		glVertexArrayBindingDivisor(m_RendererID, bindIndex, divisor);
	}
}