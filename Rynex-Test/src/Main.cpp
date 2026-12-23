#include <rypch.h>
#include <Test/Project/FilesSystemTest.h>

#include <Rynex/Asset/Base/AssetManager.h>


int main(int argc, char** argv)
{
    std::filesystem::path workingDir = std::filesystem::current_path();
    workingDir = workingDir.parent_path();
    std::filesystem::current_path(workingDir);

    ::testing::InitGoogleTest(&argc, argv);
    Rynex::Log::Get().Init();
    Rynex::Log::Get().LogAssetConsole(false);
    Rynex::AssertHook::Set(&Rynex::Testing::ThrowHandler);



    const int result = RUN_ALL_TESTS();


    Rynex::Log::Get().Shutdown();
    return result;
}

