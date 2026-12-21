#include <rypch.h>
#include <Rynex/Core/Instrumentor.h>
#include <Platform/GLFW/WinowsInstromenter.h>

namespace Rynex {

    Scope<PlatformTimer> PlatformTimer::Create(int64_t* timeElaps)
    {
        return CreateScope<WinowsInstromenterTimer>(timeElaps);
    }
}

