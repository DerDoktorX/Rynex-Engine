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
    using InstanceControllerType    = Rynex::Controller::InstanceDefault::DefaultController;
    using InstanceSourceType        = InstanceControllerType::Source;

    using MaterialControllerType    = Rynex::Controller::MaterielDefault::DefaultController;
    using GeometryControllerType    = Rynex::Controller::GeometryDefault::DefaultController;

    using DrawCommandControllerType = Rynex::Controller::CommandDefault::DefaultController;
    using DrawCommandSourceType     = DrawCommandControllerType::Source;

    using DrawListType = Rynex::DrawListImpl<InstanceControllerType, GeometryControllerType, MaterialControllerType, DrawCommandControllerType>;


    [[nodiscard]] Rynex::Ref<Rynex::MeshSingle> GetMeshSingle(uint32_t meshIndex = 0) const;
    [[nodiscard]] Rynex::Ref<Rynex::Material> GetMaterialSingle(uint32_t meshIndex = 0) const;
    static Rynex::Ref<Rynex::Material> GetMaterialFromMeshStatic(const Rynex::Ref<Rynex::MeshStatic>& meshStatic, uint32_t indexMeshSingle);
    static Rynex::Ref<Rynex::MeshSingle> GetMeshSingleFromMeshStatic(const Rynex::Ref<Rynex::MeshStatic>& meshStatic, uint32_t indexMeshSingle);
    static InstanceSourceType GetSourceInstance(int entityID) ;
    static DrawCommandSourceType GetSourceDrawCommand();
    static Rynex::Ref<Rynex::VertexBuffer> GetInstanceVertexBuffer(const Rynex::ShaderDrawResource& shaderDrawResource) ;
    static void CheckShaderDrawResourceFilledNoAssert(Rynex::ShaderDrawResource& shaderDrawResource);
    static void CheckShaderDrawResourceFilledNoAssert(Rynex::ShaderDrawResource& shaderDrawResource, uint32_t instanceCount, const Rynex::Ref<Rynex::MeshSingle>& meshSingle, const Rynex::Ref<Rynex::Material>& material);
    void SetupMaterielNoAssert();
    void SetupGeometryNoAssert();
    void SetupCommandSourceNoAssert();
    void SetupAllNoAssert();
    void SetupInstancesNoAssert(uint32_t count, int entityIdMultiply = 1) const;
    void CheckDrawListSlotCountNoAssert(uint32_t slot) const;
    void CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(uint32_t slot, uint32_t mostElementCount, uint32_t smallestElementCount) const;
    void CheckFlushCommandShaderDrawResourceFilledNoAssert(uint32_t shaderDrawResourceCount) const;
    void SetUp() override;
    void TearDown() override;

// protected member variable ----------------------------------------------------------------------------------------------
    Rynex::Ref<Rynex::CachedBufferRegister> m_Cache;
    Rynex::Ref<DrawListType> m_DrawList;
    Rynex::Ref<Rynex::MeshStatic> m_MeshStatic;
};

