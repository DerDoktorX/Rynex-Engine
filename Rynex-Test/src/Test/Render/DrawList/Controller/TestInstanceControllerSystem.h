#pragma once
// TestInstanceControllerSystem created in Project Rynex-Rendering on 22/11/2026.
#include <Test/Core/TestApplicationSystem.h>

#include <Rynex/Renderer/CachedRegister/CachedBufferRegister.h>
#include <Rynex/Renderer/DrawList/ControlSlot.h>
#include <Rynex/Renderer/DrawList/Controller/Instance/InstanceVertex.h>



class TestInstanceControllerSystem : public TestApplicationSystem
{
protected:
    using InterfaceInstanceType     = Rynex::Controller::InstanceDefault::Interface;
    using BuildInstanceType         = Rynex::Controller::InstanceDefault::Build;
    using ControllerInstanceType    = Rynex::ControlDescriptor<InterfaceInstanceType, BuildInstanceType>;
    using ControlSlotInstanceType   = Rynex::ControlSlot<ControllerInstanceType>;
    using SourceInstanceType        = Rynex::Controller::InstanceDefault::Source;

    SourceInstanceType GetSourceInstance(int entityID = 30);

    void SetUp() override;
    void TearDown() override;



// protected member variable ----------------------------------------------------------------------------------------------
    Rynex::Shared<Rynex::CachedBufferRegister> m_Cache;

};

