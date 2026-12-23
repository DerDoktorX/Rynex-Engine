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

    m_Cache = Rynex::CreateShared<Rynex::CachedBufferRegister>();
    m_Cache->ReservedRegisterGpuMaxGpuMemoryUsage(byteSize);
    m_Cache->SetFrame(0);

    Rynex::FileSystem::Path pathMesh("Engine-Resources/Editor-Assets/Models/Cube2.rystmesh");
    m_MeshStatic = Rynex::AssetManager::GetAsset<Rynex::MeshStatic>(pathMesh);
    m_DrawList = Rynex::CreateShared<DrawListType>();
}

void TestDrawListImpl::TearDown()
{
    RY_DESTROY_REF(m_MeshStatic);
    RY_DESTROY_REF(m_DrawList);
    RY_DESTROY_REF(m_Cache);
    TestApplicationSystem::TearDown();
}

Rynex::Shared<Rynex::MeshSingle> TestDrawListImpl::GetMeshSingle(const uint32_t meshIndex) const
{
    return GetMeshSingleFromMeshStatic(m_MeshStatic, meshIndex);
}

Rynex::Shared<Rynex::Material> TestDrawListImpl::GetMaterialSingle(uint32_t meshIndex) const
{
    Rynex::Shared<Rynex::MeshStatic> meshStatic;
    switch (meshIndex)
    {
    case 0:
        meshStatic = m_MeshStatic;
        break;
    case 1:
        Rynex::FileSystem::Path pathMesh("Engine-Resources/Editor-Assets/Models/Cube.rystmesh");
        meshStatic = Rynex::AssetManager::GetAsset<Rynex::MeshStatic>(pathMesh);
        meshIndex = 0;
        break;
    }
    return GetMaterialFromMeshStatic(meshStatic, meshIndex);
}

Rynex::Shared<Rynex::MeshSingle> TestDrawListImpl::GetMeshSingleFromMeshStatic(const Rynex::Shared<Rynex::MeshStatic>& meshStatic, const uint32_t indexMeshSingle)
{
    const Rynex::MeshStatic::SingleObjectMeshData& singleObjectMeshData = meshStatic->GetSingleObjectData(indexMeshSingle);
    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = singleObjectMeshData.m_MeshSingle;
    EXPECT_NE(nullptr, meshSingle);
    return meshSingle;
}

Rynex::Shared<Rynex::Material> TestDrawListImpl::GetMaterialFromMeshStatic(const Rynex::Shared<Rynex::MeshStatic>& meshStatic, const uint32_t indexMeshSingle)
{
    const Rynex::MeshStatic::SingleObjectMeshData& singleObjectMeshData = meshStatic->GetSingleObjectData(indexMeshSingle);
    const Rynex::Shared<Rynex::Material>& materiel = singleObjectMeshData.m_Material;
    EXPECT_NE(nullptr, materiel);
    return materiel;
}


TestDrawListImpl::InstanceSourceType TestDrawListImpl::GetSourceInstance(const int entityID)
{
    const InstanceSourceType source{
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

    Rynex::Shared<Rynex::UniformBuffer> uniformBuffer = Rynex::UniformBuffer::Create(
        &packege,
        sizeof(packege),
        layout,
        Rynex::BufferFlag::BufferFlagBit::Dynamic
    );
    const Rynex::FileSystem::Path shaderPath{ "Engine-Resources/Editor-Assets/shaders/InstenceMesh.glsl", Rynex::FileSystem::Path::Origin::Engine};
    const Rynex::Shared<Rynex::Shader> instanceShaderShade = Rynex::AssetManager::GetAsset<Rynex::Shader>(shaderPath);

    DrawCommandSourceType source{
        uniformBuffer,
        instanceShaderShade
    };
    return source;
}

Rynex::Shared<Rynex::VertexBuffer> TestDrawListImpl::GetInstanceVertexBuffer(const Rynex::ShaderDrawResource& shaderDrawResource)
{
    const std::vector<Rynex::VertexArray::VertexElements>& vertexElementVec = shaderDrawResource.m_VAO->GetVertexBuffers();
    constexpr uint32_t instanceBufferSlot = 3;
    const Rynex::VertexArray::VertexElements& vertexElement = vertexElementVec.at(instanceBufferSlot);
    return vertexElement.m_Buffer;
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

void TestDrawListImpl::CheckShaderDrawResourceFilledNoAssert(Rynex::ShaderDrawResource& shaderDrawResource, const uint32_t instanceCount, const Rynex::Shared<Rynex::MeshSingle>& meshSingle, const Rynex::Shared<Rynex::Material>& material)
{
    EXPECT_FALSE(shaderDrawResource.IsEmpty());
    EXPECT_FALSE(shaderDrawResource.m_DrawElement.IsEmpty());

    EXPECT_NE(0, shaderDrawResource.m_RenderMode);
    EXPECT_NE(nullptr, shaderDrawResource.m_VAO);

    const std::vector<Rynex::VertexArray::VertexElements>& vertexElementVec = shaderDrawResource.m_VAO->GetVertexBuffers();

    for (uint32_t i = 0; i < 3; i++)
    {
        const Rynex::Shared<Rynex::VertexBuffer>& vertexBufferGeometryMeshSingle = meshSingle->GetVertexAttributeBuffer(i);
        const Rynex::Shared<Rynex::VertexBuffer>& vertexBufferGeometryShaderDrawResource = vertexElementVec.at(i).m_Buffer;
        EXPECT_EQ(vertexBufferGeometryShaderDrawResource, vertexBufferGeometryMeshSingle);
    }

    EXPECT_EQ(0, shaderDrawResource.m_DrawElement.m_BaseVertex);

    const Rynex::Shared<Rynex::IndexBuffer>& indexBufferGeometryShaderDrawResource = shaderDrawResource.m_VAO->GetIndexBuffer();
    const Rynex::Shared<Rynex::IndexBuffer>& indexBufferGeometryMeshSingle = meshSingle->GetShadeIndexBuffer();
    const uint32_t indexBufferGeometryShaderDrawResourceCount = indexBufferGeometryShaderDrawResource->GetCount();
    EXPECT_EQ(indexBufferGeometryShaderDrawResource, indexBufferGeometryMeshSingle);
    EXPECT_EQ(indexBufferGeometryShaderDrawResourceCount, shaderDrawResource.m_DrawElement.m_IndexCount);
    EXPECT_EQ(0, shaderDrawResource.m_DrawElement.m_FirstIndex);

    const Rynex::VertexArray::VertexElements& vertexElementsInstanceShaderDrawResource = vertexElementVec.at(3);
    const Rynex::BufferLayout& layoutInstanceShaderDrawResource = vertexElementsInstanceShaderDrawResource.m_UseLayout;
    const Rynex::Shared<Rynex::VertexBuffer>& vertexBufferInstanceShaderDrawResource = vertexElementsInstanceShaderDrawResource.m_Buffer;
    EXPECT_NE(nullptr, vertexBufferInstanceShaderDrawResource);
    const uint32_t vertexBufferStride = layoutInstanceShaderDrawResource.GetStride();
    const uint32_t vertexBufferInstanceByteSize = vertexBufferInstanceShaderDrawResource->GetByteSize();
    const uint32_t vertexBufferInstanceCount = vertexBufferInstanceByteSize / vertexBufferStride;

    EXPECT_EQ(instanceCount, vertexBufferInstanceCount);
    EXPECT_EQ(instanceCount, shaderDrawResource.m_DrawElement.m_InstancesCount);
    EXPECT_EQ(0, shaderDrawResource.m_DrawElement.m_BaseInstance);

    EXPECT_NE(nullptr, shaderDrawResource.m_ShaderProgram);
    EXPECT_EQ(nullptr, shaderDrawResource.m_DrawBuffer);
    EXPECT_NE(nullptr, shaderDrawResource.GetBindUniformAt(0));

    const Rynex::Shared<Rynex::UniformBuffer>& uniformBufferMateriel = material->GetMaterielUniformBuffer();
    const Rynex::Shared<Rynex::Texture>& textureMateriel = material->GetAlbedoTextures();
    EXPECT_EQ(textureMateriel, shaderDrawResource.GetBindTextureAtAs<Rynex::Texture>(0));
    EXPECT_EQ(uniformBufferMateriel, shaderDrawResource.GetBindUniformAt(2));
}

void TestDrawListImpl::SetupMaterielNoAssert(const uint32_t meshIndex)
{
    Rynex::Shared<Rynex::Material> materiel = GetMaterialSingle(meshIndex);
    EXPECT_NO_ASSERT(
        m_DrawList->SetMateriel(materiel);
    );
}

void TestDrawListImpl::SetupGeometryNoAssert(const uint32_t meshIndex)
{
    Rynex::Shared<Rynex::MeshSingle> meshSingle = GetMeshSingle(meshIndex);
    EXPECT_NO_ASSERT(
        m_DrawList->SetGeometry(meshSingle);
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
    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    SetupGeometryNoAssert();
    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );
}

void TestDrawListImpl::SetupInstancesNoAssert(const uint32_t count, const int entityIdMultiply) const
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

void TestDrawListImpl::CheckDrawListSlotCountNoAssert(const uint32_t slot) const
{
    EXPECT_NO_ASSERT(
        EXPECT_EQ(slot, m_DrawList->GetSlotCount());
    );
}

void TestDrawListImpl::CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(const uint32_t slot, const uint32_t mostElementCount, const uint32_t smallestElementCount) const
{
    CheckDrawListSlotCountNoAssert(slot);
    EXPECT_NO_ASSERT(
        EXPECT_EQ(mostElementCount, m_DrawList->GetMostElementCount());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(smallestElementCount, m_DrawList->GetSmallestElementCount());
    );
}

void TestDrawListImpl::CheckFlushCommandShaderDrawResourceFilledNoAssert(uint32_t shaderDrawResourceCount) const
{

    std::vector<Rynex::ShaderDrawResource> shaderDrawResourceVec = GetShaderDrawResourceVecFromFlushCommand(shaderDrawResourceCount);
    if (shaderDrawResourceVec.empty())
        return;

    const Rynex::Shared<Rynex::VertexBuffer> instanceVertexBufferCompare = GetInstanceVertexBuffer(shaderDrawResourceVec.front());

    for (Rynex::ShaderDrawResource& shaderDrawResourceA : shaderDrawResourceVec)
    {
        const Rynex::Shared<Rynex::VertexBuffer> instanceVertexBufferA = GetInstanceVertexBuffer(shaderDrawResourceA);
        uint32_t instanceVertexBufferCount = 0;

        for (Rynex::ShaderDrawResource& shaderDrawResourceB : shaderDrawResourceVec)
        {
            const Rynex::Shared<Rynex::VertexBuffer> instanceVertexBufferB = GetInstanceVertexBuffer(shaderDrawResourceB);
            if(instanceVertexBufferA == instanceVertexBufferB)
                instanceVertexBufferCount++;

            RY_CORE_TRACE("VertexBuffer A (id: {}) / VertexBuffer B (id: {}) ", instanceVertexBufferA->GetRenderID(), instanceVertexBufferB->GetRenderID());
            EXPECT_LE(instanceVertexBufferCount, 1);
        }
        CheckShaderDrawResourceFilledNoAssert(shaderDrawResourceA);
    }

}

std::vector<Rynex::ShaderDrawResource> TestDrawListImpl::GetShaderDrawResourceVecFromFlushCommand(uint32_t shaderDrawResourceCount) const
{
    std::vector<Rynex::ShaderDrawResource> shaderDrawResourceVec;
    Rynex::CachedBufferRegister& cachedBufferRegister = *m_Cache;

    EXPECT_NO_ASSERT(
        EXPECT_TRUE(shaderDrawResourceVec.empty());
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );
    EXPECT_NO_ASSERT(
        m_DrawList->FlushCommands(shaderDrawResourceVec, cachedBufferRegister);
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );

    EXPECT_NO_ASSERT(
        EXPECT_EQ(0 == shaderDrawResourceCount, shaderDrawResourceVec.empty());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(shaderDrawResourceCount, shaderDrawResourceVec.size());
    );
    return shaderDrawResourceVec;
}

void TestDrawListImpl::CheckFlushCommandShaderDrawResourceFilledNoAssert(const std::initializer_list<ExpectedRenderShaderDrawResource> list) const
{
    const uint32_t count = list.size();
    std::vector<Rynex::ShaderDrawResource> shaderDrawResourceVec = GetShaderDrawResourceVecFromFlushCommand(count);

    if (shaderDrawResourceVec.size() != count)
        return;

    for (uint32_t i = 0; i < count; i++)
    {
        const ExpectedRenderShaderDrawResource& expectedRenderShaderDrawResource = list.data()[i];
        Rynex::ShaderDrawResource& shaderDrawResource = shaderDrawResourceVec.at(i);
        const uint32_t instanceCount = expectedRenderShaderDrawResource.m_InstanceCount;
        const Rynex::Shared<Rynex::MeshSingle>& meshSingle = expectedRenderShaderDrawResource.m_MeshSingle;
        const Rynex::Shared<Rynex::Material>& material = expectedRenderShaderDrawResource.m_Material;
        CheckShaderDrawResourceFilledNoAssert(shaderDrawResource, instanceCount, meshSingle, material);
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

    const Rynex::Shared<Rynex::MeshSingle>& meshSingle = GetMeshSingle();
    const Rynex::Shared<Rynex::Material>& materialSingle = GetMaterialSingle();

    CheckShaderDrawResourceFilledNoAssert(shaderDrawResourceVec.at(0), maxInstances, meshSingle, materialSingle);
    CheckShaderDrawResourceFilledNoAssert(shaderDrawResourceVec.at(1), maxInstances, meshSingle, materialSingle);
    CheckShaderDrawResourceFilledNoAssert(shaderDrawResourceVec.at(2), halfInstances, meshSingle, materialSingle);

    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(3,halfInstances,1);
}

TEST_F(TestDrawListImpl, AddToListTwoDrawCalls)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    constexpr uint32_t halfInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount / 2;
    constexpr uint32_t instanceCount = maxInstances + halfInstances;
    SetupAllNoAssert();
    SetupInstancesNoAssert(instanceCount,0);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,250,0);
    CheckFlushCommandShaderDrawResourceFilledNoAssert(2u);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2, 250,1);
}

TEST_F(TestDrawListImpl, AddToListFourDrawCalls)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;

    constexpr uint32_t instanceCount = maxInstances * 4;
    SetupAllNoAssert();
    SetupInstancesNoAssert(instanceCount,0);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(5,1,0);
    CheckFlushCommandShaderDrawResourceFilledNoAssert(4u);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(5, 1,0);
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

TEST_F(TestDrawListImpl, AddWitheOutAnySetub)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    EXPECT_ASSERT(
          InstanceSourceType instanceSource = GetSourceInstance(7);
          m_DrawList->Add(instanceSource);
    );
    CheckDrawListSlotCountNoAssert(0);
}

TEST_F(TestDrawListImpl, AddWitheOutSectionHotPath)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    SetupCommandSourceNoAssert();
    SetupMaterielNoAssert();
    EXPECT_NO_ASSERT(
            EXPECT_TRUE(m_DrawList->IsEmpty());
        );
    SetupGeometryNoAssert();

    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    EXPECT_ASSERT(
          InstanceSourceType instanceSource = GetSourceInstance(7);
          m_DrawList->Add(instanceSource);
    );
    CheckDrawListSlotCountNoAssert(0);
}


TEST_F(TestDrawListImpl, AddWitheSectionHotPathAsSetub)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );

    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    EXPECT_ASSERT(
          InstanceSourceType instanceSource = GetSourceInstance(7);
          m_DrawList->Add(instanceSource);
    );
    CheckDrawListSlotCountNoAssert(0);
}


TEST_F(TestDrawListImpl, SectionHotPathIncompletSetubMissingGeometry)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);

    SetupMaterielNoAssert();

    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);

    EXPECT_ASSERT(
        m_DrawList->SectionHotPath();
    );
}


TEST_F(TestDrawListImpl, SectionHotPathIncompletSetubMissingMateriel)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    SetupGeometryNoAssert();
    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    EXPECT_ASSERT(
        m_DrawList->SectionHotPath();
    );
}

TEST_F(TestDrawListImpl, SetubEmptyGeometrySourceData)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    Rynex::Shared<Rynex::MeshSingle> meshStatic = nullptr;
    EXPECT_ASSERT(
        m_DrawList->SetGeometry(meshStatic);
    );
}

TEST_F(TestDrawListImpl, SetubEmptyMaterielSourceData)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    Rynex::Shared<Rynex::Material> material = nullptr;
    EXPECT_ASSERT(
        m_DrawList->SetMateriel(material);
    );
}

TEST_F(TestDrawListImpl, SetubEmptyComandSourceData)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    DrawCommandSourceType source;
    EXPECT_ASSERT(
        m_DrawList->SetTemplate(source);
    );
}

TEST_F(TestDrawListImpl, SetubEmptyCommandSourceShaderData)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    DrawCommandSourceType source = GetSourceDrawCommand();
    source.m_Shader = nullptr;
    EXPECT_ASSERT(
        m_DrawList->SetTemplate(source);
    );
}

TEST_F(TestDrawListImpl, SetubEmptyCommandSourceCameraData)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    DrawCommandSourceType source = GetSourceDrawCommand();
    source.m_Camera = nullptr;
    EXPECT_ASSERT(
        m_DrawList->SetTemplate(source);
    );
}
TEST_F(TestDrawListImpl, SetubEmptyInstanceSourceData)
{
    SetupAllNoAssert();

    EXPECT_ASSERT(
       InstanceSourceType instanceSource = GetSourceInstance(0);
       instanceSource.m_Transform = glm::mat4(
           0.0f, 0.0f,0.0f, 0.0f,
           0.0f, 0.0f,0.0f, 0.0f,
           0.0f, 0.0f,0.0f, 0.0f,
           0.0f, 0.0f,0.0f, 0.0f
        );
       m_DrawList->Add(instanceSource);
    );
}


TEST_F(TestDrawListImpl, SetubCommandSourceDataTwice)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    DrawCommandSourceType source = GetSourceDrawCommand();

    EXPECT_NO_ASSERT(
        m_DrawList->SetTemplate(source);
    );
    CheckDrawListSlotCountNoAssert(0);
    EXPECT_NO_ASSERT(
        m_DrawList->SetTemplate(source);
    );
}

TEST_F(TestDrawListImpl, SetubMaterielSourceDataTwice)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    SetupMaterielNoAssert();
    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    SetupMaterielNoAssert();
    EXPECT_NO_ASSERT(
            EXPECT_TRUE(m_DrawList->IsEmpty());
        );

}

TEST_F(TestDrawListImpl, SetubGeomtrySourceDataTwice)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    Rynex::Shared<Rynex::MeshSingle> meshSingle = GetMeshSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetGeometry(meshSingle);
    );
    EXPECT_NO_ASSERT(
        m_DrawList->SetGeometry(meshSingle);
    );
    CheckDrawListSlotCountNoAssert(0);

}


TEST_F(TestDrawListImpl, FlushComandWithOutAnythingSetub)
{
    std::vector<Rynex::ShaderDrawResource> shaderDrawResourceVec;
    Rynex::CachedBufferRegister& cachedBufferRegister = *m_Cache;

    EXPECT_NO_ASSERT(
      EXPECT_TRUE(shaderDrawResourceVec.empty());
    );

    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );

    EXPECT_NO_ASSERT(
        m_DrawList->FlushCommands(shaderDrawResourceVec, cachedBufferRegister);
    );

    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );

    EXPECT_NO_ASSERT(
      EXPECT_TRUE(shaderDrawResourceVec.empty());
    );
}

TEST_F(TestDrawListImpl, FlushComandWithMissingCommandSetub)
{
    std::vector<Rynex::ShaderDrawResource> shaderDrawResourceVec;
    Rynex::CachedBufferRegister& cachedBufferRegister = *m_Cache;

    SetupMaterielNoAssert();
    EXPECT_NO_ASSERT(
            EXPECT_TRUE(m_DrawList->IsEmpty());
        );
    SetupGeometryNoAssert();
    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );

    EXPECT_NO_ASSERT(
          InstanceSourceType instanceSource = GetSourceInstance(7);
          m_DrawList->Add(instanceSource);
    );
    EXPECT_NO_ASSERT(
      EXPECT_TRUE(shaderDrawResourceVec.empty());
    );

    EXPECT_NO_ASSERT(
       EXPECT_FALSE(m_DrawList->IsEmpty());
    );

    EXPECT_ASSERT(
        m_DrawList->FlushCommands(shaderDrawResourceVec, cachedBufferRegister);
    );
}


TEST_F(TestDrawListImpl, GetMostElementCountNoSection)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    EXPECT_ASSERT(
       EXPECT_EQ(0, m_DrawList->GetMostElementCount());
    );
}

TEST_F(TestDrawListImpl, GetSmallestElementCountNoSection)
{
    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    EXPECT_ASSERT(
       EXPECT_EQ(0, m_DrawList->GetSmallestElementCount());
    );
}

TEST_F(TestDrawListImpl, GetMostElementCountAfterCleard)
{
    constexpr uint32_t halfInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount / 2;
    SetupAllNoAssert();

    SetupInstancesNoAssert(halfInstances,2);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,halfInstances,0);
    CheckFlushCommandShaderDrawResourceFilledNoAssert(1u);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,halfInstances,1);

    m_DrawList->Clear();

    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    EXPECT_ASSERT(
       EXPECT_EQ(0, m_DrawList->GetMostElementCount());
    );
}

TEST_F(TestDrawListImpl, GetSmallestElementCountAfterCleard)
{
    constexpr uint32_t halfInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount / 2;
    SetupAllNoAssert();

    SetupInstancesNoAssert(halfInstances,2);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,halfInstances,0);
    CheckFlushCommandShaderDrawResourceFilledNoAssert(1u);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,halfInstances,1);

    m_DrawList->Clear();


    EXPECT_NO_ASSERT(
       EXPECT_TRUE(m_DrawList->IsEmpty());
    );
    CheckDrawListSlotCountNoAssert(0);
    EXPECT_ASSERT(
       EXPECT_EQ(0, m_DrawList->GetSmallestElementCount());
    );
}

TEST_F(TestDrawListImpl, AddToListOneDrawChangeGeometry)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    constexpr uint32_t countInstancesA = maxInstances / 2;
    constexpr uint32_t countInstancesB = countInstancesA / 2;
    SetupAllNoAssert();


    SetupInstancesNoAssert(countInstancesA, 3);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);



    SetupGeometryNoAssert(1);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);

    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,1,0);

    SetupInstancesNoAssert(countInstancesB, 2);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,countInstancesB,0);

    CheckFlushCommandShaderDrawResourceFilledNoAssert({
        ExpectedRenderShaderDrawResource{
            GetMeshSingle(0),
            GetMaterialSingle(0),
            countInstancesA
        }
        , ExpectedRenderShaderDrawResource{
            GetMeshSingle(1),
            GetMaterialSingle(0),
            countInstancesB
        }
    });
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,countInstancesB,1);
}

TEST_F(TestDrawListImpl, CacheOverFlowByOnlyOneByte_SecoundDrawCall)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    constexpr uint32_t countInstancesA = maxInstances / 2;
    constexpr uint32_t countInstancesB = countInstancesA / 2;
    using InstanceElementType = Rynex::Controller::InstanceDefault::Policy::Element;
    constexpr uint32_t expectedInstanceBufferSizeB = sizeof(InstanceElementType) * (countInstancesB + countInstancesA) - 1u;
    m_Cache->ReservedRegisterGpuMaxGpuMemoryUsage(expectedInstanceBufferSizeB);
    SetupAllNoAssert();

    SetupInstancesNoAssert(countInstancesA, 3);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);

    SetupGeometryNoAssert(1);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);

    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,1,0);

    SetupInstancesNoAssert(countInstancesB, 2);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,countInstancesB,0);

    CheckFlushCommandShaderDrawResourceFilledNoAssert({
        ExpectedRenderShaderDrawResource{
            GetMeshSingle(0),
            GetMaterialSingle(0),
            countInstancesA
        }
    });
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,countInstancesB,1);
}

TEST_F(TestDrawListImpl, CacheOverFlowByOnlyOneByte_FirstDrawCall)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    constexpr uint32_t countInstancesA = maxInstances / 2;
    constexpr uint32_t countInstancesB = countInstancesA / 2;
    using InstanceElementType = Rynex::Controller::InstanceDefault::Policy::Element;
    constexpr uint32_t expectedInstanceBufferSizeA = sizeof(InstanceElementType) * countInstancesA - 1;
    m_Cache->ReservedRegisterGpuMaxGpuMemoryUsage(expectedInstanceBufferSizeA);
    SetupAllNoAssert();

    SetupInstancesNoAssert(countInstancesA, 3);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);

    SetupGeometryNoAssert(1);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);

    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,1,0);

    SetupInstancesNoAssert(countInstancesB, 2);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,countInstancesB,0);

    CheckFlushCommandShaderDrawResourceFilledNoAssert({
        ExpectedRenderShaderDrawResource{
            GetMeshSingle(1),
            GetMaterialSingle(0),
            countInstancesB
        }
    });
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,countInstancesB,1);
}




TEST_F(TestDrawListImpl, AddToListOneDrawChangeMateriel)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    constexpr uint32_t countInstancesA = maxInstances / 2;
    constexpr uint32_t countInstancesB = countInstancesA / 2;
    SetupAllNoAssert();


    SetupInstancesNoAssert(countInstancesA, 3);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);



    SetupMaterielNoAssert(1);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);

    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,1,0);

    SetupInstancesNoAssert(countInstancesB, 2);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,countInstancesB,0);

    CheckFlushCommandShaderDrawResourceFilledNoAssert({
        ExpectedRenderShaderDrawResource{
            GetMeshSingle(0),
            GetMaterialSingle(0),
            countInstancesA
        }
        , ExpectedRenderShaderDrawResource{
            GetMeshSingle(0),
            GetMaterialSingle(1),
            countInstancesB
        }
    });
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,countInstancesB,1);
}

TEST_F(TestDrawListImpl, AddToListOneDrawChangeGeomtryAndMateriel)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    constexpr uint32_t countInstancesA = maxInstances / 2;
    constexpr uint32_t countInstancesB = countInstancesA / 2;
    SetupAllNoAssert();


    SetupInstancesNoAssert(countInstancesA, 3);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);



    SetupMaterielNoAssert(1);
    SetupGeometryNoAssert(1);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);

    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,1,0);

    SetupInstancesNoAssert(countInstancesB, 2);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,countInstancesB,0);

    CheckFlushCommandShaderDrawResourceFilledNoAssert({
        ExpectedRenderShaderDrawResource{
            GetMeshSingle(0),
            GetMaterialSingle(0),
            countInstancesA
        }
        , ExpectedRenderShaderDrawResource{
            GetMeshSingle(1),
            GetMaterialSingle(1),
            countInstancesB
        }
    });
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(2,countInstancesB,1);
}

TEST_F(TestDrawListImpl, AddToListOneDrawChangeGeomtryAndMaterielWithOutSectionHotPath)
{
    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    constexpr uint32_t countInstancesA = maxInstances / 2;
    constexpr uint32_t countInstancesB = countInstancesA / 2;
    constexpr uint32_t countInstances = countInstancesA + countInstancesB;
    SetupAllNoAssert();


    SetupInstancesNoAssert(countInstancesA, 3);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);



    SetupMaterielNoAssert(1);
    SetupGeometryNoAssert(1);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesA,0);


    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,1,0);

    SetupInstancesNoAssert(countInstancesB, 2);
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstances,0);

    CheckFlushCommandShaderDrawResourceFilledNoAssert({
        ExpectedRenderShaderDrawResource{
            GetMeshSingle(0),
            GetMaterialSingle(0),
            countInstances
        }
    });
    CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(1,countInstancesB,1);
}


