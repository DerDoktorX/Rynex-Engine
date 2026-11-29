#pragma once
#include <Core/AssertHook.h>

class CastSafeTest : public ::testing::Test
{
protected:
    void SetUp() override;
    void TearDown() override;
};

