#pragma once
#include <Rynex/Renderer/API/BindlessTextureArray.h>
#include <Platform/OpenGL/OpenGLShaderStorageBuffer.h>

namespace Rynex {	
	class OpenGLTextureStorageModern;

	class OpenGLBindlessTextureArray : public BindlessTextureArray
	{
	public:
		OpenGLBindlessTextureArray();
        OpenGLBindlessTextureArray(uint32_t initCount);
        explicit OpenGLBindlessTextureArray(std::vector<Shared<Texture>>&& tex);
		
		
		~OpenGLBindlessTextureArray();

	    virtual void SetBufferFlag(BufferFlagGPU flag) override;
	    virtual void SetBufferFlag(BufferType bufferType, BufferFlagGPU flag) override;
		virtual bool IsTransferred() override;
		virtual void Bind(uint32_t slot = 0) override;
		virtual void UnBind(uint32_t slot) override;
		virtual void ActivateTextures() override;
		virtual void DeactivateTextures() override;

		virtual int AddTextures(const Shared<Texture>& texture) override;
		virtual int SubmitTextures(const Shared<Texture>& texture) override;
		virtual void FlushTextures() override;

		virtual void ClearTextures() override;

		virtual void EraseTexture(const Shared<Texture>& texture) override;
		virtual void SwapTexture(const Shared<Texture>& fromtexture, const Shared<Texture>& toTexture) override;
		virtual const MapVectorRef<Texture>& GetTextures() const override { return m_TexturesMap; }


		virtual uint32_t GetTexturesCount() const override { return m_Count; }

		virtual int GetStoredTextureIndex(const Shared<Texture>& texture)const override;
		virtual bool HasTextureStored(const Shared<Texture>& texture) const override;
		virtual bool HasTextureStoredOn(const Shared<Texture>& texture, int slot) const override;
		virtual const Shared<Texture>& GetTexture(int slot)const override;


		virtual void SetData(const void* data, uint32_t byteSize) override { RY_CORE_ASSERT(false, "Storage Buffer Not Implemted OpenGLBindlesTextureArray"); }
		virtual void SetData(const void* data, uint32_t offset, uint32_t byteSize) override { RY_CORE_ASSERT(false, "Storage Buffer Not Implemted OpenGLBindlesTextureArray"); }

		virtual void ResizeBuffer(uint32_t byteSize) override { RY_CORE_ASSERT(false, "Storage Buffer Not Implemted OpenGLBindlesTextureArray"); }
		virtual void ResizeBuffer(const void* data, uint32_t byteSize) override { RY_CORE_ASSERT(false, "Storage Buffer Not Implemted OpenGLBindlesTextureArray"); }
	
		virtual uint32_t GetByteSize() const override { return m_ByteSize; }
		virtual uint32_t GetTextureDataByteSize()const override;

		void OnChildeSpecifcationChange(OpenGLTextureStorageModern* ptrTex);
		void OnChildeDataChange(OpenGLTextureStorageModern* ptrTex);
		void OnChildeDestroy(OpenGLTextureStorageModern* ptrTex);

	private:
		void CreateID();
		void DestroyID();

		void InvalideData();
		int64_t GetKey(const Shared<Texture>& texture)const;
		int64_t GetKey(OpenGLTextureStorageModern* texture) const;

		int AddTextureVectorData(const Shared<Texture>& texture);
		int SubmiteTextureVectorData(const Shared<Texture>& texture);

		void AktivateBindlesTextures();
		void AktivateBindlesTexturesSafe();

		void DeactivateBindlesTextures();
		void DeactivateBindlesTexturesSafe();
		void LoadeBindlesHandles();

	private:
		static constexpr const uint32_t s_BufferFlag = GL_DYNAMIC_STORAGE_BIT;
		static constexpr const uint32_t s_Target = GL_SHADER_STORAGE_BUFFER;
	private:
		MapVectorRef<Texture> m_TexturesMap;
		OpenGLShaderStorageBuffer m_Buffer;

		uint32_t m_Count = 0u;
		uint32_t m_ByteSize = 0u;
		int m_LastBindeSlot = -1;
	private:
		friend OpenGLTextureStorageModern;


	};
}
