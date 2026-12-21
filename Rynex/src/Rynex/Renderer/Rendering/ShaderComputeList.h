#pragma once

#include <Rynex/Renderer/Rendering/ShaderDrawList.h>
namespace Rynex {
    struct BindingShaderLayoutStatic;

    struct ShaderComputeList
    {
        Shared<Shader> m_Shader;
        Shared<IndirectBuffer> m_DispatchBuffer;
        glm::uvec3 m_DispatchGroups;

        Shared<BindingShaderLayoutStatic> m_BindingLayout;


        void Sort();
        void Clear();

    };
} // Rynex


