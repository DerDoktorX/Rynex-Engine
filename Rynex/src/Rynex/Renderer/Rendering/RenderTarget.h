#pragma once


#include <Rynex/Renderer/Rendering/ShaderComputeList.h>
#include <Rynex/Core/BufferData.h>






namespace Rynex {
    class RenderPassCollectionScope;
    class PiplineSharedBaseVec;
	class PiplineRenderBase;


	class RenderTarget
	{
	public:
		RenderTarget();
        explicit RenderTarget(const Shared<Framebuffer>& framebuffer);
		~RenderTarget();

        static Shared<RenderTarget> Copy(const Shared<RenderTarget>& renderTarget);

		void BindFramebuffer()const;
		void UnbindFramebuffer()const;


		void ResizeView(const glm::ivec4& renderViewSize);
		void ResizeView(const glm::vec4& renderViewSize);
		void ResizeView(float xOffset, float yOffset, float withe, float height);
		void ResizeView(const glm::vec2& offset, const glm::vec2& size);

		void ClearFramebuffer() { m_Framebuffer = nullptr; m_ClearColorFuncVec.clear(); };


		void SetFramebuffer(const Shared<Framebuffer>& framebuffer);
		void SetClearColorAttachment(uint32_t index, glm::vec4 clearColor);
		void SetClearColorAttachment(uint32_t index, glm::ivec4 clearColor);
		void SetClearColorAttachment(uint32_t index, int clearColor);

		const Shared<Framebuffer>& GetFramebuffer() const { return m_Framebuffer; }
		const glm::ivec4& GetRenderViewSize() const { return m_RenderViewSize; }

		void ClearFramebufferImageList();
		void ClearFramebufferDepth();

	private:
		static bool IsDataTypeValidToAttachment(const FramebufferTextureSpecification& frameTexSpec, const int& value);
		static bool IsDataTypeValidToAttachment(const FramebufferTextureSpecification& frameTexSpec, const glm::vec4& value);
	// friend -----------------------------------------------------------------------------------------------------------------
		Shared<Framebuffer> m_Framebuffer;
		std::vector<std::function<void(const Shared<Framebuffer>&, uint32_t)>> m_ClearColorFuncVec;
		glm::ivec4 m_RenderViewSize;	// Size(x,y) / Offset(z,w)
	};
}



