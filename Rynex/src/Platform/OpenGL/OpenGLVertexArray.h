#pragma once
#include <Rynex/Renderer/API/VertexArray.h>
#include <Platform/OpenGL/OpenGLPrototypes.h>


namespace Rynex{

	class OpenGLVertexArray : public VertexArray
	{
	public:
		OpenGLVertexArray();
		virtual ~OpenGLVertexArray();

		virtual void Bind() const override;
		virtual void UnBind() const override;

		virtual void SetPrimitive(Primitive primitive) override;
		virtual Primitive GetPrimitive() override;
		virtual void ClearVertexBuffers() override;
		virtual void AddVertexBuffer(const Shared<VertexBuffer>& vertexBuffer) override;
		virtual void AddVertexBuffer(const Shared<VertexBuffer>& vertexBuffer, const BufferLayout& layout)override;
		virtual void SetIndexBuffer(const Shared<IndexBuffer>& indexBuffer) override;
		virtual void SetVertexBufferNew(const Shared<VertexBuffer>& vertexBuffer) override;
		virtual uint32_t GetVertexBuffersCount()const override;
		virtual const Shared<IndexBuffer>& GetIndexBuffer() const override;
		
		virtual uint32_t GetRenderID() const override { return m_RendererID; }
		virtual void SetBoxAABB(BufferElement positionElement) override;
		virtual const BoundingVolume GetBoxAABB() const override { return m_Box; }
#if RY_OPENGL_VAO_ABSTRACTION_DISABLE
		virtual const std::vector<Shared<VertexBuffer>>& GetVertexBuffers() const override { return m_VertexBuffers; }
#else
		virtual const std::vector<VertexArray::VertexElements>& GetVertexBuffers() const override { return m_VertexElements; }
#endif
		

		virtual uint32_t GetTringleCount() const override;
		virtual const char* GetPrimitiveChar() const override;
		// void RegenerateOpenGLVertexBuffer(OpenGLVertexBuffer* bufferPtr);
		// void RegenerateOpenGLIndexBuffer(OpenGLIndexBuffer* bufferPtr);
		uint32_t GetPrimitiveOpenGLMode() const { return m_PrimitiveGL; }

		void OnChildSpecificationChange(OpenGLVertexBuffer* vertexBufferPtr);
		void OnChildDataChange(OpenGLVertexBuffer* vertexBufferPtr);
		void OnChildDestroy(OpenGLVertexBuffer* vertexBufferPtr);

		void OnChildSpecificationChange(OpenGLIndexBuffer* vertexBufferPtr);
		void OnChildDataChange(OpenGLIndexBuffer* vertexBufferPtr);
		void OnChildDestroy(OpenGLIndexBuffer* vertexBufferPtr);

	private:
		void AddVertexBufferToList(const Shared<VertexBuffer>& vb, const BufferLayout& layout);
		void CreateID();
		void DestroyID();
		void Invalidate();

		static bool IsLayoutEqual(const BufferLayout& layout, const Shared<OpenGLVertexBuffer>& vertexBufferOpenGL);
		bool SetupVertexBuffersToVertexAttributeObject(uint32_t bindIndex, const BufferLayout& layout, const Shared<OpenGLVertexBuffer>& vertexBufferOpenGL);
		void SetupVertexBuffersToLayoutVertexAttributeObject(uint32_t bindIndex, uint32_t& offsetElement, const BufferLayout& layout, const Shared<OpenGLVertexBuffer>& vertexBufferOpenGL);
		uint32_t AddFloatBufferElementToVertexAttributeObject(uint32_t& indexElement, uint32_t bindIndex, const BufferElement& element, uint32_t renderPrimitivCount);
		uint32_t AddIntBufferElementToVertexAttributeObject(uint32_t& indexElement, uint32_t bindIndex, const BufferElement& element, uint32_t renderPrimitivCount);
		uint32_t AddUintBufferElementToVertexAttributeObject(uint32_t& indexElement, uint32_t bindIndex, const BufferElement& element, uint32_t renderPrimitivCount);


	private:
		uint32_t m_RendererID = 0;
#if RY_OPENGL_VAO_ABSTRACTION_DISABLE
		std::vector<Shared<VertexBuffer>> m_VertexBuffers;
#endif
		std::vector<VertexElements> m_VertexElements;
		
		Shared<IndexBuffer> m_IndexBuffer;
		Primitive m_Primitive = Primitive::None;
		BoundingVolume m_Box;
		uint32_t m_RenderPrimitivCount = 0;
		uint32_t m_PrimitiveGL = 0;
		static uint32_t s_LastBindVAO;
	};

}

