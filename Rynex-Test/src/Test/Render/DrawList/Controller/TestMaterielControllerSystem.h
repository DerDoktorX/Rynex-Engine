#pragma once
// TestMaterielControllerSystem created in Project Rynex-Rendering on 14/11/2026.
#include <Test/Core/TestApplicationSystem.h>

#include <Rynex/Renderer/CachedRegister/CachedBufferRegister.h>
#include <Rynex/Renderer/DrawList/ControlSlot.h>
#include <Rynex/Renderer/DrawList/Controller/Materiel/SingleMaterial.h>



class TestMaterielControllerSystem : public TestApplicationSystem
{
protected:
    using InterfaceMaterialType     = Rynex::Controller::MaterielDefault::Interface;
    using BuildMaterialType         = Rynex::Controller::MaterielDefault::Build;
    using ControllerMaterialType    = Rynex::ControlDescriptor<InterfaceMaterialType, BuildMaterialType>;
    using ControlSlotMaterialType   = Rynex::ControlSlot<ControllerMaterialType>;

    void SetUp() override;
    void TearDown() override;

    const Rynex::Shared<Rynex::Material>& GetMaterial() const;
// protected member variable ----------------------------------------------------------------------------------------------
    Rynex::Shared<Rynex::CachedBufferRegister> m_Cache;
    Rynex::Shared<Rynex::MeshStatic> m_MeshStatic;
};

