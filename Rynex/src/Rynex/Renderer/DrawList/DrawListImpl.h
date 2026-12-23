#pragma once
// DrawListImpl created in Project Rynex-Rendering on 03/10/2026.
#include <rypch.h>
#include <Rynex/Renderer/API/Buffer.h>
#include <Rynex/Renderer/DrawList/DrawListTypes.h>
#include <Rynex/Renderer/DrawList/ControlSlot.h>
#include <Rynex/Renderer/DrawList/Controller/Geometry/MeshGeometry.h>

#include <Rynex/Renderer/Rendering/ShaderDrawList.h>



namespace Rynex {

    template<typename InstanceControl, typename GeometryControl, typename MaterielControl, typename CommandControl>
    class DrawListImpl
    {
    public:
        using CommandSlot =  ControlSlot<CommandControl>;
        using GeometrySlot = ControlSlot<GeometryControl>;
        using MaterielSlot = ControlSlot <MaterielControl>;
        using InstanceSlot = ControlSlot <InstanceControl>;

        using InterfaceInstance = typename InstanceControl::Interface;
        using InterfaceGeometry = typename GeometryControl::Interface;      // Ref<MeshSingle>, std::vector<Vertex>, AssetHandle, ...
        using InterfaceMateriel = typename MaterielControl::Interface;      // Ref<Material>, AssetHandle, ...
        using InterfaceCommand = typename CommandControl::Interface;

        using SourceInstance = typename InstanceControl::Source;
        using SourceGeometry = typename GeometryControl::Source;      // Ref<MeshSingle>, std::vector<Vertex>, AssetHandle, ...
        using SourceMateriel = typename MaterielControl::Source;      // Ref<Material>, AssetHandle, ...
        using SourceCommand = typename CommandControl::Source;

        using IndicesMateriel = typename MaterielControl::Indices;          // per instance indices, NoIndices if none
        using IndicesGeometry = typename GeometryControl::Indices;
        using IndicesCommand = typename CommandControl::Indices;

        using BuildCommand = typename CommandControl::CommandBuild;
        using BuildGeometry = typename GeometryControl::CommandBuild;
        using BuildMateriel = typename MaterielControl::CommandBuild;
        using BuildInstance = typename InstanceControl::CommandBuild;

        using Unit = uint32_t;

    // --- public static variables -------------------------------------------------------------------------------------
        static constexpr uint32_t s_VertexBindingCount = GeometryControl::s_VertexBindingCount + MaterielControl::s_VertexBindingCount + InstanceControl::s_VertexBindingCount + CommandControl::s_VertexBindingCount;
        static constexpr uint32_t s_IndexBindingCount = GeometryControl::s_IndexBindingCount + MaterielControl::s_IndexBindingCount + InstanceControl::s_IndexBindingCount + CommandControl::s_IndexBindingCount;
        using VertexElementArray = std::array<VertexArray::VertexElements, s_VertexBindingCount>;

        static constexpr uint32_t s_MinimumGpuFiledByteCount = 4u; // no 1 byte filed like bool are allowed bool values can be used in a int. Expect 1 byte has 8 bit.
        static constexpr bool s_MaterielIndicesFieldEnabled = s_MinimumGpuFiledByteCount < sizeof(IndicesMateriel);
    // --- public member methods ---------------------------------------------------------------------------------------
        DrawListImpl()
            : m_InstanceSlot()
            , m_MaterielSlot()
            , m_GeometrySlot()
            , m_CommandSlot()
            , m_Stats(DrawSplit::Same)
        {

        }

        ~DrawListImpl()
        {
        }

        // Shader, camera and other fixed bindings. Copied once per chunk.
        void SetTemplate(SourceCommand& templ)
        {
            const DrawSplit drawSplit = m_CommandSlot.SetOnInterface(templ);
            m_CommandSlot.UploadCacheOnInterface();
        }

        void SetGeometry(SourceGeometry& geometry)
        {
            const DrawSplit drawSplit = m_GeometrySlot.SetOnInterface(geometry);
            StateChang(drawSplit);
        }

        void SetMateriel(SourceMateriel& material)
        {
            const DrawSplit drawSplit = m_MaterielSlot.SetOnInterface(material);
            StateChang(drawSplit);
        }

        void SectionHotPath()
        {
            switch (m_Stats)
            {
            case DrawSplit::Same:
            {
                break;
            }
            case DrawSplit::NewDraw:
            {
                FlushSection();
                OpenSection();
                break;
            }
            case DrawSplit::NewCommand:
            {
                if(FlushSection())
                {
                    RY_CORE_FATAL("FlushSection forced to push to next Section, instead off new command!");
                    OpenSection();
                }
                break;
            }
            case DrawSplit::None:
            {
                RY_CORE_FATAL("DrawSplit::None is not expected");
                break;
            }
            default:
            {
                RY_CORE_ASSERT(false, "not valid DrawSplit State");
                break;
            }
            }
            m_Stats = DrawSplit::Same;
        }

        // Hot path: one compare, no allocation, no map, no virtual call. The geometry control is not involved.
        void Add(SourceInstance& instance)
        {
            InterfaceCommand& commandInterface = m_CommandSlot.CurrentInterface();
            InterfaceGeometry& geometryInterface = m_GeometrySlot.CurrentInterface();
            InterfaceMateriel& materielInterface = m_MaterielSlot.CurrentInterface();
            instance.SetCommand(commandInterface.GetInstance());
            instance.SetGeometry(geometryInterface.GetInstance());
            instance.SetMateriel(materielInterface.GetInstance());

            // expected to call SectionHotPath bevor this methode was called.
            if (SectionFill::Full == m_InstanceSlot.AddOnInterface(instance))
            {
                m_Stats = DrawSplit::NewDraw;
                SectionHotPath();
            }
        }

        /**
         * get all the ControllerSlot element count.
         * @return give the smallest controller result back.
         */
        Unit GetSmallestElementCount() const
        {
            const Unit geometrySectionCount = m_GeometrySlot.GetSectionCount();
            const Unit materielSectionCount = m_MaterielSlot.GetSectionCount();
            const Unit instanceSectionCount = m_InstanceSlot.GetSectionCount();
            const Unit commandSectionCount = m_CommandSlot.GetSectionCount();
            const Unit minCommandGeometryCount = std::min(commandSectionCount, geometrySectionCount);
            const Unit minMaterielInstanceCount = std::min(materielSectionCount, instanceSectionCount);
            const Unit minCount = std::min(minCommandGeometryCount, minMaterielInstanceCount);
            return minCount;
        }

        /**
         * get all the ControllerSlot element count.
         * @return give the biggest controller result back.
         */
        Unit GetMostElementCount() const
        {
            const Unit geometrySectionCount = m_GeometrySlot.GetSectionCount();
            const Unit instanceSectionCount = m_InstanceSlot.GetSectionCount();
            const Unit materielSectionCount = m_MaterielSlot.GetSectionCount();
            const Unit commandSectionCount = m_CommandSlot.GetSectionCount();
            const Unit commandGeometryMaxCount = std::max(geometrySectionCount, commandSectionCount);
            const Unit materielInstanceMaxCount = std::max(materielSectionCount, instanceSectionCount);
            const Unit count = std::max(commandGeometryMaxCount, materielInstanceMaxCount);
            return count;
        }

        /**
         *
         * @return give the count off stored controller slots back
         */
        Unit GetSlotCount() const
        {
            const Unit instanceCount = m_InstanceSlot.Count();
            const Unit geometryCount = m_GeometrySlot.Count();
            const Unit materielCount = m_MaterielSlot.Count();
            const Unit commandCount = m_CommandSlot.Count();
            RY_CORE_ASSERT(geometryCount == instanceCount, "Not equal: ({}) ({})", geometryCount, instanceCount);
            RY_CORE_ASSERT(materielCount == instanceCount, "Not equal: ({}) ({})", materielCount, instanceCount);
            RY_CORE_ASSERT(commandCount == instanceCount, "Not equal: ({}) ({})", commandCount, instanceCount);
            const Unit count = instanceCount;
            return count;
        }
        bool IsEmpty() const
        {
            return 0u == GetSlotCount();
        }

        // Frame reset. Controls keep their allocations, the template stays.
        void Clear()
        {
            m_InstanceSlot.Clear();
            m_MaterielSlot.Clear();
            m_GeometrySlot.Clear();
            m_CommandSlot.Clear();
            m_Stats = DrawSplit::NewDraw;
        }

        // One ShaderDrawResource per chunk is appended to out. No cutting here, the chunks already exist.
        void FlushCommands(std::vector<ShaderDrawResource>& out, CachedBufferRegister& bufferRegister)
        {
            const Unit sectionCountInstance = m_InstanceSlot.Count();
            const Unit sectionCountMateriel = m_MaterielSlot.Count();
            const Unit sectionCountGeometry = m_GeometrySlot.Count();
            const Unit sectionCountCommand = m_CommandSlot.Count();
            FlushSection();
            RY_CORE_ASSERT(sectionCountInstance == sectionCountCommand, "Command sections do not match the indices section!");
            RY_CORE_ASSERT(sectionCountInstance == sectionCountMateriel, "Geometry sections do not match the indices section!");
            RY_CORE_ASSERT(sectionCountInstance == sectionCountGeometry, "Materiel sections do not match the indices section!");
            const Unit chunkCount = sectionCountInstance;
            if (0 == chunkCount)
                return;
            RY_CORE_ASSERT(m_CommandSlot.CurrentInterface().IsStorageSet(), "Command storage data not set!");
            const size_t outSize = out.size();
            const size_t outReserve = outSize + chunkCount;
            out.reserve(outReserve);

            for (Unit i = 0u; i < chunkCount; i++)
            {
                if(SetInterfaceIndex(i))
                    return;

                ShaderDrawResource drawResource;
                if(UploadDrawList(drawResource, bufferRegister))
                    out.emplace_back(std::move(drawResource));
            }
        }

    private:
        struct BuildSlotsRef
        {
            BuildInstance& m_Instance;
            BuildGeometry& m_Geometry;
            BuildMateriel& m_Materiel;
            BuildCommand& m_Command;
            BuildSlotsRef() = delete;
            BuildSlotsRef(const BuildSlotsRef&) = delete;
            BuildSlotsRef(BuildSlotsRef&&) = default;

            BuildSlotsRef(BuildInstance& instance, BuildGeometry& geometry, BuildMateriel& materiel, BuildCommand& command)
                : m_Instance(instance)
                , m_Geometry(geometry)
                , m_Materiel(materiel)
                , m_Command(command)
            {
            }
        };


    // --- private member method ----------------------------------------------------------------------------------------------
        void StateChang(DrawSplit drawSplit)
        {
            switch (drawSplit)
            {
            case DrawSplit::None:
            {
                RY_CORE_FATAL("DrawSplit::None is not expected");
                break;
            }
            case DrawSplit::Same:
            {
                break;
            }
            case DrawSplit::NewDraw:
            {
                m_Stats = DrawSplit::NewDraw;
                break;
            }
            case DrawSplit::NewCommand:
            {
                if (DrawSplit::NewDraw != m_Stats)
                    m_Stats = DrawSplit::NewCommand;
                break;
            }
            default:
            {
                RY_CORE_ASSERT(false, "not valid DrawSplit State");
                break;
            }
            }

        }



        /**
         * alle processors, that need to be fished bevor open a new section or bevor start a new indirect element.
         */
        bool FlushSection()
        {
            if (m_InstanceSlot.IsEmpty() || m_MaterielSlot.IsEmpty() && m_GeometrySlot.IsEmpty() && m_CommandSlot.IsEmpty())
                return true;

            Unit instanceCount = m_InstanceSlot.GetSectionCount();
            Unit materielCount = m_MaterielSlot.GetSectionCount();
            DrawElementsIndirectCommand indirectCommand = m_GeometrySlot.GetGeometryInfo();

            InterfaceCommand& commandInterface = m_CommandSlot.CurrentInterface();
            return commandInterface.SectionFlush(indirectCommand, instanceCount, materielCount);
        }

        // New draw call. Fixed order: Geometry, Materiel, Instance. Every control stores its current state as the new section.
        void OpenSection()
        {
            m_InstanceSlot.OpenNextSection();
            m_MaterielSlot.OpenNextSection();
            m_GeometrySlot.OpenNextSection();
            m_CommandSlot.OpenNextSection();

            m_InstanceSlot.ClearSection();
            m_MaterielSlot.ClearSection();
            m_GeometrySlot.ClearSection();
            m_CommandSlot.ClearSection();

            m_MaterielSlot.UploadCacheOnInterface();
            m_GeometrySlot.UploadCacheOnInterface();

            m_Stats = DrawSplit::Same;
        }


        /**
         * set foreach controller the section on index slot.
         * @param index the section slot which eche controller should now use.
         * @return if any off the selected interfaces is empty!
         */
        bool SetInterfaceIndex(Unit index)
        {
            bool isAnyEmpty = false;
            isAnyEmpty = m_InstanceSlot.SetCurrentInterface(index) || isAnyEmpty;
            isAnyEmpty = m_MaterielSlot.SetCurrentInterface(index) || isAnyEmpty;
            isAnyEmpty = m_GeometrySlot.SetCurrentInterface(index) || isAnyEmpty;
            isAnyEmpty = m_CommandSlot.SetCurrentInterface(index) || isAnyEmpty;
            return isAnyEmpty;
        }

        bool UploadDrawList(ShaderDrawResource& drawResource, CachedBufferRegister& bufferRegister)
        {
            BuildCommand buildCommand = m_CommandSlot.CreateBuild(drawResource,bufferRegister);
            BuildGeometry buildGeometry = m_GeometrySlot.CreateBuild(drawResource,bufferRegister);
            BuildMateriel buildMateriel = m_MaterielSlot.CreateBuild(drawResource,bufferRegister);
            BuildInstance buildInstance = m_InstanceSlot.CreateBuild(drawResource,bufferRegister);
            BuildSlotsRef buildSlotsRef(buildInstance, buildGeometry,buildMateriel, buildCommand);

            if constexpr (0u < s_VertexBindingCount)
            {
                const Shared<VertexArray> vertexAttributeObject = CollectVertexBuffer(buildSlotsRef, bufferRegister);
                if (nullptr == vertexAttributeObject)
                    return false;
                drawResource.m_VAO = vertexAttributeObject;
            }

            return BindCommandFromEachSlot(buildSlotsRef);
        }

        Shared<VertexArray> CollectVertexBuffer(BuildSlotsRef& buildSlotsRef, CachedBufferRegister& bufferRegister)
        {
            VertexElementArray vertexElementArray;
            Span<VertexArray::VertexElements> vertexElementSpan(vertexElementArray.data(), vertexElementArray.size());
            if(!CollectVertexBufferFromEachSlot(buildSlotsRef, vertexElementSpan))
                return nullptr;

            Shared<IndexBuffer> emptyBuffer{ nullptr};
            Shared<IndexBuffer>* emptyBufferPtr = &emptyBuffer;
            Span<Shared<IndexBuffer>> indexBufferSpan(emptyBufferPtr, 1);
            if constexpr (0 < s_IndexBindingCount)
            {
                std::array<Shared<IndexBuffer>, s_IndexBindingCount> indexBufferArray;
                indexBufferSpan = Span<Shared<IndexBuffer>>(indexBufferArray.data(), indexBufferArray.size());
                if(!CollectIndexBufferFromEachSlot(buildSlotsRef, indexBufferSpan))
                    return nullptr;
            }

            return AcquireVertexArray(vertexElementArray, indexBufferSpan, bufferRegister);
        }



        // Only place that builds the VAO. VAO hash with per frame instance buffers.
        Shared<VertexArray> AcquireVertexArray(const VertexElementArray& elements, const Span<Shared<IndexBuffer>>& indexBufferSpan, CachedBufferRegister& bufferRegister)
        {
            const Shared<IndexBuffer>& indexBuffer = indexBufferSpan.front();

            const Span<const VertexArray::VertexElements> elementSpan(elements.data(), elements.size());
            auto [hash, vertexArray] = bufferRegister.AcquireUniqueVertexArray(indexBuffer, elementSpan);
            return vertexArray;
        }


        static bool CollectVertexBufferFromEachSlot(BuildSlotsRef& buildSlotsRef, Span<VertexArray::VertexElements> vertexElementSpan)
        {
            return CollectVertexBufferFromSlot<CommandSlot>(buildSlotsRef.m_Command, vertexElementSpan)
            && CollectVertexBufferFromSlot<GeometrySlot>(buildSlotsRef.m_Geometry, vertexElementSpan)
            && CollectVertexBufferFromSlot<MaterielSlot>(buildSlotsRef.m_Materiel, vertexElementSpan)
            && CollectVertexBufferFromSlot<InstanceSlot>(buildSlotsRef.m_Instance, vertexElementSpan);
        }

        static bool CollectIndexBufferFromEachSlot(BuildSlotsRef& buildSlotsRef, Span<Shared<IndexBuffer>> indexBufferSpan)
        {
            return CollectIndexBufferFromSlot<CommandSlot>(buildSlotsRef.m_Command, indexBufferSpan)
            && CollectIndexBufferFromSlot<GeometrySlot>(buildSlotsRef.m_Geometry, indexBufferSpan)
            && CollectIndexBufferFromSlot<MaterielSlot>(buildSlotsRef.m_Materiel, indexBufferSpan)
            && CollectIndexBufferFromSlot<InstanceSlot>(buildSlotsRef.m_Instance, indexBufferSpan);
        }

        static bool BindCommandFromEachSlot(BuildSlotsRef& buildSlotsRef)
        {
            return BindCommandFromSlot<CommandSlot>(buildSlotsRef.m_Command)
            && BindCommandFromSlot<GeometrySlot>(buildSlotsRef.m_Geometry)
            && BindCommandFromSlot<MaterielSlot>(buildSlotsRef.m_Materiel)
            && BindCommandFromSlot<InstanceSlot>(buildSlotsRef.m_Instance);
        }

        template<typename Slot, typename Build>
        static bool CollectVertexBufferFromSlot(Build& build, Span<VertexArray::VertexElements> vertexElementSpan)
        {
            Slot::CollectVertexBuffer(build, vertexElementSpan);
            return StoppUploadDate(build);
        }

        template<typename Slot, typename Build>
        static bool CollectIndexBufferFromSlot(Build& build, Span<Shared<IndexBuffer>> indexBufferSpan)
        {
            Slot::CollectIndexBuffer(build, indexBufferSpan);
            return StoppUploadDate(build);
        }

        template<typename Slot, typename Build>
        static bool BindCommandFromSlot(Build& build)
        {
            Slot::BindCommand(build);
            return StoppUploadDate(build);
        }

        template<typename Slot, typename Build>
        static bool CollectVertexBuffer(Build& build, Span<VertexArray::VertexElements> vertexElementSpan)
        {
            Slot::CollectIndexBuffer(build, vertexElementSpan);
            return StoppUploadDate(build);
        }

        template<typename Build>
        static bool StoppUploadDate(const Build& build)
        {
            const RenderResource renderResource = build.GetRenderResourceState();
            return IsRenderResourceSuccess(renderResource);
        }

        static bool IsRenderResourceSuccess(const RenderResource renderResource)
        {
            switch (renderResource)
            {
            case RenderResource::SuccessAcquire:
            {
                return true;
            }
            case RenderResource::FailureAcquire:
            case RenderResource::FailureAccessData:
            {
                return false;
            }
            case RenderResource::None:
                RY_CORE_ASSERT(false, "No -> RenderResource::None!");
                return false;
            default:
                RY_CORE_ASSERT(false, "No -> Default!");
                return false;
            }


        }

    // --- private member variables ------------------------------------------------------------------------------------
        InstanceSlot m_InstanceSlot;
        MaterielSlot m_MaterielSlot;
        GeometrySlot m_GeometrySlot;
        CommandSlot m_CommandSlot;
        DrawSplit m_Stats;
    };

}
