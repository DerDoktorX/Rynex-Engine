// CachedBufferRegister created in Project Rynex-Rendering on 22/10/2026.
#include <rypch.h>
#include "../TestApplicationSystem.h"

#include <Rynex/Core/Application.h>
#include <Rynex/Renderer/Rendering/Renderer.h>

namespace {
    static void OnEvent(Rynex::Event& event)
    {

    }
}


TestApplicationSystem::TestApplicationSystem()
    : FilesSystemTest()
    , m_Application(nullptr)
    , m_WindowProps("Rynex Test Window", 1, 1)
{
    m_WindowProps.m_Visible = false;
}

void TestApplicationSystem::SetUp()
{

    using namespace Rynex;

    constexpr int appCommandLineArgsCount = 8;
    constexpr const char* windowVisibilityValueTrue = "true";
    constexpr const char* windowVisibilityValueFalse = "false";

    const std::string windowHeightValueString = std::to_string(m_WindowProps.m_Height);
    const std::string windowWidthValueString = std::to_string(m_WindowProps.m_Width);


    char const* args[] = {
        "--WindowWidth", windowWidthValueString.c_str()
        , "--WindowHeight", windowHeightValueString.c_str()
        , "--WindowVisibility", m_WindowProps.m_Visible ? windowVisibilityValueTrue : windowVisibilityValueFalse
        , "--ThreadPoolCount", "0"
    };


    const ApplicationCommandLineArgs appCommandLineArgs{
        appCommandLineArgsCount, args
    };

    ApplicationSpecification spec{
        m_WindowProps.m_Title, "", appCommandLineArgs
    };


    m_Application = CreateScope<TestApplication>(spec);
    GetWindow().SetVSync(false);
    GetWindow().OnUpdate();
    FilesSystemTest::SetUp();
    Renderer::Init();
    Renderer::InitEditor();

    GetWindow().OnUpdate();
}

void TestApplicationSystem::TearDown()
{
    using namespace Rynex;

    m_Application->RunShutdown();

    FilesSystemTest::TearDown();
    Renderer::ShutdownEditor();
    Renderer::Shutdown();

    RY_DESTROY_SCOPE(m_Application);
}

Rynex::Window& TestApplicationSystem::GetWindow()
{
    return m_Application->GetWindow();
}

TEST_F(TestApplicationSystem, basicInitWorkingAPI)
{
    const int test[] {127, 63, 31, 15};

    Rynex::Ref<Rynex::UniformBuffer> uniformBuffer = Rynex::UniformBuffer::Create(&test, sizeof(test));
}

TEST_F(TestApplicationSystem, TestVSyncTrue)
{
     GetWindow().SetVSync(true);
}

TEST_F(TestApplicationSystem, TestVSyncFALSE)
{
    GetWindow().SetVSync(false);
}
