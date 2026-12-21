#pragma once
// TestInstanceControllerSystem created in Project Rynex-Rendering on 22/11/2026.
#include <rypch.h>
#include "TestInstanceControllerSystem.h"

#include <Rynex/Asset/Base/AssetManager.h>
#include <Rynex/Renderer/DrawList/Controller/Geometry/MeshGeometry.h>


TestInstanceControllerSystem::SourceInstanceType TestInstanceControllerSystem::GetSourceInstance(int entityID)
{
    SourceInstanceType source{
        glm::mat4{ 1.0f }, entityID, 0, 0, 0
    };
    return source;
}

void TestInstanceControllerSystem::SetUp()
{
    TestApplicationSystem::SetUp();
    constexpr size_t byteSize = 1E9; // 1 gigabyte = 1 * 10^9

    m_Cache = Rynex::CreateShared<Rynex::CachedBufferRegister>();
    m_Cache->ReservedRegisterGpuMaxGpuMemoryUsage(byteSize);
    m_Cache->SetFrame(0);

    Rynex::FileSystem::Path pathMesh("Engine-Resources/Editor-Assets/Models/Cube.rystmesh");

}

void TestInstanceControllerSystem::TearDown()
{
    RY_DESTROY_REF(m_Cache);
    TestApplicationSystem::TearDown();
}




TEST_F(TestInstanceControllerSystem, BasicCompile)
{
    InterfaceInstanceType geometryInterface;

    static_assert(std::is_same_v<InterfaceInstanceType::Source, Rynex::Controller::InstanceDefault::Source>, "Source from Interface is not expected Type.");
    static_assert(std::is_same_v<InterfaceInstanceType::Section, Rynex::VectorSection<InterfaceInstanceType::Source, Rynex::Controller::InstanceDefault::Policy>>, "Section from Interface is not expected Type.");
    static_assert(std::is_same_v<InterfaceInstanceType::Indices, int>, "Indices from Interface is not expected Type.");

    Rynex::ShaderDrawResource drawResource;
    Rynex::CachedBufferRegister& cachedBufferRegister = *(m_Cache.get());
    BuildInstanceType build{
        cachedBufferRegister, geometryInterface, drawResource
    };
    static_assert(std::is_same_v<BuildInstanceType::Interface, InterfaceInstanceType>, "Interface from Build is not expected Type.");


    ControlSlotInstanceType controlSlot{};

    static_assert(std::is_same_v<ControlSlotInstanceType::Source, InterfaceInstanceType::Source>, "Source from ControlSlot is not expected Type.");
    static_assert(std::is_same_v<ControlSlotInstanceType::Interface, InterfaceInstanceType>, "Interface from ControlSlot is not expected Type.");
    static_assert(std::is_same_v<ControlSlotInstanceType::Build, BuildInstanceType>, "Build from ControlSlot is not expected Type.");


}

TEST_F(TestInstanceControllerSystem, InitializaedControllerShoudBeEmpty)
{
    using Unit = ControlSlotInstanceType::Unit;
    using Section = InterfaceInstanceType::Section;
    ControlSlotInstanceType controlSlot{};
    EXPECT_TRUE( controlSlot.IsEmpty());
    EXPECT_EQ(0ull, controlSlot.Count());

    EXPECT_ASSERT(const Section& instanceSection = controlSlot.Current());

    EXPECT_ASSERT(uint32_t count = controlSlot.GetSectionCount(););
}



TEST_F(TestInstanceControllerSystem, AddOnInterfaceWithOutOpenSection)
{
    ControlSlotInstanceType controlSlot{};
    SourceInstanceType source = GetSourceInstance();
    EXPECT_ASSERT(
        Rynex::SectionFill split = controlSlot.AddOnInterface(source);
        EXPECT_EQ(Rynex::SectionFill::Full, split);
    );

    EXPECT_TRUE(controlSlot.IsEmpty());
    EXPECT_EQ(0ull, controlSlot.Count());
    EXPECT_ASSERT(uint32_t count = controlSlot.GetSectionCount());
}

TEST_F(TestInstanceControllerSystem, OpenSectionThenAdd)
{
    ControlSlotInstanceType controlSlot{};

    SourceInstanceType source = GetSourceInstance();
    EXPECT_NO_ASSERT(
        controlSlot.OpenNextSection();
        Rynex::SectionFill split = controlSlot.AddOnInterface(source);
        EXPECT_EQ(Rynex::SectionFill::HasRoom, split);
    );

    EXPECT_FALSE(controlSlot.IsEmpty());
    EXPECT_EQ(1ull, controlSlot.Count());
    EXPECT_NO_ASSERT(
        uint32_t count = controlSlot.GetSectionCount();
        EXPECT_EQ(1ull, count);
    );
}


TEST_F(TestInstanceControllerSystem, BeforAddOnInterfaceClear)
{
    ControlSlotInstanceType controlSlot{};

    SourceInstanceType source = GetSourceInstance();
    EXPECT_ASSERT(
        controlSlot.OpenNextSection();
        controlSlot.Clear();
        Rynex::SectionFill split = controlSlot.AddOnInterface(source);
        EXPECT_EQ(Rynex::SectionFill::HasRoom, split);
    );

    EXPECT_TRUE( controlSlot.IsEmpty());
    EXPECT_EQ(0ull, controlSlot.Count());

    EXPECT_ASSERT(
        uint32_t count = controlSlot.GetSectionCount();
        EXPECT_EQ(0ull, count);
    );
}
TEST_F(TestInstanceControllerSystem, TheSameSourceInstanceTwoTimes)
{
    ControlSlotInstanceType controlSlot{};
    SourceInstanceType source = GetSourceInstance(1);
    EXPECT_NO_ASSERT(
        controlSlot.OpenNextSection();
    );
    EXPECT_NO_ASSERT(
        Rynex::SectionFill split = controlSlot.AddOnInterface(source);
        EXPECT_EQ(Rynex::SectionFill::HasRoom, split);
    );
    EXPECT_NO_ASSERT(
        Rynex::SectionFill split = controlSlot.AddOnInterface(source);
        EXPECT_EQ(Rynex::SectionFill::HasRoom, split);
    );

    EXPECT_EQ(false, controlSlot.IsEmpty());
    EXPECT_EQ(1ull, controlSlot.Count());

    EXPECT_NO_ASSERT(
        uint32_t count = controlSlot.GetSectionCount();
        EXPECT_EQ(2ull, count);
    );
}


TEST_F(TestInstanceControllerSystem, CollectVertexBuffer)
{
    ControlSlotInstanceType controlSlot{};
    SourceInstanceType source = GetSourceInstance(20);
    EXPECT_NO_ASSERT(
        controlSlot.OpenNextSection();
    );
    EXPECT_NO_ASSERT(
        Rynex::SectionFill split = controlSlot.AddOnInterface(source);
        EXPECT_EQ(Rynex::SectionFill::HasRoom, split);
    );

    Rynex::ShaderDrawResource drawResource;
    Rynex::CachedBufferRegister& cachedBufferRegister = *(m_Cache.get());
    BuildInstanceType build = controlSlot.CreateBuild(drawResource, cachedBufferRegister);

    std::array<Rynex::VertexArray::VertexElements, 4> vertexElementsArray;
    Rynex::Span<Rynex::VertexArray::VertexElements> vertexElementsSpan{
        vertexElementsArray.data(), vertexElementsArray.size()
    };
    constexpr uint32_t instanceIndex = 3;
    EXPECT_NO_ASSERT(
        EXPECT_EQ(nullptr, vertexElementsArray[instanceIndex].m_Buffer);
        build.CollectVertexBuffer(vertexElementsSpan);
        EXPECT_NE(nullptr, vertexElementsArray[instanceIndex].m_Buffer);
    );



    EXPECT_NO_ASSERT(
        const uint32_t byteSizeVertexBuffer = vertexElementsArray[instanceIndex].m_Buffer->GetByteSize();
        EXPECT_LE(sizeof(InterfaceInstanceType), byteSizeVertexBuffer);
    );

    EXPECT_NO_ASSERT(
        const Rynex::BufferLayout& layoutBuffer = vertexElementsArray[instanceIndex].m_Buffer->GetLayout();
        const Rynex::BufferLayout& layoutUse = vertexElementsArray[instanceIndex].m_UseLayout;
        EXPECT_NE(layoutBuffer, layoutUse);
    );

    EXPECT_NO_ASSERT(EXPECT_TRUE(drawResource.IsEmpty()));
}


TEST_F(TestInstanceControllerSystem, CollectIndexBuffer)
{
    ControlSlotInstanceType controlSlot{};
    SourceInstanceType source = GetSourceInstance(45);
    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_NO_ASSERT(
        Rynex::SectionFill split = controlSlot.AddOnInterface(source);
        EXPECT_EQ(Rynex::SectionFill::HasRoom, split);
    );


    Rynex::ShaderDrawResource drawResource;
    Rynex::CachedBufferRegister& cachedBufferRegister = *(m_Cache.get());
    BuildInstanceType build = controlSlot.CreateBuild(drawResource, cachedBufferRegister);

    std::array<Rynex::Shared<Rynex::IndexBuffer>, 1> indexBufferArray;
    Rynex::Span<Rynex::Shared<Rynex::IndexBuffer>> indexBufferSpan{
        indexBufferArray.data(), indexBufferArray.size()
    };
    EXPECT_NO_ASSERT(
        EXPECT_EQ(nullptr, indexBufferArray[0]);
        build.CollectIndexBuffer(indexBufferSpan);
        EXPECT_EQ(nullptr, indexBufferArray[0]);
    );

    EXPECT_NO_ASSERT(EXPECT_TRUE(drawResource.IsEmpty()));
}


TEST_F(TestInstanceControllerSystem, BindVertexBuffer)
{
    ControlSlotInstanceType controlSlot{};
    SourceInstanceType source = GetSourceInstance(45);
    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_NO_ASSERT(
        Rynex::SectionFill fill = controlSlot.AddOnInterface(source);
        EXPECT_EQ(Rynex::SectionFill::HasRoom, fill);
    );



    Rynex::ShaderDrawResource drawResource;
    Rynex::CachedBufferRegister& cachedBufferRegister = *(m_Cache.get());
    BuildInstanceType build = controlSlot.CreateBuild(drawResource, cachedBufferRegister);


    EXPECT_NO_ASSERT(
        build.BindCommand();
    );
    EXPECT_NO_ASSERT(
        EXPECT_TRUE(drawResource.IsEmpty())
    );

}

TEST_F(TestInstanceControllerSystem, BindVertexBufferMultibleDiferentVertexBuffer)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    constexpr uint32_t maxInstancesMultiply = 4;
    constexpr uint32_t instancesCount = maxInstances * maxInstancesMultiply;

    SourceInstanceType source = GetSourceInstance(45);
    ControlSlotInstanceType controlSlot{};
    for (int y = 0;y < maxInstancesMultiply; y++)
    {
        EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
        for (int x = 0; x < maxInstances; x++)
        {
            EXPECT_NO_ASSERT(
                Rynex::SectionFill fill = controlSlot.AddOnInterface(source);
            );
        }
    }

    Rynex::CachedBufferRegister& cachedBufferRegister = *(m_Cache.get());
    std::vector<Rynex::VertexArray::VertexElements> vertexElementsStoreArray;
    vertexElementsStoreArray.reserve(maxInstancesMultiply);
    for (int i = 0;i < maxInstancesMultiply; i++)
    {
        std::array<Rynex::VertexArray::VertexElements, 4> vertexElementsArray;
        Rynex::Span<Rynex::VertexArray::VertexElements> vertexElementsSpan{
            vertexElementsArray.data(), vertexElementsArray.size()
        };
        constexpr uint32_t instanceIndex = 3;
        controlSlot.SetCurrentInterface(i);
        Rynex::ShaderDrawResource shaderDrawResource;
        BuildInstanceType build = controlSlot.CreateBuild(shaderDrawResource, cachedBufferRegister);
        EXPECT_NO_ASSERT(
            EXPECT_EQ(nullptr, vertexElementsArray[instanceIndex].m_Buffer);
            build.CollectVertexBuffer(vertexElementsSpan);
            EXPECT_NE(nullptr, vertexElementsArray[instanceIndex].m_Buffer);
        );
        vertexElementsStoreArray.emplace_back(vertexElementsArray[instanceIndex]);
    }

    for (int y = 0; y < maxInstancesMultiply; y++)
    {
        uint32_t instancesBufferCount = 0;
        for (int x = 0; x < maxInstancesMultiply; x++)
        {
            if(vertexElementsStoreArray[x].m_Buffer == vertexElementsStoreArray[y].m_Buffer)
                instancesBufferCount++;
            EXPECT_LE(instancesBufferCount, 1);
        }
    }


}


#if 0
TEST_F(TestInstanceControllerSystem, SetOnInterfaceParmeterNullptr)
{
    ControlSlotInstanceType controlSlot{};
    EXPECT_ASSERT(
        const Rynex::DrawSplit split = controlSlot.SetOnInterface(nullptr);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );


}

TEST_F(TestInstanceControllerSystem, SetOnInterfaceParmeterNullptrAfterOneVaild)
{
    ControlSlotInstanceType controlSlot{};
    const Rynex::Shared<Rynex::Instance>& Instance = GetInstance();

    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(Instance);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );

    EXPECT_ASSERT(
        const Rynex::DrawSplit split = controlSlot.SetOnInterface(nullptr);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );
}

TEST_F(TestInstanceControllerSystem, UploadeEmptyCachedData)
{
    ControlSlotInstanceType controlSlot{};

    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_ASSERT( controlSlot.UploadCacheOnInterface(); );
}

TEST_F(TestInstanceControllerSystem, CallUplaodeForTwoDifferentSections)
{
    ControlSlotInstanceType controlSlot{};

    const Rynex::Shared<Rynex::Instance>& Instance = GetInstance();
    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(Instance);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );

    EXPECT_EQ(true, controlSlot.IsEmpty());
    EXPECT_EQ(0ull, controlSlot.Count());

    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    EXPECT_EQ(false, controlSlot.IsEmpty());
    EXPECT_EQ(1ull, controlSlot.Count());
    EXPECT_EQ(1ull, controlSlot.GetSectionCount());

    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    EXPECT_EQ(false, controlSlot.IsEmpty());
    EXPECT_EQ(2ull, controlSlot.Count());
    EXPECT_EQ(1ull, controlSlot.GetSectionCount());

}

TEST_F(TestInstanceControllerSystem, CallUplaodeForOneSections)
{
    ControlSlotInstanceType controlSlot{};

    const Rynex::Shared<Rynex::Instance>& Instance = GetInstance();
    EXPECT_NO_ASSERT(
        Rynex::DrawSplit split = controlSlot.SetOnInterface(Instance);
        EXPECT_EQ(Rynex::DrawSplit::NewDraw, split);
    );

    EXPECT_EQ(true, controlSlot.IsEmpty());
    EXPECT_EQ(0ull, controlSlot.Count());

    EXPECT_NO_ASSERT( controlSlot.OpenNextSection(); );
    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    EXPECT_EQ(false, controlSlot.IsEmpty());
    EXPECT_EQ(1ull, controlSlot.Count());
    EXPECT_EQ(1ull, controlSlot.GetSectionCount());

    EXPECT_NO_ASSERT( controlSlot.UploadCacheOnInterface(); );

    EXPECT_EQ(false, controlSlot.IsEmpty());
    EXPECT_EQ(1ull, controlSlot.Count());
    EXPECT_EQ(1ull, controlSlot.GetSectionCount());
}
#endif