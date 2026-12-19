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
    [[nodiscard]] const Rynex::Ref<Rynex::MeshSingle>& GetMeshSingle() const;
    [[nodiscard]] const Rynex::Ref<Rynex::Material>& GetMaterialSingle() const;
    static InstanceSourceType GetSourceInstance(int entityID) ;
    static DrawCommandSourceType GetSourceDrawCommand() ;
    static Rynex::Ref<Rynex::VertexBuffer> GetInstanceVertexBuffer(const Rynex::ShaderDrawResource& shaderDrawResource) ;
    static void CheckShaderDrawResourceFilledNoAssert(Rynex::ShaderDrawResource& shaderDrawResource);
    static void CheckShaderDrawResourceFilledNoAssert(Rynex::ShaderDrawResource& shaderDrawResource, uint32_t instanceCount, const Rynex::Ref<Rynex::MeshSingle>& meshSingle, const Rynex::Ref<Rynex::Material>& material);
    void SetupMaterielNoAssert();
    void SetupGeometryNoAssert();
    void SetupCommandSourceNoAssert();
    void SetupAllNoAssert();
    void SetupInstancesNoAssert(uint32_t count, int entityIdMultiply = 1);
    void CheckDrawListSlotCountNoAssert(uint32_t slot);
    void CheckDrawListSlotCountMostElementCountSmallestElementCountNoAssert(uint32_t slot, uint32_t mostElementCount, uint32_t smallestElementCount);
    void CheckFlushCommandShaderDrawResourceFilledNoAssert(uint32_t shaderDrawResourceCount);
    void SetUp() override;
    void TearDown() override;

// protected member variable ----------------------------------------------------------------------------------------------
    Rynex::Ref<Rynex::CachedBufferRegister> m_Cache;
    Rynex::Ref<DrawListType> m_DrawList;
    Rynex::Ref<Rynex::MeshStatic> m_MeshStatic;
};

