#pragma once
// TestGeometryControllerSystem created in Project Rynex-Rendering on 13/11/2026.
#include <rypch.h>
#include "TestGeometryControllerSystem.h"

#include <Rynex/Asset/Base/AssetManager.h>
#include <Rynex/Renderer/DrawList/Controller/Geometry/MeshGeometry.h>


void TestGeometryControllerSystem::SetUp()
{
    TestApplicationSystem::SetUp();
    constexpr size_t byteSize = 1E9; // 1 gigabyte = 1 * 10^9

    m_Cache = Rynex::CreateShared<Rynex::CachedBufferRegister>();
    m_Cache->ReservedRegisterGpuMaxGpuMemoryUsage(byteSize);
    m_Cache->SetFrame(0);

    Rynex::FileSystem::Path pathMesh("Engine-Resources/Editor-Assets/Models/Cube.rystmesh");
    m_MeshStatic = Rynex::AssetManager::GetAsset<Rynex::MeshStatic>(pathMesh);
}

void TestGeometryControllerSystem::TearDown()
{
    RY_DESTROY_REF(m_MeshStatic);
    RY_DESTROY_REF(m_Cache);
    TestApplicationSystem::TearDown();
}

const Rynex::Shared<Rynex::MeshSingle>& TestGeometryControllerSystem::GetMeshSingle() const
{
    const uint32_t count = m_MeshStatic->GetSingleMeshObjectCount();
    EXPECT_EQ(1u, count);
    const Rynex::MeshStatic::SingleObjectMeshData& singleObjectMeshData = m_MeshStatic->GetSingleObjectData(0);
    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = singleObjectMeshData.m_MeshSingle;
    EXPECT_NE(nullptr, meshSingle);
    return meshSingle;
}


TEST_F(TestGeometryControllerSystem, BasicCompile)
{
    InterfaceGeometryType geometryInterface;

    static_assert(std::is_same_v<InterfaceGeometryType::Source, Rynex::Shared<Rynex::MeshSingle>>, "Source from Interface is not expected Type.");
    static_assert(std::is_same_v<InterfaceGeometryType::Section, Rynex::Shared<Rynex::MeshSingle>>, "Section from Interface is not expected Type.");
    static_assert(std::is_same_v<InterfaceGeometryType::Indices, int>, "Indices from Interface is not expected Type.");

    Rynex::ShaderDrawResource drawResource;
    Rynex::CachedBufferRegister& cachedBufferRegister = *(m_Cache.get());
    BuildGeometryType build{
        cachedBufferRegister, geometryInterface, drawResource
    };
    static_assert(std::is_same_v<BuildGeometryType::Interface, InterfaceGeometryType>, "Interface from Build is not expected Type.");


    ControlSlotGeometryType controlSlot{};

    static_assert(std::is_same_v<ControlSlotGeometryType::Source, InterfaceGeometryType::Source>, "Source from ControlSlot is not expected Type.");
    static_assert(std::is_same_v<ControlSlotGeometryType::Interface, InterfaceGeometryType>, "Interface from ControlSlot is not expected Type.");
    static_assert(std::is_same_v<ControlSlotGeometryType::Build, BuildGeometryType>, "Build from ControlSlot is not expected Type.");
}


TEST_F(TestGeometryControllerSystem, InitializaedControllerShoudBeEmpty)
{
    using Unit = ControlSlotGeometryType::Unit;
    using Section = InterfaceGeometryType::Section;
    ControlSlotGeometryType controlSlot{};
    EXPECT_TRUE( controlSlot.IsEmpty());
    EXPECT_EQ(0ull, controlSlot.Count());

    EXPECT_ASSERT(const Section& geometrySection = controlSlot.Current());

    EXPECT_ASSERT(uint32_t count = controlSlot.GetSectionCount(););
}

TEST_F(TestGeometryControllerSystem, UploadCacheOnInterfaceWithOutOpenSection)
{
    ControlSlotGeometryType controlSlot{};
    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = GetMeshSingle();
    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(meshSingle);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );
    EXPECT_ASSERT(controlSlot.UploadCacheOnInterface());
    EXPECT_TRUE(controlSlot.IsEmpty());
    EXPECT_EQ(0ull, controlSlot.Count());
    EXPECT_ASSERT(uint32_t count = controlSlot.GetSectionCount());
}

TEST_F(TestGeometryControllerSystem, UploadCacheOnInterfaceAfterOpenSection)
{
    ControlSlotGeometryType controlSlot{};
    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = GetMeshSingle();
    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(meshSingle);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
        controlSlot.OpenNextSection();
    );

    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    EXPECT_EQ(controlSlot.IsEmpty(), false);
    EXPECT_EQ(1ull, controlSlot.Count());
    EXPECT_NO_ASSERT(
        uint32_t count = controlSlot.GetSectionCount();
        EXPECT_EQ(1ull, count);
    );
}


TEST_F(TestGeometryControllerSystem, BeforUpladeClear)
{
    ControlSlotGeometryType controlSlot{};
    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = GetMeshSingle();
    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(meshSingle);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
        controlSlot.OpenNextSection();
    );
    controlSlot.Clear();
    EXPECT_ASSERT( controlSlot.UploadCacheOnInterface(); );

    EXPECT_EQ(true, controlSlot.IsEmpty());
    EXPECT_EQ(0ull, controlSlot.Count());

    EXPECT_ASSERT(
        uint32_t count = controlSlot.GetSectionCount();
        EXPECT_EQ(0ull, count);
    );


}

TEST_F(TestGeometryControllerSystem, TheSameMeshSingleTwoTimes)
{
    ControlSlotGeometryType controlSlot{};
    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = GetMeshSingle();
    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(meshSingle);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
        controlSlot.OpenNextSection();
    );

    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(meshSingle);
        EXPECT_EQ(Rynex::DrawSplit::Same, split);
    );
}

TEST_F(TestGeometryControllerSystem, CollectVertexBuffer)
{
    ControlSlotGeometryType controlSlot{};
    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = GetMeshSingle();
    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(meshSingle);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );
    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    Rynex::ShaderDrawResource drawResource;
    Rynex::CachedBufferRegister& cachedBufferRegister = *(m_Cache.get());
    BuildGeometryType build = controlSlot.CreateBuild(drawResource, cachedBufferRegister);

    std::array<Rynex::VertexArray::VertexElements, 3> vertexElementsArray;
    Rynex::Span<Rynex::VertexArray::VertexElements> vertexElementsSpan{
        vertexElementsArray.data(), vertexElementsArray.size()
    };
    EXPECT_EQ(nullptr, vertexElementsArray[0].m_Buffer);
    EXPECT_EQ(nullptr, vertexElementsArray[1].m_Buffer);
    EXPECT_EQ(nullptr, vertexElementsArray[2].m_Buffer);
    build.CollectVertexBuffer(vertexElementsSpan);
    EXPECT_NE(nullptr, vertexElementsArray[0].m_Buffer);
    EXPECT_NE(nullptr, vertexElementsArray[1].m_Buffer);
    EXPECT_NE(nullptr, vertexElementsArray[2].m_Buffer);
}

TEST_F(TestGeometryControllerSystem, CollectIndexBuffer)
{
    ControlSlotGeometryType controlSlot{};
    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = GetMeshSingle();
    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(meshSingle);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );
    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    Rynex::ShaderDrawResource drawResource;
    Rynex::CachedBufferRegister& cachedBufferRegister = *(m_Cache.get());
    BuildGeometryType build = controlSlot.CreateBuild(drawResource, cachedBufferRegister);

    std::array<Rynex::Shared<Rynex::IndexBuffer>, 1> indexBufferArray;
    Rynex::Span<Rynex::Shared<Rynex::IndexBuffer>> indexBufferSpan{
        indexBufferArray.data(), indexBufferArray.size()
    };
    EXPECT_EQ(nullptr, indexBufferArray[0]);
    build.CollectIndexBuffer(indexBufferSpan);
    EXPECT_NE(nullptr, indexBufferArray[0]);

    EXPECT_NO_ASSERT(EXPECT_TRUE(drawResource.IsEmpty()));
}

TEST_F(TestGeometryControllerSystem, BindVertexBuffer)
{
    ControlSlotGeometryType controlSlot{};
    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = GetMeshSingle();
    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(meshSingle);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );
    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    Rynex::ShaderDrawResource drawResource;
    Rynex::CachedBufferRegister& cachedBufferRegister = *(m_Cache.get());
    BuildGeometryType build = controlSlot.CreateBuild(drawResource, cachedBufferRegister);


    build.BindCommand();
    EXPECT_NO_ASSERT(EXPECT_TRUE(drawResource.IsEmpty()));
}

TEST_F(TestGeometryControllerSystem, SetOnInterfaceParmeterNullptr)
{
    ControlSlotGeometryType controlSlot{};
    EXPECT_ASSERT(
        const Rynex::DrawSplit split = controlSlot.SetOnInterface(nullptr);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );


}

TEST_F(TestGeometryControllerSystem, SetOnInterfaceParmeterNullptrAfterOneVaild)
{
    ControlSlotGeometryType controlSlot{};
    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = GetMeshSingle();

    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(meshSingle);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );

    EXPECT_ASSERT(
        const Rynex::DrawSplit split = controlSlot.SetOnInterface(nullptr);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );
}

TEST_F(TestGeometryControllerSystem, UploadeEmptyCachedData)
{
    ControlSlotGeometryType controlSlot{};

    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_ASSERT( controlSlot.UploadCacheOnInterface(); );

}

TEST_F(TestGeometryControllerSystem, CallUplaodeForTwoDifferentSections)
{
    ControlSlotGeometryType controlSlot{};

    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = GetMeshSingle();
    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(meshSingle);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );

    EXPECT_TRUE( controlSlot.IsEmpty());
    EXPECT_EQ(0ull, controlSlot.Count());

    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    EXPECT_FALSE(controlSlot.IsEmpty());
    EXPECT_EQ(1ull, controlSlot.Count());
    EXPECT_EQ(1ull, controlSlot.GetSectionCount());

    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    EXPECT_FALSE(controlSlot.IsEmpty());
    EXPECT_EQ(2ull, controlSlot.Count());
    EXPECT_EQ(1ull, controlSlot.GetSectionCount());

}

TEST_F(TestGeometryControllerSystem, CallUplaodeForOneSections)
{
    ControlSlotGeometryType controlSlot{};

    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = GetMeshSingle();
    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(meshSingle);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );

    EXPECT_TRUE(controlSlot.IsEmpty());
    EXPECT_EQ(0ull, controlSlot.Count());

    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    EXPECT_FALSE(controlSlot.IsEmpty());
    EXPECT_EQ(1ull, controlSlot.Count());
    EXPECT_EQ(1ull, controlSlot.GetSectionCount());

    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    EXPECT_FALSE(controlSlot.IsEmpty());
    EXPECT_EQ(1ull, controlSlot.Count());
    EXPECT_EQ(1ull, controlSlot.GetSectionCount());
}