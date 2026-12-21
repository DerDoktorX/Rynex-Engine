#pragma once
#include <Rynex/Renderer/API/Framebuffer.h>

namespace Rynex {

	class OpenGLTextureStorageModern;
	class OpenGLLinkedTextureArray;

	class Texture;
	class LinkedTextureArray;


	class OpenGLFramebuffer : public Framebuffer
	{
	public:
        explicit OpenGLFramebuffer(const FramebufferSpecification& spec);

		~OpenGLFramebuffer();

		virtual void ClearAttachmentNull(uint32_t index) override;
		virtual void ClearAttachment(uint32_t index, int value) override;
		virtual void ClearAttachment(uint32_t index, const glm::ivec4& value) override;
		virtual void ClearAttachment(uint32_t index, const glm::uvec4& value) override;
		virtual void ClearAttachment(uint32_t index, const glm::vec3& value) override;
		virtual void ClearAttachment(const uint32_t index, const glm::vec4& value) override;

		virtual bool SetTextureForDepthAttachment(const Shared<Texture>& texture) override;
		virtual bool SetTextureForColorAttachment(const Shared<Texture>& texture, uint32_t attachmentIndex) override;


		virtual void ClearDeathAttachment(float value) override;

		virtual const FramebufferSpecification& GetFramebufferSpecification() const override;
		virtual uint32_t GetColorAttachmentRendererID(uint32_t index = 0) const override;
		virtual uint32_t GetDeathAttachmentRendererID() const override;

		virtual Shared<Texture> GetAttachmentTexture(uint32_t index = 0)const override;

		virtual const std::vector<Shared<Texture>>& GetAttachmentsTextures() const override;
		virtual const uint32_t GetAttachmentTexturesSize() const override;

		virtual Shared<Texture> GetDepthTexture() const override;

		virtual void Resize2D(uint32_t width, uint32_t height) override;
		virtual int ReadPixel(uint32_t index, int x, int y) override;
		virtual const glm::uvec3& GetFramebufferSize() override;

		virtual void Bind(float width = 0.0f, float height = 0.0f, float x = 0.0f, float y = 0.0f) override;
		virtual void UnBind() override;

		virtual void BindColorAttachment(uint32_t index = 0, uint32_t slot = 0) const override;
		virtual void BindDeathAttachment(uint32_t slot = 0) const override;

		virtual void BindColorAttachmentImage(Access acces, uint32_t index = 0, uint32_t slot = 0) const override;
		virtual void BindDeathAttachmentImage(Access acces, uint32_t slot = 0) const override;

		uint32_t GetRenderID() const { return m_RendererID; }

		void OnChildeSpecifcationChange(OpenGLTextureStorageModern* ptrTex);
		void OnChildeDataChange(OpenGLTextureStorageModern* ptrTex);
		void OnChildeDestroy(OpenGLTextureStorageModern* ptrTex);

		void AddTextureParentToTextures();
	private:
		Shared<OpenGLTextureStorageModern> GetAttechmentTextureFromIndex(uint32_t index) const;
		void CreateID();
		void DestroyID();


		void Invalidate();
		void CreateAttachmentTexture(const Shared<OpenGLTextureStorageModern>& texture, uint32_t slot);

		void ConecetTextureToFramffbuffer(const Shared<OpenGLTextureStorageModern>& texture, uint32_t slot);


		void SetFrameBufferStates(uint32_t countColorTex);


		uint32_t SetColorAttachments(const std::vector<Shared<Texture>>& colorAttachments, uint32_t openglTexTarget = 0u);

		uint32_t SetupTextures();
		void OnFramebufferDataChangeAction();
		void OnFramebufferDataChangeAction(uint32_t index);
		void OnFramebufferDataChangeAction(Shared<Texture>& texture);
		void OnFramebufferDataChangeAction(Shared<OpenGLTextureStorageModern>& texture);

	// private member variables -----------------------------------------------------------------------------------------------
		std::vector<Shared<Texture>> m_ColorAttachmentsTex;
		Shared<Texture> m_DepthAttachment = nullptr;
		FramebufferSpecification m_Specification;

		uint32_t m_RendererID = 0;
		glm::uvec3 m_Size;

		
	};
}

