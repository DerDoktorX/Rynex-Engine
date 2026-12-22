#pragma once
#include <Rynex/Renderer/API/Buffer.h>
#include <Rynex/Renderer/API/Texture.h>
#include <Rynex/Core/MapVector.h>

namespace Rynex {

	class RYNEX_API BindlessTextureArray : public StorageBuffer
	{
	public:
		virtual ~BindlessTextureArray() {}
		

		virtual void Bind(uint32_t slot = 0) = 0;
		virtual void UnBind(uint32_t slot) = 0;
		virtual void ActivateTextures() = 0;
		virtual void DeactivateTextures() = 0;

		virtual void ClearTextures() = 0;

		// Add Texture to the buffer and Create or Uploade the buffer to GPU Memory
		// return stored index from ssbo
		virtual int AddTextures(const Shared<Texture>& texture) = 0;

		// Submit Texture to the Texture Array and dont Update The Buffer Automicliy! 
		// return stored index from ssbo
		virtual int SubmitTextures(const Shared<Texture>& texture) = 0;

		// Create or Update the buffer to GPU Memory.
		// using together withe SubmitTextures or for the case a Texture has Changed in any way.
		virtual void FlushTextures() = 0;

		virtual void EraseTexture(const Shared<Texture>& texture) = 0;
		virtual void SwapTexture(const Shared<Texture>& fromtexture, const Shared<Texture>& toTexture) = 0;

		virtual const MapVectorRef<Texture>& GetTextures() const = 0;

		
		virtual uint32_t GetTexturesCount() const = 0;
		virtual const Shared<Texture>& GetTexture(int index)const = 0;
		virtual uint32_t GetTextureDataByteSize()const = 0;
		virtual bool HasTextureStored(const Shared<Texture>& texture) const = 0;
		virtual int GetStoredTextureIndex(const Shared<Texture>& texture)const = 0;
		virtual bool HasTextureStoredOn(const Shared<Texture>& texture, int slot) const = 0;
		
		static AssetType GetStaticTypeBindlesTextureArray() { return AssetType::BindlesArray; }
		AssetType GetType() const override { return GetStaticTypeBindlesTextureArray(); }

		static Shared<BindlessTextureArray> CreateBindlessTextureArray();
		static Shared<BindlessTextureArray> CreateBindlessTextureArray(uint32_t initCount);
		static Shared<BindlessTextureArray> CreateBindlessTextureArray(std::vector<Shared<Texture>>&& texture);
		static Shared<BindlessTextureArray> CreateBindlessTextureArray(std::initializer_list<Shared<Texture>> texture);
	};
}


