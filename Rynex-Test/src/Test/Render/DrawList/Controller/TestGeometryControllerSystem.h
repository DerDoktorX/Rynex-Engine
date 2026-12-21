#pragma once
// TestGeometryControllerSystem created in Project Rynex-Rendering on 13/11/2026.
#include <Test/Core/TestApplicationSystem.h>

#include <Rynex/Renderer/CachedRegister/CachedBufferRegister.h>
#include <Rynex/Renderer/DrawList/ControlSlot.h>
#include <Rynex/Renderer/DrawList/Controller/Geometry/MeshGeometry.h>






class TestGeometryControllerSystem : public TestApplicationSystem
{
protected:
    using InterfaceGeometryType     = Rynex::Controller::GeometryDefault::Interface;
    using BuildGeometryType         = Rynex::Controller::GeometryDefault::Build;
    using ControllerGeometryType    = Rynex::ControlDescriptor<InterfaceGeometryType, BuildGeometryType>;
    using ControlSlotGeometryType   = Rynex::ControlSlot<ControllerGeometryType>;

    void SetUp() override;
    void TearDown() override;

    const Rynex::Shared<Rynex::MeshSingle>& GetMeshSingle() const;
// protected member variable ----------------------------------------------------------------------------------------------
    Rynex::Shared<Rynex::CachedBufferRegister> m_Cache;
    Rynex::Shared<Rynex::MeshStatic> m_MeshStatic;
};

