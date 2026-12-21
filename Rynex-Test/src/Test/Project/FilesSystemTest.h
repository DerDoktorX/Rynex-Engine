#pragma once
#include <AssertHook.h>

namespace Rynex {
    class Project;
}

class FilesSystemTest : public ::testing::Test
{
protected:
    void SetUp() override;
    void TearDown() override;

    Rynex::Shared<Rynex::Project> m_Project;
};


