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

TEST_F(TestDrawListImpl, AddToListOne)
{
    DrawCommandSourceType commandSource = GetSourceDrawCommand();
    EXPECT_NO_ASSERT(
        m_DrawList->SetTemplate(commandSource);
    );
    Rynex::Ref<Rynex::MeshSingle> meshStatic = GetMeshSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetGeometry(meshStatic);
    );

    Rynex::Ref<Rynex::Material> materiel = GetMaterialSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetMateriel(materiel);
    );
    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );

    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );


    EXPECT_NO_ASSERT(
        InstanceSourceType instanceSource = GetSourceInstance(2);
        m_DrawList->Add(instanceSource);
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );
}

TEST_F(TestDrawListImpl, AddToListMultyInstances)
{
    DrawCommandSourceType commandSource = GetSourceDrawCommand();
    EXPECT_NO_ASSERT(
        m_DrawList->SetTemplate(commandSource);
    );
    Rynex::Ref<Rynex::MeshSingle> meshStatic = GetMeshSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetGeometry(meshStatic);
    );

    Rynex::Ref<Rynex::Material> materiel = GetMaterialSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetMateriel(materiel);
    );
    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );

    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );

    EXPECT_NO_ASSERT(
        InstanceSourceType instanceSource = GetSourceInstance(2);
        m_DrawList->Add(instanceSource);
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(1, m_DrawList->GetMostElementCount());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(1, m_DrawList->GetSlotCount());
    );

    EXPECT_NO_ASSERT(
        InstanceSourceType instanceSource = GetSourceInstance(50);
        m_DrawList->Add(instanceSource);
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(2, m_DrawList->GetMostElementCount());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(1, m_DrawList->GetSlotCount());
    );
}

TEST_F(TestDrawListImpl, AddToListMaxInstances)
{
    DrawCommandSourceType commandSource = GetSourceDrawCommand();
    EXPECT_NO_ASSERT(
        m_DrawList->SetTemplate(commandSource);
    );
    Rynex::Ref<Rynex::MeshSingle> meshStatic = GetMeshSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetGeometry(meshStatic);
    );

    Rynex::Ref<Rynex::Material> materiel = GetMaterialSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetMateriel(materiel);
    );
    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );

    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );

    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount ;
    for (int i = 0; i <  maxInstances;++i)
    {

        EXPECT_NO_ASSERT(
           InstanceSourceType instanceSource = GetSourceInstance(i);
           m_DrawList->Add(instanceSource);
        );
        EXPECT_NO_ASSERT(
            EXPECT_FALSE(m_DrawList->IsEmpty());
        );

    }
    EXPECT_NO_ASSERT(
        EXPECT_EQ(2, m_DrawList->GetSlotCount());
    );


}

TEST_F(TestDrawListImpl, AddToListDoubleAndHaflMaxInstances)
{
    DrawCommandSourceType commandSource = GetSourceDrawCommand();
    EXPECT_NO_ASSERT(
        m_DrawList->SetTemplate(commandSource);
    );
    Rynex::Ref<Rynex::MeshSingle> meshStatic = GetMeshSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetGeometry(meshStatic);
    );

    Rynex::Ref<Rynex::Material> materiel = GetMaterialSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetMateriel(materiel);
    );
    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );

    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );

    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount * 2 + Rynex::Controller::InstanceDefault::s_MaxElementCount / 2;
    for (int i = 0; i <  maxInstances;++i)
    {

        EXPECT_NO_ASSERT(
           InstanceSourceType instanceSource = GetSourceInstance(i);
           m_DrawList->Add(instanceSource);
        );
        EXPECT_NO_ASSERT(
            EXPECT_FALSE(m_DrawList->IsEmpty());
        );

    }
    EXPECT_NO_ASSERT(
        EXPECT_EQ(3, m_DrawList->GetSlotCount());
    );


}

TEST_F(TestDrawListImpl, AddToListOneDraw)
{
    DrawCommandSourceType commandSource = GetSourceDrawCommand();
    EXPECT_NO_ASSERT(
        m_DrawList->SetTemplate(commandSource);
    );
    Rynex::Ref<Rynex::MeshSingle> meshStatic = GetMeshSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetGeometry(meshStatic);
    );

    Rynex::Ref<Rynex::Material> materiel = GetMaterialSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetMateriel(materiel);
    );
    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );

    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );

    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount - 1;
    for (int i = 0; i < maxInstances;++i)
    {

        EXPECT_NO_ASSERT(
           InstanceSourceType instanceSource = GetSourceInstance(i);
           m_DrawList->Add(instanceSource);
        );
        EXPECT_NO_ASSERT(
            EXPECT_FALSE(m_DrawList->IsEmpty());
        );
        EXPECT_NO_ASSERT(
            EXPECT_EQ(1, m_DrawList->GetSlotCount());
        );
    }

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
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(shaderDrawResourceVec.empty());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(1,shaderDrawResourceVec.size());
    );
    EXPECT_NE(0, shaderDrawResourceVec.back().m_RenderMode);
    Rynex::DrawElementsIndirectCommand drawElementsIndirectCommandDefault;
    Rynex::ShaderDrawResource& shaderDrawResource = shaderDrawResourceVec.back();
    EXPECT_FALSE(shaderDrawResource.IsEmpty());
    EXPECT_FALSE(shaderDrawResource.m_DrawElement.IsEmpty());
    EXPECT_NE(nullptr, shaderDrawResource.m_VAO);
    EXPECT_NE(nullptr, shaderDrawResource.m_ShaderProgram);
    EXPECT_EQ(nullptr, shaderDrawResource.m_DrawBuffer);
    EXPECT_NE(nullptr, shaderDrawResource.GetBindTextureAtAs<Rynex::Texture>(0));
    EXPECT_NE(nullptr, shaderDrawResource.GetBindUniformAt(0));
    EXPECT_NE(nullptr, shaderDrawResource.GetBindUniformAt(1));
    EXPECT_NE(nullptr, shaderDrawResource.GetBindUniformAt(2));
}

TEST_F(TestDrawListImpl, AddToListOneDrawFullList)
{
    DrawCommandSourceType commandSource = GetSourceDrawCommand();
    EXPECT_NO_ASSERT(
        m_DrawList->SetTemplate(commandSource);
    );
    Rynex::Ref<Rynex::MeshSingle> meshStatic = GetMeshSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetGeometry(meshStatic);
    );

    Rynex::Ref<Rynex::Material> materiel = GetMaterialSingle();
    EXPECT_NO_ASSERT(
        m_DrawList->SetMateriel(materiel);
    );
    EXPECT_NO_ASSERT(
        EXPECT_TRUE(m_DrawList->IsEmpty());
    );

    EXPECT_NO_ASSERT(
        m_DrawList->SectionHotPath();
    );
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(m_DrawList->IsEmpty());
    );

    constexpr uint32_t maxInstances = Rynex::Controller::InstanceDefault::s_MaxElementCount;
    for (int i = 0; i <  maxInstances;++i)
    {

        EXPECT_NO_ASSERT(
           InstanceSourceType instanceSource = GetSourceInstance(i);
           m_DrawList->Add(instanceSource);
        );
        EXPECT_NO_ASSERT(
            EXPECT_FALSE(m_DrawList->IsEmpty());
        );

    }
    EXPECT_NO_ASSERT(
        EXPECT_EQ(2, m_DrawList->GetSlotCount());
    );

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
    EXPECT_NO_ASSERT(
        EXPECT_FALSE(shaderDrawResourceVec.empty());
    );
    EXPECT_NO_ASSERT(
        EXPECT_EQ(1,shaderDrawResourceVec.size());
    );

    Rynex::ShaderDrawResource& shaderDrawResource = shaderDrawResourceVec.back();
    EXPECT_FALSE(shaderDrawResource.IsEmpty());
    EXPECT_FALSE(shaderDrawResource.m_DrawElement.IsEmpty());
    EXPECT_NE(nullptr, shaderDrawResource.m_VAO);
    EXPECT_NE(nullptr, shaderDrawResource.m_ShaderProgram);
    EXPECT_EQ(nullptr, shaderDrawResource.m_DrawBuffer);
    EXPECT_NE(nullptr, shaderDrawResource.GetBindTextureAtAs<Rynex::Texture>(0));
    EXPECT_NE(nullptr, shaderDrawResource.GetBindUniformAt(0));
    EXPECT_NE(nullptr, shaderDrawResource.GetBindUniformAt(1));
    EXPECT_NE(nullptr, shaderDrawResource.GetBindUniformAt(2));
}