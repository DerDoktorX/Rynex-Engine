#pragma once

#include <Rynex/Core/Window.h>
#include <Project/FilesSystemTest.h>
#include <Test/TestApplication.h>


class TestApplicationSystem : public FilesSystemTest
{
protected:

    TestApplicationSystem();
    void SetUp() override;
    void TearDown() override;
    Rynex::Window& GetWindow();

// protected member variable ------------------------------------------------------------------------------------------------------
    Rynex::Scope<TestApplication> m_Application;
    Rynex::WindowProps m_WindowProps;

};



