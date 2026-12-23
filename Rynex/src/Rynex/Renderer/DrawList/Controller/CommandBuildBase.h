#pragma once
// CommandBuildBase created in Project Rynex-Rendering on 01/11/2026.
#include <rypch.h>
#include <Rynex/Renderer/CachedRegister/CachedBufferRegister.h>
#include <Rynex/Renderer/DrawList/DrawListTypes.h>
#include <Rynex/Renderer/Rendering/ShaderDrawList.h>


namespace Rynex {
    class CachedBufferRegister;

    struct BuildContext
    {
        CachedBufferRegister& m_Cache;
        ShaderDrawResource& m_Draw;
    };
    enum class BindingKind : uint8_t
    {
        Vertex = 0u,
        Index,
        Texture,
        Uniform,
        Storage,
        Other       // no slot, for example the shader program
    };

    enum class CacheBufferMode : uint8_t
    {
        None = 0u,
        UniqueCachedHash, // ask the interface for hash value. Create his own if noe available.
        UniqueNoCache,
        AcquireBuffer,
    };

    namespace Utils {

        template<typename Buffer, size_t Index,  BufferFlagGPU GpuFlag,  bool StoreHash, typename Interface>
        static Shared<Buffer> CreateBufferUnique(const Span<const Byte>& dataBuffer, const Interface& source, CachedBufferRegister& cache)
        {
            BufferLayout layout = source.template GetBufferLayout<Index>();
            auto [hash, buffer] = cache.template AcquireUniqueBuffer<Buffer>(dataBuffer, layout, GpuFlag);
            if constexpr (StoreHash)
                source.SetHash<Index>(hash);
            return buffer;
        }

        template<typename Buffer, size_t Index, BufferFlagGPU GpuFlag, typename Interface>
        static Shared<Buffer> AcquireBufferSourceUniqueCachedHash(Interface& source, BuildContext& context)
        {
            Hash64 hash = source.template GetHash<Index>();
            if (0ull!= hash)
            {
                Shared<Buffer> buffer = context.m_Cache.template AcquireUniqueBufferHash<Buffer>(hash);
                if (nullptr != buffer)
                    return buffer;
            }
            Span<const Byte> dataBuffer = source.template GetBufferData<Index>();
            return CreateBufferUnique<Buffer, Index, GpuFlag, true>(dataBuffer, source, context, context.m_Cache);
        }

        template<typename Buffer, CacheBufferMode Mode, size_t Index, BufferFlagGPU GpuFlag, typename Interface>
        static Shared<Buffer> AcquireBufferSource(Interface& source, BuildContext& context)
        {
            if constexpr(CacheBufferMode::None == Mode)
            {
                return source.template GetBuffer<Buffer, Index>();
            }
            else if constexpr (CacheBufferMode::UniqueCachedHash == Mode)
            {
                return AcquireBufferSourceUniqueCachedHash<Buffer, Index, GpuFlag, Interface>(source, context);
            }
            else
            {
                Span<const Byte> dataBuffer = source.template GetBufferData<Index>();
                if constexpr (CacheBufferMode::AcquireBuffer == Mode)
                {
                    return context.m_Cache.template AcquireBuffer<Buffer>(dataBuffer, GpuFlag);
                }
                if constexpr (CacheBufferMode::UniqueNoCache == Mode)
                {
                    return CreateBufferUnique<Buffer, Index, GpuFlag, false>(dataBuffer, source, context.m_Cache);
                }
            }

            return Shared<Buffer>{ nullptr };
        }
    }

#if 0
    template<size_t Slot, size_t Index = 0u, CacheBufferMode Mode = CacheBufferMode::AcquireBuffer>
    struct BindingVertex
    {
        static constexpr BindingKind s_Kind = BindingKind::Vertex;
        static constexpr uint64_t s_Bit = 1ull << Index;

        using Element = VertexArray::VertexElements;
        template<typename Interface, typename ElementSpan>
        static void Collect(const Interface& interface, BuildContext& context, ElementSpan& elementSpan)
        {
            using Element = typename ElementSpan::value_type;
            Ref<VertexBuffer> buffer = Utils::AcquireBufferSource<VertexBuffer, Mode, Index, Interface>(interface, context);
            elementSpan[Slot] = Element{ buffer };
        }
    };

    template<size_t Slot, size_t Index = 0u, CacheBufferMode Mode = CacheBufferMode::AcquireBuffer>
    struct BindingTexture
    {
        static constexpr BindingKind s_Kind = BindingKind::Texture;
        static constexpr uint64_t s_Bit = 1ull << Index;

        using Element = Ref<Texture>;
        template<typename Interface, typename ElementSpan>
        static void Apply(const Interface& source, BuildContext& context, Span<Element>& elementSpan)
        {
            Element texture = Utils::AcquireBufferSource<Texture, Mode, Index, Interface>(interface, context);
            elementSpan[Slot] = texture;
        }
    };

    template<size_t Slot, size_t Index = 0u, CacheBufferMode Mode = CacheBufferMode::AcquireBuffer>
    struct BindingUniform
    {
        static constexpr BindingKind s_Kind = BindingKind::Uniform;
        static constexpr uint64_t s_Bit = 1ull << Index;

        using Element = Ref<UniformBuffer>;
        template<typename Interface, typename ElementSpan>
        static void Apply(const Interface& source, BuildContext& context, Span<Element>& elementSpan)
        {
            Ref<UniformBuffer> buffer = Utils::AcquireBufferSource<UniformBuffer, Mode, Index, Interface>(interface, context);
            elementSpan[Slot] = buffer;
        }
    };

    template<size_t Slot, size_t Index = 0u, CacheBufferMode Mode = CacheBufferMode::AcquireBuffer>
    struct BindingStorage
    {
        static constexpr BindingKind s_Kind = BindingKind::Storage;
        static constexpr uint64_t s_Bit = 1ull << Index;

        using Element = Ref<StorageBuffer>;
        template<typename Interface, typename ElementSpan>
        static void Apply(const Interface& source, BuildContext& context, Span<Element>& elementSpan)
        {
            Ref<StorageBuffer> buffer = Utils::AcquireBufferSource<UniformBuffer, Mode, Index, Interface>(interface, context);
            elementSpan[Slot] = buffer;
        }
    };

    template<size_t Slot, size_t Index = 0u, CacheBufferMode Mode = CacheBufferMode::AcquireBuffer>
    struct BindingIndex
    {
        static constexpr BindingKind s_Kind = BindingKind::Index;
        static constexpr uint64_t s_Bit = 1ull << Index;

        using Element = Ref<IndexBuffer>;
        template<typename Interface, typename ElementSpan>
        static void Apply(const Interface& source, BuildContext& context, Span<Element>& elementSpan)
        {
            Ref<IndexBuffer> buffer = Utils::AcquireBufferSource<IndexBuffer, Mode, Index, Interface>(interface, context);
            elementSpan[Slot] = buffer;
        }
    };
#else
    template<size_t Slot, size_t Index, CacheBufferMode Mode, BufferFlagGPU GpuFlag, typename Buffer, BindingKind Kind>
    struct BindingGenericBufferCollect
    {
        static constexpr BindingKind s_Kind = Kind;
        static constexpr uint64_t s_Bit = 1ull << Index;
        static constexpr BufferFlagGPU s_GpuFlag = GpuFlag;

        template<typename Interface, typename Element>
        static RenderResource Collect(Interface& source, BuildContext& context, Span<Element>& elementSpan)
        {
            Shared<Buffer> buffer = Utils::template AcquireBufferSource<Buffer, Mode, Index, s_GpuFlag, Interface>(source, context);
            if (nullptr == buffer)
                return RenderResource::FailureAcquire;

            Element& bufferSlot = elementSpan[Slot];
            if constexpr (BindingKind::Vertex == s_Kind && CacheBufferMode::AcquireBuffer == Mode)
            {
                RY_CORE_ASSERT(!bufferSlot, "buffer slot is already in use!");
                BufferLayout layout = source.template GetBufferLayout<Index>();
                bufferSlot = Element{ layout, buffer };
            }
            else
            {
                RY_CORE_ASSERT(!bufferSlot, "buffer slot is already in use!");
                bufferSlot = Element{ buffer };
            }
            return RenderResource::SuccessAcquire;
        }

        template<typename Interface>
        static RenderResource Apply(Interface& source, BuildContext& context)
        {
            static_assert(false, "Empty Apply from BindingGenericBufferCollect struct!");
            return RenderResource::None;
        }
    };

    template<size_t Slot, size_t Index, BufferFlagGPU GpuFlag, CacheBufferMode Mode,  typename Buffer, BindingKind Kind>
    struct BindingGenericBufferApply
    {
        static constexpr BindingKind s_Kind = Kind;
        static constexpr uint64_t s_Bit = 1ull << Index;
        static constexpr BufferFlagGPU s_GpuFlag = GpuFlag;

        using Element = Shared<Buffer>;
        template<typename Interface>
        static RenderResource Apply(Interface& source, BuildContext& context)
        {
            Shared<Buffer> buffer = Utils::AcquireBufferSource<Buffer, Mode, Index, GpuFlag, Interface>(source, context);
            if (nullptr == buffer)
                return RenderResource::FailureAcquire;

            if constexpr (std::is_same_v<Buffer, StorageBuffer> || std::is_same_v<Buffer, BindlessTextureArray> )
                context.m_Draw.GetBindStorageAt(Slot) = buffer;
            if constexpr (std::is_same_v<Buffer, UniformBuffer>)
                context.m_Draw.GetBindUniformAt(Slot) = buffer;

            return RenderResource::SuccessAcquire;
        }

        template<typename Interface>
        static RenderResource Collect(Interface& source, BuildContext& context, Span<Element>& elementSpan)
        {
            static_assert(false, "Empty Collect from BindingGenericBufferApply struct!");
            return RenderResource::None;
        }
    };

    template<size_t Slot, CacheBufferMode Mode, size_t Index = 0ull, BufferFlagGPU GpuFlag = BufferFlag::BufferFlagBit::None>
    using BindingVertex = BindingGenericBufferCollect<Slot, Index, Mode, GpuFlag, VertexBuffer, BindingKind::Vertex>;

    template<CacheBufferMode Mode, size_t Index = 0ull, BufferFlagGPU GpuFlag = BufferFlag::BufferFlagBit::None>
    using BindingIndex = BindingGenericBufferCollect<0ull, Index, Mode, GpuFlag, IndexBuffer, BindingKind::Index>;

    template<size_t Slot, CacheBufferMode Mode, size_t Index = 0ull, BufferFlagGPU GpuFlag = BufferFlag::BufferFlagBit::Dynamic>
    using BindingUniform = BindingGenericBufferApply<Slot, Index, GpuFlag, Mode, UniformBuffer, BindingKind::Uniform>;

    template<size_t Slot, CacheBufferMode Mode, size_t Index = 0ull, BufferFlagGPU GpuFlag = BufferFlag::BufferFlagBit::None>
    using BindingStorage = BindingGenericBufferApply<Slot, Index, GpuFlag, Mode, StorageBuffer, BindingKind::Storage>;

    template<size_t Slot, CacheBufferMode Mode, size_t Index = 0ull>
    struct BindingTexture
    {
        static constexpr BindingKind s_Kind = BindingKind::Texture;
        static constexpr uint64_t s_Bit = 1ull << Index;

        using Element = Shared<Texture>;

        template<typename Interface>
        static RenderResource Apply(Interface& source, BuildContext& context)
        {
            Shared<Texture> texture = nullptr;
            if constexpr (CacheBufferMode::None == Mode)
            {
                texture = source.template GetTexture<Index>();
                if (nullptr == texture)
                    return RenderResource::FailureAccessData;
            }
            else if constexpr (CacheBufferMode::AcquireBuffer == Mode)
            {
                const TextureSpecification& spec = source.template GetSpecification<Index>();
                const Span<const Byte>& data = source.template GetData<Index>();
                if (data.empty())
                    return RenderResource::FailureAccessData;

                texture = context.m_Cache.AcquireTexture(spec, data);
                if (nullptr == texture)
                    return RenderResource::FailureAcquire;
            }
            else
            {
                static_assert(false, "Unknown CacheBufferMode");
                return RenderResource::None;
            }
            context.m_Draw.GetBindTexture()[Slot] = texture;


            return RenderResource::SuccessAcquire;
        }

        template<typename Interface>
        static RenderResource Collect(Interface& source, BuildContext& context, Span<Element>& elementSpan)
        {
            static_assert(false, "Empty Collect from BindingTexture struct!");
            return RenderResource::None;
        }
    };

    template<size_t Index = 0ull>
    struct BindingShader
    {
        static constexpr BindingKind s_Kind = BindingKind::Other;
        static constexpr uint64_t s_Bit = 1ull << Index;

        using Element = Shared<Shader>;

        template<typename Interface>
        static RenderResource Apply(Interface& source, BuildContext& context)
        {
            const Shared<Shader> shader = source.template GetShader<Index>();
            if (nullptr == shader)
                return RenderResource::FailureAccessData;

            context.m_Draw.m_ShaderProgram = shader;
            return RenderResource::SuccessAcquire;
        }

        template<typename Interface>
        static RenderResource Collect(Interface& source, BuildContext& context, Span<Element>& elementSpan)
        {
            static_assert(false, "Empty Collect from BindingShader struct!");
            return RenderResource::None;
        }
    };

    template<size_t Index>
    struct BindingRenderMode
    {
        static constexpr BindingKind s_Kind = BindingKind::Other;
        static constexpr uint64_t s_Bit = 0;

        using Element = int;

        template<typename Interface>
        static RenderResource Apply(Interface& source, BuildContext& context)
        {
            const int mode = source.template GetRenderMode<Index>();
            context.m_Draw.m_RenderMode = mode;
            return RenderResource::SuccessAcquire;
        }

        template<typename Interface>
        static RenderResource Collect(Interface& source, BuildContext& context, Span<Element>& elementSpan)
        {
            static_assert(false, "Empty Collect from BindingRenderMode struct!");
            return RenderResource::None;
        }
    };


    struct BindingSingleCommand
    {
        static constexpr BindingKind s_Kind = BindingKind::Other;
        static constexpr uint64_t s_Bit = 0u;

        using Element = DrawElementsIndirectCommand;

        template<typename Interface>
        static RenderResource Apply(Interface& source, BuildContext& context)
        {
            const DrawElementsIndirectCommand& command = source.GetCommand();
            if (0u == command.m_InstancesCount)
                return RenderResource::FailureAccessData;

            context.m_Draw.m_DrawElement = command;
            context.m_Draw.m_IndicesCount = command.m_InstancesCount;
            return RenderResource::SuccessAcquire;
        }

        template<typename Interface>
        static RenderResource Collect(Interface& source, BuildContext& context, Span<Element>& elementSpan)
        {
            static_assert(false, "Empty Collect from BindingSingleCommand struct!");
            return RenderResource::None;
        }
    };



#endif

    template<BindingKind Kind, typename... Bindings>
    constexpr uint32_t CountOfKind()
    {
        uint32_t count = 0u;

        ([&]()
            {
                count += Bindings::s_Kind == Kind ? 1u : 0u;
            }(), ...);
        return count;
    }

    template<BindingKind Kind, typename... Bindings>
    constexpr uint64_t MaskOfKind()
    {
        uint64_t mask = 0u;
        ([&]()
            {
                mask |= Bindings::s_Kind == Kind ? Bindings::s_Bit : 0;
            }(), ...);
        return mask;
    }

    template<typename InterfaceType, typename... Bindings>
    class DeclaredBuild
    {
    public:
        static constexpr uint64_t s_VertexSlotMask = MaskOfKind<BindingKind::Vertex, Bindings...>();
        static constexpr uint64_t s_TextureSlotMask = MaskOfKind<BindingKind::Texture, Bindings...>();
        static constexpr uint64_t s_UniformSlotMask = MaskOfKind<BindingKind::Uniform, Bindings...>();
        static constexpr uint64_t s_StorageSlotMask = MaskOfKind<BindingKind::Storage, Bindings...>();

        static constexpr uint32_t s_VertexBindingCount = CountOfKind<BindingKind::Vertex, Bindings...>();
        static constexpr uint32_t s_IndexBindingCount = CountOfKind<BindingKind::Index, Bindings...>();
        static constexpr uint32_t s_TextureBindingCount = CountOfKind<BindingKind::Texture, Bindings...>();
        static constexpr uint32_t s_UniformBindingCount = CountOfKind<BindingKind::Uniform, Bindings...>();
        static constexpr uint32_t s_StorageBindingCount = CountOfKind<BindingKind::Storage, Bindings...>();
        static constexpr uint32_t s_OtherBindingCount = CountOfKind<BindingKind::Storage, Bindings...>();

        using Interface = InterfaceType;
    // public member methods --------------------------------------------------------------------------------------------------
        DeclaredBuild() = delete;
        DeclaredBuild(const DeclaredBuild&) = delete;
        explicit DeclaredBuild(CachedBufferRegister& cache, Interface& interfaceType, ShaderDrawResource& drawResource)
            : m_Interface(interfaceType)
            , m_Context{ cache, drawResource}
            , m_RenderResource(RenderResource::SuccessAcquire)
        {
        }

        ~DeclaredBuild()
        {
        }


        void CollectVertexBuffer(Span<VertexArray::VertexElements>& elements)
        {
            (CollectOne<Bindings, Span<VertexArray::VertexElements>, BindingKind::Vertex>(elements), ...);
        }

        void CollectIndexBuffer(Span<Shared<IndexBuffer>>& elements)
        {
            (CollectOne<Bindings, Span<Shared<IndexBuffer>>, BindingKind::Index>(elements), ...);
        }

        void BindCommand()
        {
            (BindOne<Bindings>(), ...);
        }

        RenderResource GetRenderResourceState() const
        {
            return m_RenderResource;
        }
    protected:
        template<typename Binding, typename ElementSpan, BindingKind Kind>
        void CollectOne(ElementSpan& elements)
        {
            if constexpr (Kind == Binding::s_Kind)
            {
                if (RenderResource::SuccessAcquire != m_RenderResource)
                    return;

                const uint32_t count = elements.size() - 1;
                const uint64_t highestBit = BIT(count);
                constexpr uint64_t bit = Binding::s_Bit;
                RY_CORE_ASSERT(bit <= highestBit, "not enough space!");
                m_RenderResource = Binding::template Collect<Interface>(m_Interface, m_Context, elements);
                RY_CORE_WARN_IF(RenderResource::SuccessAcquire != m_RenderResource, "Somthing in process failed, Stop execution DeclaredBuild<{}, ...>::CollectOne<{}> {}", typeid(InterfaceType).name(), typeid(Binding).name(), Kind);
            }
        }

        template<typename Binding>
        void BindOne()
        {
            constexpr BindingKind kind = Binding::s_Kind;
            if constexpr (BindingKind::Vertex != kind && BindingKind::Index != kind)
            {
                if (RenderResource::SuccessAcquire != m_RenderResource)
                    return;

                m_RenderResource = Binding::template Apply<Interface>(m_Interface, m_Context);
                RY_CORE_WARN_IF(RenderResource::SuccessAcquire != m_RenderResource, "Somthing in process failed, Stop execution DeclaredBuild<{}, ...>::BindOne<{}> {}", typeid(InterfaceType).name(), typeid(Binding).name(), kind);
            }
        }
    // --- private member variables ------------------------------------------------------------------------------------
        Interface& m_Interface;
        BuildContext m_Context;
        RenderResource m_RenderResource;
    };

    template<typename InterfaceType, typename BuildType>
    struct ControlDescriptor
    {
        using Interface = InterfaceType;
        using CommandBuild = BuildType;
        using Section = typename InterfaceType::Section;
        using Source = typename InterfaceType::Source;
        using Indices = typename  InterfaceType::Indices;

        constexpr static uint32_t s_VertexBindingCount = CommandBuild::s_VertexBindingCount;
        constexpr static uint32_t s_IndexBindingCount = CommandBuild::s_IndexBindingCount;
        constexpr static uint32_t s_BindingCount = CommandBuild::s_TextureBindingCount + CommandBuild::s_UniformBindingCount + CommandBuild::s_UniformBindingCount + CommandBuild::s_StorageBindingCount + CommandBuild::s_OtherBindingCount;
    };


}
