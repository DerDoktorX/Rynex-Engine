#include <rypch.h>
#include <Test/Project/FilesSystemTest.h>

#include <Rynex/Asset/Base/AssetManager.h>


int main(int argc, char** argv)
{


    ::testing::InitGoogleTest(&argc, argv);
    Rynex::Log::Get().Init(false);
    Rynex::FileSystem::Path::SetupWorkingAppDirectory();
    Rynex::AssertHook::Set(&Rynex::Testing::ThrowHandler);



    const int result = RUN_ALL_TESTS();


    Rynex::Log::Get().Shutdown();
    return result;
}

