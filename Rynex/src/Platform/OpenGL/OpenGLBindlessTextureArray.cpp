#include <rypch.h>
#include "OpenGLBindlessTextureArray.h"

#include <Platform/OpenGL/OpenGLBase.h>
#include <Platform/OpenGL/OpenGLTexture.h>

namespace Rynex {

#pragma region OpenGLBindlesTextureArray

	OpenGLBindlessTextureArray::OpenGLBindlessTextureArray()
		: m_TexturesMap()
		, m_Buffer(s_Target, nullptr, 0u, s_BufferFlag)
		, m_Count(0u)
		, m_ByteSize(0u)
		, m_LastBindSlot(-1)
	{
		InvalidData();
	}

	OpenGLBindlessTextureArray::OpenGLBindlessTextureArray(const uint32_t initCount)
		: m_TexturesMap()
		, m_Buffer(s_Target, nullptr, initCount * sizeof(uint64_t), s_BufferFlag)
		, m_Count(initCount)
		, m_ByteSize(initCount * sizeof(uint64_t))
		, m_LastBindSlot(-1)
	{
		InvalidData();
	}

	OpenGLBindlessTextureArray::OpenGLBindlessTextureArray(std::vector<Shared<Texture>>&& textureVecMove)
		: m_Buffer(s_Target, nullptr, textureVecMove.size() * sizeof(uint64_t), s_BufferFlag)
		, m_Count(textureVecMove.size())
		, m_ByteSize(textureVecMove.size() * sizeof(uint64_t))
		, m_LastBindSlot(-1)
	{
		const std::vector<Shared<Texture>> textureVec = std::move(textureVecMove);
		for (const Shared<Texture>& texture : textureVec)
		{
			SubmitTextureVectorData(texture);
		}
		InvalidData();
	}

	OpenGLBindlessTextureArray::~OpenGLBindlessTextureArray()
	{
		RY_CORE_ASSERT(OpenGLThreadContext::IsActive());

		DestroyID();
	}

    void OpenGLBindlessTextureArray::SetBufferFlag(const BufferFlagGPU flag)
    {
	    m_Buffer.SetBufferFlag(s_Target, flag);
    }

    void OpenGLBindlessTextureArray::SetBufferFlag(BufferType bufferType, const BufferFlagGPU flag)
    {
	    SetBufferFlag(flag);
    }

    bool OpenGLBindlessTextureArray::IsTransferred()
	{
		return m_Buffer.IsTransferred();
	}

	void OpenGLBindlessTextureArray::Bind(uint32_t slot)
	{		
		ActivateBindlessTextures();
		m_Buffer.BindSlot(s_Target, slot);
	}

	void OpenGLBindlessTextureArray::UnBind(uint32_t slot)
	{
		DeactivateBindlessTextures();
		m_Buffer.UnBindSlot(s_Target, slot);
	}

	void OpenGLBindlessTextureArray::ActivateTextures()
	{
		ActivateBindlessTexturesSafe();
	}

	void OpenGLBindlessTextureArray::DeactivateTextures()
	{
		DeactivateBindlessTexturesSafe();
	}

	

	int OpenGLBindlessTextureArray::AddTextures(const Shared<Texture>& texture)
	{
		int index = AddTextureVectorData(texture);
		return index;
	}

	int OpenGLBindlessTextureArray::SubmitTextures(const Shared<Texture>& texture)
	{
		int index = SubmitTextureVectorData(texture);

		return index;
	}

	void OpenGLBindlessTextureArray::FlushTextures()
	{
		LoadBindlessHandles();
	}

	void OpenGLBindlessTextureArray::ClearTextures()
	{
		m_TexturesMap.Clear();
		RY_CORE_WARN("Posible Crash! of OpengGL becouse Buffer wite size of zero!");
		m_Buffer.ResizeData(s_Target, nullptr, 0u, s_BufferFlag);
	}

	void OpenGLBindlessTextureArray::EraseTexture(const Shared<Texture>& texture)
	{
		if (m_TexturesMap.HasObject(texture))
		{
			Shared<OpenGLTextureStorageModern> textureShared = std::static_pointer_cast<OpenGLTextureStorageModern, Texture>(texture);
			textureShared->RemoveParent(this);
			m_TexturesMap.EraseFromObject(texture);

			LoadBindlessHandles();
		}
	}

	void OpenGLBindlessTextureArray::SwapTexture(const Shared<Texture>& srcTexture, const Shared<Texture>& dstTexture)
	{
		Shared<OpenGLTextureStorageModern> srcTextureShared = std::static_pointer_cast<OpenGLTextureStorageModern, Texture>(srcTexture);
		srcTextureShared->RemoveParent(this);

		m_TexturesMap.ChangeKeyObject(srcTexture, dstTexture);

		Shared<OpenGLTextureStorageModern> dstTextureShared = std::static_pointer_cast<OpenGLTextureStorageModern, Texture>(dstTexture);
		dstTextureShared->AddParent(this);
	}

	int OpenGLBindlessTextureArray::GetStoredTextureIndex(const Shared<Texture>& texture) const
	{
		int index = -1;

		if(m_TexturesMap.HasObject(texture))
			index = m_TexturesMap.GetObjectIndex(texture);

		return index;
	}

	bool OpenGLBindlessTextureArray::HasTextureStored(const Shared<Texture>& texture) const
	{
		Texture* texSearchPtr = texture.get();
		for (const Shared<Texture>& tex : m_TexturesMap)
		{
			Texture* texElementPtr = tex.get();

			if(texElementPtr == texSearchPtr)
				return true;
		}
		return false;
	}

	bool OpenGLBindlessTextureArray::HasTextureStoredOn(const Shared<Texture>& texture, const int slot) const
	{
		if (m_TexturesMap.Size() <= slot)
			return false;


		const Texture* textureSearchPtr = texture.get();
		
		const Shared<Texture>& textureElementShared = m_TexturesMap.GetDataFromIndex(slot);
		const Texture* textureElementPtr = textureElementShared.get();

		return textureSearchPtr == textureElementPtr;
	}

	const Shared<Texture>& OpenGLBindlessTextureArray::GetTexture(const int slot) const
	{
		const Shared<Texture>& textureElement = m_TexturesMap.GetDataFromIndex(slot);
		return textureElement;
	}



	uint32_t OpenGLBindlessTextureArray::GetTextureDataByteSize() const
	{
		uint32_t byteSize = 0u;
		for (const Shared<Texture>& tex : m_TexturesMap)
		{
			byteSize += tex->GetCurrentRenderDataSize();
		}
		return byteSize;
	}
	void OpenGLBindlessTextureArray::CreateID()
	{
		
	}


	void OpenGLBindlessTextureArray::DestroyID()
	{
		DeactivateBindlessTexturesSafe();

		m_TexturesMap.Clear();
	}

	void OpenGLBindlessTextureArray::InvalidData()
	{
		RY_EXE_ON_MAIN_THREAD_RESUME(OpenGLBindlessTextureArray::InvalidData);

		LoadBindlessHandles();
	}

	int64_t OpenGLBindlessTextureArray::GetKey(const Shared<Texture>& texture) const
	{
		Texture* ptrTexture = texture.get();
		const int64_t key = reinterpret_cast<int64_t>(ptrTexture);
		return key;
	}

	int64_t OpenGLBindlessTextureArray::GetKey(OpenGLTextureStorageModern* ptrTexture) const
	{
		const int64_t key = reinterpret_cast<int64_t>(ptrTexture);
		return key;
	}

	int OpenGLBindlessTextureArray::AddTextureVectorData(const Shared<Texture>& texture)
	{
		if(m_TexturesMap.HasObject(texture))
		    return m_TexturesMap.GetObjectIndex(texture);

		const int index = m_TexturesMap.AddObjectIndex( texture);
		const Shared<OpenGLTextureStorageModern> textureShared = std::static_pointer_cast<OpenGLTextureStorageModern, Texture>(texture);
		textureShared->AddParent(this);
		LoadBindlessHandles();
		return index;

	}

	int OpenGLBindlessTextureArray::SubmitTextureVectorData(const Shared<Texture>& texture)
	{
		if (m_TexturesMap.HasObject(texture))
		{
			const int index = m_TexturesMap.GetObjectIndex(texture);
			return index;
		}

		const int index = m_TexturesMap.AddObjectIndex(texture);

		const Shared<OpenGLTextureStorageModern> textureShared = std::static_pointer_cast<OpenGLTextureStorageModern, Texture>(texture);
		textureShared->AddParent(this);

		return index;
	}



	void OpenGLBindlessTextureArray::ActivateBindlessTextures()
	{
		for (Shared<Texture>& texture : m_TexturesMap)
		{
			texture->BindlessTexture();
		}
	}

	void OpenGLBindlessTextureArray::ActivateBindlessTexturesSafe()
	{
		for (Shared<Texture>& texture : m_TexturesMap)
		{
			if (!texture->IsBindLessTexActiv())
				texture->BindlessTexture();
		}
	}

	void OpenGLBindlessTextureArray::DeactivateBindlessTextures()
	{
		for (Shared<Texture>& texture : m_TexturesMap)
		{
			texture->UnBindlessTexture();
		}
	}

	void OpenGLBindlessTextureArray::DeactivateBindlessTexturesSafe()
	{
		for (Shared<Texture>& texture : m_TexturesMap)
		{
			if (texture->IsBindLessTexActiv())
				texture->UnBindlessTexture();
		}
	}

	void OpenGLBindlessTextureArray::LoadBindlessHandles()
	{
		const uint32_t countTextures = m_TexturesMap.Size();
		const uint32_t oldCount = m_Count;
		

		m_Count = m_TexturesMap.Size();
		m_ByteSize = m_Count * sizeof(uint64_t);
		
		std::vector<uint64_t> bindlessTextureHandleVec;
		bindlessTextureHandleVec.reserve(m_Count);

		for (const Shared<Texture>& texture : m_TexturesMap)
		{
			uint64_t bindlessTexHandle = texture->GetBindlessHandle();
			bindlessTextureHandleVec.emplace_back(bindlessTexHandle);
		}
		const uint8_t* bindlessTexHandlesDataPtr = reinterpret_cast<const uint8_t*>(bindlessTextureHandleVec.data());
		if (oldCount == countTextures)
			m_Buffer.SetData(s_Target, bindlessTexHandlesDataPtr, 0, m_ByteSize);
		else
			m_Buffer.ResizeData(s_Target, bindlessTexHandlesDataPtr, m_ByteSize, s_BufferFlag);
		

	}

	void OpenGLBindlessTextureArray::OnChildSpecificationChange(OpenGLTextureStorageModern* ptrTexture)
	{
		const int64_t key = GetKey(ptrTexture);
		if (!m_TexturesMap.HasKey(key))
		    return;
		const uint32_t index = m_TexturesMap.GetIndex(key);
		const uint32_t offsetBytes = index * sizeof(uint64_t);
        constexpr uint32_t sizeBytes = sizeof(uint64_t);

		const uint64_t bindlessTexHandle = ptrTexture->GetBindlessHandle();
		const uint64_t* bindlessTexHandlesDataPtr = &bindlessTexHandle;

		const uint8_t* bindlessTexHandlesByteDataPtr = reinterpret_cast<const uint8_t*>(bindlessTexHandlesDataPtr);

		m_Buffer.SetData(s_Target, bindlessTexHandlesByteDataPtr, offsetBytes, sizeBytes);

	}

	void OpenGLBindlessTextureArray::OnChildDataChange(OpenGLTextureStorageModern* ptrTexture)
	{
		// don't care
	}

	

	void OpenGLBindlessTextureArray::OnChildDestroy(OpenGLTextureStorageModern* ptrTexture)
	{
		const int64_t key = GetKey(ptrTexture);
		if (m_TexturesMap.HasKey(key))
		{
			m_TexturesMap.EraseFromKey(key);
			LoadBindlessHandles();
		}

	}

#pragma endregion
	


	

}