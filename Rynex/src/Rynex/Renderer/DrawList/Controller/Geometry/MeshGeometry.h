#pragma once
// MeshGeometry created in Project Rynex-Rendering on 10/10/2026.
#include <rypch.h>
#include <Rynex/Renderer/API/Buffer.h>
#include <Rynex/Renderer/DrawList/Controller/CommandBuildBase.h>
#include <Rynex/Renderer/DrawList/Controller/IndexTables.h>
#include <Rynex/Renderer/DrawList/Controller/InterfaceBase.h>
#include <Rynex/Renderer/Rendering/ShaderDrawList.h>

namespace Rynex::Controller {

    namespace GeometryDefault {

        class Interface : public SharedInterface<MeshSingle>
        {
        public:
            using Indices = int;
            Interface()
                : SharedInterface<MeshSingle>()
            {
            }

            ~Interface()
            {

            }

            DrawElementsIndirectCommand GetGeometryInfo()
            {
                const Shared<VertexBuffer> vertexBuffer = GetBuffer<VertexBuffer, 0>();
                const Shared<IndexBuffer> indexBuffer = GetBuffer<IndexBuffer, 0>();
                constexpr uint32_t firstIndex = 0u;
                constexpr uint32_t instancesCount = 0u;
                constexpr uint32_t baseVertex = 0u;
                return DrawElementsIndirectCommand{
                    indexBuffer->GetCount()
                    , instancesCount
                    , firstIndex
                    , baseVertex
                    , vertexBuffer->GetVertexCount()
                };
            }

            Indices GetInstance()
            {
                const Section* section = GetSection();
                return nullptr == section || nullptr == (*section) ? 0 : 1;
            }

            template<size_t Index>
            BufferLayout GetBufferLayout() const
            {
                const Shared<VertexBuffer> vertexBuffer = GetBuffer<VertexBuffer, Index>();
                const BufferLayout& bufferLayout = vertexBuffer->GetLayout();
                return bufferLayout;
            }

            template<typename Buffer, size_t Index>
            Shared<Buffer> GetBuffer()
            {
                if constexpr (std::is_same_v<Buffer, VertexBuffer>)
                {
                    MeshSingle& mesh = Get();
                    return SelectByIndexCompiled<Index>(MeshSingleAccess::s_VertexBuffers, mesh);
                }
                else if constexpr (std::is_same_v<Buffer, IndexBuffer>)
                {
                    MeshSingle& mesh = Get();
                    return SelectByIndexCompiled<Index>(MeshSingleAccess::s_IndexBuffers, mesh);
                }
                static_assert(
                    std::is_same_v<Buffer, IndexBuffer>
                    || std::is_same_v<Buffer, VertexBuffer>,
                    "GetBuffer No valid Buffer!"
                );
                return Shared<Buffer>{ nullptr };
            }

        };

        using Build = DeclaredBuild<
            Interface
            , BindingVertex<0ull, CacheBufferMode::None, 0ull>
            , BindingVertex<1ull, CacheBufferMode::None, 1ull>
            , BindingVertex<2ull, CacheBufferMode::None, 2ull>
            , BindingIndex<CacheBufferMode::None, 0ull>
        >;

        using DefaultController = ControlDescriptor<Interface, Build>;

    }

}
