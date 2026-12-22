#pragma once
// TestDrawListImpl created in Project Rynex-Rendering on 05/12/2026.
#include <Rynex/Renderer/DrawList/DrawListImpl.h>
#include <Test/Core/TestApplicationSystem.h>

#include <Rynex/Renderer/DrawList/Controller/Geometry/MeshGeometry.h>
#include <Rynex/Renderer/DrawList/Controller/Materiel/SingleMaterial.h>
#include <Rynex/Renderer/DrawList/Controller/Command/DefaultCommand.h>
#include <Rynex/Renderer/DrawList/Controller/Instance/InstanceVertex.h>


class TestDrawListImpl : public TestApplicationSystem
{
protected:
    struct ExpectedRenderShaderDrawResource
    {
        Rynex::Shared<Rynex::MeshSingle> m_MeshSingle;
        Rynex::Shared<Rynex::Material> m_Material;
        uint32_t m_InstanceCount;

        ExpectedRenderShaderDrawResource(const Rynex::Shared<Rynex::MeshSingle>& meshSingle, const Rynex::Shared<Rynex::Material>& material, const uint32_t instanceCount)
            : m_MeshSingle(meshSingle)
            , m_Material(material)
            , m_InstanceCount(instanceCount)
        {
        }
    };
    using InstanceControllerType    = Rynex::Controller::InstanceDefault::DefaultController;
    using InstanceSourceType        = InstanceControllerType::Source;

    using MaterialControllerType    = Rynex::Controller::MaterielDefault::DefaultController;
    using GeometryControllerType    = Rynex::Controller::GeometryDefault::DefaultController;

    using DrawCommandControllerType = Rynex::Controller::CommandDefault::DefaultController;
    using DrawCommandSourceType     = DrawCommandControllerType::Source;

    using DrawListType = Rynex::DrawListImpl<InstanceControllerType, GeometryControllerType, MaterialControllerType, DrawCommandControllerType>;


    [[nodiscard]] Rynex::Shared<Rynex::MeshSingle> GetMeshSingle(uint32_t meshIndex = 0) const;
    [[nodiscard]] Rynex::Shared<Rynex::Material> GetMaterialSingle(uint32_t meshIndex = 0) const;
    static Rynex::Shared<Rynex::Material> GetMaterialFromMeshStatic(const Rynex::Shared<Rynex::MeshStatic>& meshStatic, uint32_t indexMeshSingle);
    static Rynex::Shared<Rynex::MeshSingle> GetMeshSingleFromMeshStatic(const Rynex::Shared<Rynex::MeshStatic>& meshStatic, uint32_t indexMeshSingle);
    static InstanceSourceType GetSourceInstance(int entityID) ;
    static DrawCommandSourceType GetSourceDrawCommand();
    static Rynex::Shared<Rynex::VertexBuffer> GetInstanceVertexBuffer(const Rynex::ShaderDrawResource& shaderDrawResource) ;
    static void CheckShaderDrawResourceFilledNoAssert(Rynex::ShaderDrawResource& shaderDrawResource);
    static void CheckShaderDrawResourceFilledNoAssert(Rynex::ShaderDrawResource& shaderDrawResource, uint32_t instanceCount, const Rynex::Shared<Rynex::MeshSingle>& meshSingle, const Rynex::Shared<Rynex::Material>& material);
    void SetupMaterielNoAssert(uint32_t meshIndex = 0);
    void SetupGeometryNoAssert(uint32_t meshIndex = 0);
    void SetupCommandSourceNoAssert();
    void SetupAllNoAssert();
    void SetupInstancesNoAssert(uint32_t count, int entityIdMultiply = 1) const;
    void CheckDrawListSlotCountNoAssert(uint32_t slot) const;
    void CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(uint32_t slot, uint32_t mostElementCount, uint32_t smallestElementCount) const;
    void CheckFlushCommandShaderDrawResourceFilledNoAssert(uint32_t shaderDrawResourceCount) const;
    std::vector<Rynex::ShaderDrawResource> GetShaderDrawResourceVecFromFlushCommand(uint32_t shaderDrawResourceCount) const;
    void CheckFlushCommandShaderDrawResourceFilledNoAssert(std::initializer_list<ExpectedRenderShaderDrawResource> list) const;
    void SetUp() override;
    void TearDown() override;

// protected member variable ----------------------------------------------------------------------------------------------
    Rynex::Shared<Rynex::CachedBufferRegister> m_Cache;
    Rynex::Shared<DrawListType> m_DrawList;
    Rynex::Shared<Rynex::MeshStatic> m_MeshStatic;
};

