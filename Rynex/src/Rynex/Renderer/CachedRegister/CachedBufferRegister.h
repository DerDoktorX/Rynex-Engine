#pragma once
// CachedBufferRegister created in Project Rynex-Rendering on 05/10/2026.
#include <rypch.h>

#include <Rynex/Renderer/API/BindlessTextureArray.h>
#include <Rynex/Renderer/API/Buffer.h>
#include <Rynex/Renderer/API/Texture.h>
#include <Rynex/Renderer/API/VertexArray.h>

#include <Rynex/Renderer/CachedRegister/BufferControlller.h>
#include <Rynex/Renderer/CachedRegister/StoredBufferRegister.h>
#include <Rynex/Renderer/CachedRegister/StoredKey.h>
#include <Rynex/Renderer/CachedRegister/UniqueBufferRegister.h>
#include <Rynex/Renderer/CachedRegister/UniqueKey.h>


// #define RY_VERTEX_BUFFER_REGISTER
#define RY_TEXTURE_REGISTER
namespace Rynex {


    class CachedBufferRegister
    {
    public:
        using Unit = uint32_t;

        static constexpr uint64_t s_DefaultGarbageInterval = 600ull;
        static constexpr uint64_t s_DefaultMaxUnusedFrames = 600ull;
    // public member methode --------------------------------------------------------------------------------------------------
        CachedBufferRegister();
        ~CachedBufferRegister();

        template<typename Buffer>
        Shared<Buffer> AcquireBuffer(const Span<const Byte>& bufferData, BufferFlagGPU flag);

        template<typename Buffer>
        Shared<Buffer> AcquireUniqueBufferHash(Hash64 hash);

        template<typename Buffer>
        std::pair<Hash64, Shared<Buffer>> AcquireUniqueBuffer(const Span<const Byte>& bufferData, const BufferLayout& layout, const BufferFlagGPU flag);


        template<typename T>
        Shared<StorageBuffer> AcquireStorageBuffer(const Span<T>& bufferData)
        {
            const Span<const Byte> bytes = AsBytes(bufferData);
            return AcquireStorageBuffer(bytes);
        }
        Shared<StorageBuffer> AcquireStorageBuffer(const Span<const Byte>& bufferData);

        template<typename T>
        Shared<VertexBuffer> AcquireVertexBuffer(const Span<T>& bufferData)
        {
            const Span<const Byte> bytes = AsBytes(bufferData);
            return AcquireVertexBuffer(bytes);
        }
        Shared<VertexBuffer> AcquireVertexBuffer(const Span<const Byte>& bufferData);


        template<typename T>
        Shared<UniformBuffer> AcquireUniformBuffer(const Span<T>& bufferData, const BufferFlagGPU flag)
        {
            const Span<const Byte> bytes = AsBytes(bufferData);
            return AcquireUniformBuffer(bytes, flag);
        }
        template<typename T>
        Shared<UniformBuffer> AcquireUniformBuffer(const T& bufferData, const BufferFlagGPU flag)
        {
            const Span<const Byte> bytes( &bufferData, sizeof(T) );
            return AcquireUniformBuffer(bytes, flag);
        }
        Shared<UniformBuffer> AcquireUniformBuffer(const Span<const Byte>& bufferData, BufferFlagGPU flag);


        template<typename T>
        Shared<Texture> AcquireTexture(const TextureSpecification& spec, const Span<T>& bufferData);
        Shared<Texture> AcquireTexture(const TextureSpecification& spec, const Span<const Byte>& bufferData);
        Shared<Texture> AcquireTexture(const TextureSpecification& spec);



        template<typename T>
        std::pair<Hash64, Shared<UniformBuffer>> AcquireUniqueUniformBuffer(const Span<T>& bufferData, const BufferLayout& layout, const BufferFlagGPU flag)
        {
            const Span<const Byte> bytes = AsBytes(bufferData);
            return AcquireUniqueUniformBuffer(bytes, layout, flag);
        }
        template<typename T>
        std::pair<Hash64, Shared<UniformBuffer>> AcquireUniqueUniformBuffer(const T& bufferData, const BufferLayout& layout, const BufferFlagGPU flag)
        {
            const Span<const Byte> bytes( &bufferData, sizeof(T) );
            return AcquireUniqueUniformBuffer(bytes, layout, flag);
        }
        std::pair<Hash64, Shared<UniformBuffer>> AcquireUniqueUniformBuffer(const Span<const Byte>& bufferData, const BufferLayout& layout, BufferFlagGPU flag);
        Shared<UniformBuffer> AcquireUniqueUniformBufferHash(Hash64 hash);

        std::pair<Hash64, Shared<StorageBuffer>> AcquireUniqueStorageBuffer(const Span<const Byte>& bufferData, const BufferLayout& layout, BufferFlagGPU flag);
        Shared<StorageBuffer> AcquireUniqueStorageBufferHash(Hash64 hash);

        std::pair<Hash64, Shared<IndexBuffer>> AcquireUniqueIndexBuffer32(const Span<uint32_t>& bufferData, BufferFlagGPU flag);
        Shared<IndexBuffer> AcquireUniqueIndexBufferHash32(Hash64 hash);

        std::pair<Hash64, Shared<IndexBuffer>> AcquireUniqueIndexBuffer16(const Span<uint16_t>& bufferData, BufferFlagGPU flag);
        Shared<IndexBuffer> AcquireUniqueIndexBufferHash16(Hash64 hash);


        std::pair<Hash64, Shared<Texture>> GetUniqueTextureHash(const Span<Byte>& bufferData, const TextureSpecification& specification);
        Shared<Texture> AcquireUniqueTextureHash(Hash64 hash);


        template<typename T>
        std::pair<Hash64, Shared<VertexBuffer>> AcquireUniqueVertexBuffer(const Span<T>& bufferData, const BufferLayout& layout, const BufferFlagGPU flag)
        {
            const Span<const Byte> bytes = AsBytes(bufferData);
            return AcquireUniqueVertexBuffer(bytes, layout, flag);
        }
        std::pair<Hash64, Shared<VertexBuffer>> AcquireUniqueVertexBuffer(const Span<const Byte>& bufferData, const BufferLayout& layout, BufferFlagGPU flag);
        Shared<VertexBuffer> AcquireUniqueVertexBufferHash(Hash64 hash);


        std::pair<Hash64, Shared<VertexArray>> AcquireUniqueVertexArray(const Shared<IndexBuffer>& indexBuffer, std::initializer_list<VertexArray::VertexElements> vertexBufferList);
        std::pair<Hash64, Shared<VertexArray>> AcquireUniqueVertexArray(const Shared<IndexBuffer>& indexBuffer, Span<const VertexArray::VertexElements> vertexBufferVec);
        Shared<VertexArray> AcquireUniqueVertexArrayHash(Hash64 hash);



        void SetFrame(uint64_t frame);
        void RemoveBufferGarbage();

        void ReservedRegisterGpuMaxGpuMemoryUsage(uint64_t gpuMemoryUsage);
        void Clear();
        bool IsOverBudget();

        uint64_t GetRegisterGpuMemoryUnused() const;
        uint64_t GetUnusedGpuBudged() const;
        uint64_t GetRegisterGpuMemoryUsage() const;
        uint64_t GetReservedRegisterGpuMemory() const;

    // public member variable -------------------------------------------------------------------------------------------------
    private:
    // private member methode -------------------------------------------------------------------------------------------------
        template<typename Register>
        typename Register::Buffer AcquireStored(Register& registerStored, const typename Register::Key& key);

        template<typename Register>
        std::pair<typename Register::Key, typename Register::Buffer> AcquireUnique(Register& registerUnique, const typename Register::ConstructData & data);

        /**
         * checks for space in budget can destroy old GPu resources if needed.
         * @param requiredByteSize
         * @return { @true memory could not be reserved. @false not enough budget left }
         */
        bool EnsureBudget(uint64_t requiredByteSize);
        uint64_t FreeGpuMemory(uint64_t requiredByteSize);
        uint64_t TrimAllUnused(uint64_t maxFrame);
    // private static methode -------------------------------------------------------------------------------------------------
        static Hash64 HashVertexArray(const Shared<IndexBuffer>& indexBuffer, const Span<const VertexArray::VertexElements>& vertexBufferVec);
    // private alias ----------------------------------------------------------------------------------------------------------
        using StoredStorageRegister = StoredBufferRegister<StoredKey, Shared<StorageBuffer>, StoredBufferController<StorageBuffer>>;
        using StoredVertexRegister = StoredBufferRegister<StoredKey, Shared<VertexBuffer>, StoredBufferController<VertexBuffer>>;
        using StoredUniformRegister =  StoredBufferRegister<StoredKey, Shared<UniformBuffer>, StoredBufferController<UniformBuffer>>;
        // using StoredTextureRegister = StoredBufferRegister<StoredTextureKey, Ref<Texture>, StoredTextureController>;

        using UniqueUniformRegister = UniqueBufferRegister<Hash64, Shared<UniformBuffer>, UniqueBufferController<UniformBuffer, Byte>>;
        using UniqueIndexRegister32 = UniqueBufferRegister<Hash64, Shared<IndexBuffer>, UniqueBufferController<IndexBuffer, uint32_t>>;
        using UniqueIndexRegister16 = UniqueBufferRegister<Hash64, Shared<IndexBuffer>, UniqueBufferController<IndexBuffer, uint16_t>>;
        using UniqueStorageRegister = UniqueBufferRegister<Hash64, Shared<StorageBuffer>, UniqueBufferController<StorageBuffer, Byte>>;
        // using UniqueTextureRegister = UniqueBufferRegister<Hash64, Ref<Texture>, UniqueBufferController<Texture, Byte>>;
        using UniqueVertexRegister = UniqueBufferRegister<Hash64, Shared<VertexBuffer>, UniqueBufferController<VertexBuffer, Byte>>;

        using UniqueVertexArrayRegister = UniqueBufferRegister<Hash64, Shared<VertexArray>, UniqueVertexObjectArrayController>;

        enum RegisterFlagBits : uint32_t
        {
            RegisterFlag_None = 0u,
            RegisterFlag_OverBudgetLogged = BIT(0)
        };

    // private member variable ------------------------------------------------------------------------------------------------

        StoredVertexRegister m_StoredVertex;
        StoredUniformRegister m_StoredUniform;
        StoredStorageRegister m_StoredStorage;

        UniqueVertexRegister m_UniqueVertex;
        UniqueIndexRegister32 m_UniqueIndex32;
        UniqueIndexRegister16 m_UniqueIndex16;
        UniqueUniformRegister m_UniqueUniform;
        UniqueStorageRegister m_UniqueStorage;
        // UniqueTextureRegister m_UniqueTexture;

        UniqueVertexArrayRegister m_UniqueVertexArray;

        uint64_t m_ReservedGpuMemory;
        uint64_t m_Frame;
        uint64_t m_LastGarbageFrame;
        uint64_t m_GarbageInterval;
        uint64_t m_MaxUnusedFrames;
        uint32_t m_Flags;
    };

    template <typename  Buffer>
    Shared<Buffer> CachedBufferRegister::AcquireBuffer(const Span<const Byte>& bufferData, BufferFlagGPU flag)
    {
        static_assert(false, "No default implemented!");
        return Shared<Buffer>{nullptr};
    }

    template <typename Buffer>
    Shared<Buffer> CachedBufferRegister::AcquireUniqueBufferHash(Hash64 hash)
    {
        static_assert(false, "No default implemented!");
        return Shared<Buffer>{nullptr};
    }

    template <typename Buffer>
    std::pair<Hash64, Shared<Buffer>> CachedBufferRegister::AcquireUniqueBuffer(const Span<const Byte>& bufferData, const BufferLayout& layout, const BufferFlagGPU flag)
    {
        static_assert(false, "No default implemented!");
        return std::pair<Hash64, Shared<Buffer>>(0ull, Shared<Buffer>{nullptr});
    }

    template<>
    inline Shared<UniformBuffer> CachedBufferRegister::AcquireBuffer<UniformBuffer>(const Span<const Byte>& bufferData, BufferFlagGPU flag)
    {
        return AcquireUniformBuffer(bufferData, flag);
    }

    template<>
    inline Shared<UniformBuffer> CachedBufferRegister::AcquireUniqueBufferHash<UniformBuffer>(Hash64 hash)
    {
        return AcquireUniqueUniformBufferHash(hash);
    }

    template<>
    inline std::pair<Hash64, Shared<UniformBuffer>> CachedBufferRegister::AcquireUniqueBuffer<UniformBuffer>(const Span<const Byte>& bufferData, const BufferLayout& layout, const BufferFlagGPU flag)
    {
        return AcquireUniqueUniformBuffer(bufferData, layout, flag);
    }

    template<>
    inline Shared<VertexBuffer> CachedBufferRegister::AcquireBuffer<VertexBuffer>(const Span<const Byte>& bufferData, BufferFlagGPU flag)
    {
        return AcquireVertexBuffer(bufferData);
    }

    template<>
    inline Shared<VertexBuffer> CachedBufferRegister::AcquireUniqueBufferHash<VertexBuffer>(Hash64 hash)
    {
        return AcquireUniqueVertexBufferHash(hash);
    }

    template<>
    inline std::pair<Hash64, Shared<VertexBuffer>> CachedBufferRegister::AcquireUniqueBuffer<VertexBuffer>(const Span<const Byte>& bufferData, const BufferLayout& layout, const BufferFlagGPU flag)
    {
        return AcquireUniqueVertexBuffer(bufferData, layout, flag);
    }

    template<>
    inline Shared<StorageBuffer> CachedBufferRegister::AcquireBuffer<StorageBuffer>(const Span<const Byte>& bufferData, BufferFlagGPU flag)
    {
        return AcquireStorageBuffer(bufferData);
    }

    template<>
    inline Shared<StorageBuffer> CachedBufferRegister::AcquireUniqueBufferHash<StorageBuffer>(Hash64 hash)
    {
        return AcquireUniqueStorageBufferHash(hash);
    }

    template<>
    inline std::pair<Hash64, Shared<StorageBuffer>> CachedBufferRegister::AcquireUniqueBuffer<StorageBuffer>(const Span<const Byte>& bufferData, const BufferLayout& layout, const BufferFlagGPU flag)
    {
        return AcquireUniqueStorageBuffer(bufferData, layout, flag);
    }

    template<typename Register>
    typename Register::Buffer CachedBufferRegister::AcquireStored(Register& registerStored, const typename Register::Key& key)
    {
        using Buffer = typename Register::Buffer;

        Buffer* found = registerStored.TryAcquireBuffer(key);
        if (nullptr != found)
        {
            return *found;
        }

        const uint64_t byteSize = key.GetByteSize();
        if(!EnsureBudget(byteSize))
        {
            RY_CORE_ERROR("the acquired byteSize {0} is too large! empty (buffer) return", byteSize);
            return Buffer{ nullptr };
        }

        // EnsureBudget may have changed the register, so the buffer is created afterwards.
        Buffer& created = registerStored.CreateBuffer(key);
        return created;
    }



    template<typename Register>
    std::pair<typename Register::Key, typename Register::Buffer> CachedBufferRegister::AcquireUnique(Register& registerUnique, const typename Register::ConstructData& data)
    {
        using Buffer = typename Register::Buffer;
        using ConstructData = typename Register::ConstructData;
        using Key = typename Register::Key;
        Key key = data.GetHash();

        const uint64_t byteSize = data.m_Data.size_bytes();
        if(!EnsureBudget(byteSize))
        {
            RY_CORE_ERROR("the acquired byteSize {0} is too large! empty (hash, buffer) return", byteSize);
            return std::make_pair(0, nullptr);
        }

        Buffer& buffer = registerUnique.Create(key, data);
        return std::make_pair(key, buffer);
    }


}
