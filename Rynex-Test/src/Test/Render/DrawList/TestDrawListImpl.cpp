#pragma once
// TestDrawListImpl created in Project Rynex-Rendering on 05/12/2026.
#include <rypch.h>
#include "TestDrawListImpl.h"

#include <Rynex/Asset/Base/AssetManager.h>
#include <Rynex/Renderer/Rendering/Renderer.h>
#include <Rynex/Scene/Components.h>
#include <Rynex/Scene/ScenenCamera.h>

void TestDrawListImpl::SetUp()
{
    TestApplicationSystem::SetUp();
    constexpr size_t byteSize = 1E9; // 1 gigabyte = 1 * 10^9

    m_Cache = Rynex::CreateRef<Rynex::CachedBufferRegister>();
    m_Cache->ReservedRegisterGpuMaxGpuMemoryUsage(byteSize);
    m_Cache->SetFrame(0);

    Rynex::FileSystem::Path pathMesh("Engine-Resources/Editor-Assets/Models/Cube.rystmesh");
    m_MeshStatic = Rynex::AssetManager::GetAsset<Rynex::MeshStatic>(pathMesh);
    m_DrawList = Rynex::CreateRef<DrawListType>();
}

void TestDrawListImpl::TearDown()
{
    RY_DESTROY_REF(m_MeshStatic);
    RY_DESTROY_REF(m_DrawList);
    RY_DESTROY_REF(m_Cache);
    TestApplicationSystem::TearDown();
}

const Rynex::Ref<Rynex::MeshSingle>& TestDrawListImpl::GetMeshSingle() const
{
    const uint32_t count = m_MeshStatic->GetSingleMeshObjectCount();
    EXPECT_EQ(1u, count);
    const Rynex::MeshStatic::SingleObjectMeshData& singleObjectMeshData = m_MeshStatic->GetSingleObjectData(0);
    const Rynex::Ref<Rynex::MeshSingle>& meshSingle = singleObjectMeshData.m_MeshSingle;
    EXPECT_NE(nullptr, meshSingle);
    return meshSingle;
}

const Rynex::Ref<Rynex::Material>& TestDrawListImpl::GetMaterialSingle() const
{
    const uint32_t count = m_MeshStatic->GetSingleMeshObjectCount();
    EXPECT_EQ(1u, count);
    const Rynex::MeshStatic::SingleObjectMeshData& singleObjectMeshData = m_MeshStatic->GetSingleObjectData(0);
    const Rynex::Ref<Rynex::Material>& materiel = singleObjectMeshData.m_Material;
    EXPECT_NE(nullptr, materiel);
    return materiel;
}

TestDrawListImpl::InstanceSourceType TestDrawListImpl::GetSourceInstance(int entityID)
{
    InstanceSourceType source{
        glm::mat4{ 1.0f }, entityID, 0, 0, 0
    };
    return source;
}

TestDrawListImpl::DrawCommandSourceType TestDrawListImpl::GetSourceDrawCommand()
{
    constexpr float verticalFov = 0.75f;
    constexpr float nearClip = 0.125f;
    constexpr float farClip = 100.0f;
    constexpr glm::vec3 position = glm::vec3{ 0.0f, 0.0f, 0.0f };
    Rynex::SceneCamera sceneCamera{};
    sceneCamera.SetPerspective(verticalFov, nearClip, farClip);
    const glm::mat4 projectionMatrix = sceneCamera.GetProjection();

    const glm::mat4 modelMatrix = Rynex::TransformComponent{ position }.GetTransform();
    const glm::mat4 viewMatrix = glm::inverse(modelMatrix);
    const glm::mat4 viewProjectionMatrix = projectionMatrix * viewMatrix;
    const glm::vec4 forward = glm::vec4{ Rynex::Math::CalculateDirectionVectorFromViewMatrix(viewMatrix), 0.0f };
    const glm::vec4& positone = modelMatrix[3];
    Rynex::CameraPackege packege{
        viewMatrix,
        projectionMatrix,
        viewProjectionMatrix,
        positone,
        forward
    };
    Rynex::BufferLayout layout{
        {
            Rynex::BufferElement{ Rynex::SDT::Float4x4,"viewMatrix" },
            Rynex::BufferElement{ Rynex::SDT::Float4x4,"projectionMatrix" },
            Rynex::BufferElement{ Rynex::SDT::Float4x4,"viewProjectionMatrix" },
            Rynex::BufferElement{ Rynex::SDT::Float4x4,"forward" }
        }
    };

    Rynex::Ref<Rynex::UniformBuffer> uniformBuffer = Rynex::UniformBuffer::Create(
        &packege,
        sizeof(packege),
        layout,
        Rynex::BufferFlag::BufferFlagBit::Dynamic
    );
    const Rynex::FileSystem::Path shaderPath{ "Engine-Resources/Editor-Assets/shaders/InstenceMesh.glsl", Rynex::FileSystem::Path::Origin::Engine};
    const Rynex::Ref<Rynex::Shader> instanceShaderShade = Rynex::AssetManager::GetAsset<Rynex::Shader>(shaderPath);

    DrawCommandSourceType source{
        uniformBuffer,
        instanceShaderShade
    };
    return source;
}

void TestDrawListImpl::CheckShaderDrawResourceFilledNoAssert(Rynex::ShaderDrawResource& shaderDrawResource)
{
    EXPECT_FALSE(shaderDrawResource.IsEmpty());
    EXPECT_FALSE(shaderDrawResource.m_DrawElement.IsEmpty());
    EXPECT_NE(0, shaderDrawResource.m_RenderMode);
    EXPECT_NE(nullptr, shaderDrawResource.m_VAO);
    EXPECT_NE(nullptr, shaderDrawResource.m_ShaderProgram);
    EXPECT_EQ(nullptr, shaderDrawResource.m_DrawBuffer);
    EXPECT_NE(nullptr, shaderDrawResource.GetBindTextureAtAs<Rynex::Texture>(0));
    EXPECT_NE(nullptr, shaderDrawResource.GetBindUniformAt(0));
    EXPECT_NE(nullptr, shaderDrawResource.GetBindUniformAt(2));
}

void TestDrawListImpl::SetupMaterielNoAssert()
{
    Rynex::Ref<Rynex::Material> materiel = GetMaterialSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetMateriel(materiel);
    );
    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );
}

void TestDrawListImpl::SetupGeometryNoAssert()
{
    Rynex::Ref<Rynex::MeshSingle> meshStatic = GetMeshSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetGeometry(meshStatic);
    );
}

void TestDrawListImpl::SetupCommandSourceNoAssert()
{
    DrawCommandSourceType commandSource = GetSourceDrawCommand();
    EXPECT_NO_ASSERT(
        m_DrawList->SetTemplate(commandSource);
    );
}

void TestDrawListImpl::SetupAllNoAssert()
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    SetupCommandSourceNoAssert();
    SetupMaterielNoAssert();
    SetupGeometryNoAssert();
    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );
}

void TestDrawListImpl::SetupInstancesNoAssert(const uint32_t count, const int entityIdMultiply)
{
    for (int i = 0; i <  count;++i)
    {
        const int entityId = (i+1) * entityIdMultiply;
        EXPECT_NO_ASSERT(
           InstanceSourceType instanceSource = GetSourceInstance(entityId);
           m_DrawList->Add(instanceSource);
        );
        EXPECT_NO_ASSERT(
            EXPECT_FALSE(m_DrawList->IsEmpty());
        );
    }
}

void TestDrawListImpl::CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(const uint32_t slot, const uint32_t mostElementCount, const uint32_t smallestElementCount)
{
    EXPECT_NO_ASSERT(
        EXPECT_EQ(slot, m_DrawList->GetSlotCount());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(mostElementCount, m_DrawList->GetMostElementCount());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(smallestElementCount, m_DrawList->GetSmallestElementCount());
    );
}

void TestDrawListImpl::CheckFlushCommandShaderDrawResourceFilledNoAssert(uint32_t shaderDrawResourceCount)
{
    std::vector<Rynex::ShaderDrawResource> shaderDrawResourceVec;
    Rynex::CachedBufferRegister& cachedBufferRegister = *m_Cache;

    EXPECT_NO_ASSERT(
        EXPECT_TRUE(shaderDrawResourceVec.empty());
    );

    EXPECT_NO_ASSERT(
        m_DrawList->FlushCommands(shaderDrawResourceVec, cachedBufferRegister);
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );
    const bool empty = 0 == shaderDrawResourceCount;
    EXPECT_NO_ASSERT(
        EXPECT_EQ(empty, shaderDrawResourceVec.empty());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(shaderDrawResourceCount, shaderDrawResourceVec.size());
    );

    for (Rynex::ShaderDrawResource& shaderDrawResource : shaderDrawResourceVec)
    {
        CheckShaderDrawResourceFilledNoAssert(shaderDrawResource);
    }
}


TEST_F(TestDrawListImpl, AddToListOne)
{
    SetupAllNoAssert();

    SetupInstancesNoAssert(1,20);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,1,0);

    CheckFlushCommandShaderDrawResourceFilledNoAssert(1u);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,1,1);

}

TEST_F(TestDrawListImpl, AddToListMultyInstances)
{
    SetupAllNoAssert();

    SetupInstancesNoAssert(1,20);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,1,0);

    SetupInstancesNoAssert(1,50);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,2,0);

    CheckFlushCommandShaderDrawResourceFilledNoAssert(1u);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,2,1);
}

TEST_F(TestDrawListImpl, AddToListMaxInstances)
{
    SetupAllNoAssert();

    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount - 1;
    SetupInstancesNoAssert(maxInstances,3);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,maxInstances,0);
    CheckFlushCommandShaderDrawResourceFilledNoAssert(1u);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1, maxInstances,1);
}

TEST_F(TestDrawListImpl, AddToListDoubleAndHaflMaxInstances)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    constexpr uint32_t halfInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount / 2;
    constexpr uint32_t instanceCount = maxInstances * 2 + halfInstances;
    SetupAllNoAssert();

    SetupInstancesNoAssert(instanceCount,1);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(3,halfInstances,0);
    std::vector<Rynex::ShaderDrawResource> shaderDrawResourceVec;
    Rynex::CachedBufferRegister& cachedBufferRegister = *m_Cache;

    EXPECT_NO_ASSERT(
        EXPECT_TRUE(shaderDrawResourceVec.empty());
    );

    EXPECT_NO_ASSERT(
        m_DrawList->FlushCommands(shaderDrawResourceVec, cachedBufferRegister);
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );
    constexpr uint32_t shaderDrawResourceCount = 3;
    const bool empty = 0 == shaderDrawResourceCount;
    EXPECT_NO_ASSERT(
        EXPECT_EQ(empty, shaderDrawResourceVec.empty());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(shaderDrawResourceCount, shaderDrawResourceVec.size());
    );


    CheckShaderDrawResourceFilledNoAssert(shaderDrawResourceVec.at(0));
    EXPECT_EQ(shaderDrawResourceVec.at(0).m_DrawElement.m_InstancesCount, maxInstances);
    CheckShaderDrawResourceFilledNoAssert(shaderDrawResourceVec.at(1));
    EXPECT_EQ(shaderDrawResourceVec.at(1).m_DrawElement.m_InstancesCount, maxInstances);
    CheckShaderDrawResourceFilledNoAssert(shaderDrawResourceVec.at(2));
    EXPECT_EQ(shaderDrawResourceVec.at(2).m_DrawElement.m_InstancesCount, halfInstances);

    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(3,halfInstances,1);
}

TEST_F(TestDrawListImpl, AddToListOneDraw)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount - 1;
    SetupAllNoAssert();

    SetupInstancesNoAssert(maxInstances,20);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,maxInstances,0);
    CheckFlushCommandShaderDrawResourceFilledNoAssert(1u);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,maxInstances,1);

}

TEST_F(TestDrawListImpl, AddToListOneDrawFullList)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    SetupAllNoAssert();

    SetupInstancesNoAssert(maxInstances,4);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,1,0);
    CheckFlushCommandShaderDrawResourceFilledNoAssert(1u);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,1,0);
}

TEST_F(TestDrawListImpl, AddToListOneDrawFull)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    SetupAllNoAssert();

    SetupInstancesNoAssert(maxInstances,4);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,1,0);
    CheckFlushCommandShaderDrawResourceFilledNoAssert(1u);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,1,0);
}