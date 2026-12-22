#pragma once
// SingleMaterial created in Project Rynex-Rendering on 09/10/2026.
#include <rypch.h>
#include <Rynex/Renderer/DrawList/Controller/CommandBuildBase.h>
#include <Rynex/Renderer/DrawList/Controller/InterfaceBase.h>
#include <Rynex/Renderer/DrawList/Controller/IndexTables.h>
#include <Rynex/Renderer/Materials/Material.h>


namespace Rynex::Controller  {
    
    namespace MaterielDefault {

        class Interface : public SharedInterface<Material>
        {
        public:
            using Indices = int;
            Interface()
                : SharedInterface<Material>()
            {
            }

            ~Interface()
            {
            }

            Indices GetInstance()
            {
                const Section* section = GetSection();
                return nullptr == section || nullptr == (*section) ? 0 : 1;
            }

            template<size_t Index>
            Shared<Texture> GetTexture()
            {
                Material& material = Get();
                return SelectByIndexCompiled<Index>(MaterialAccess::s_Texture, material);
            }

            template<typename Buffer, size_t Index>
            Shared<Buffer> GetBuffer()
            {
                Material& material = Get();
                if constexpr (std::is_same_v<Buffer, UniformBuffer>)
                {
                    return SelectByIndexCompiled<Index>(MaterialAccess::s_UniformBuffer, material);
                }
                static_assert(std::is_same_v<Buffer, UniformBuffer>, "No other valid buffer type!");
                return Shared<Buffer>{ nullptr };
            }


            template<size_t Index>
            int GetRenderMode()
            {
                Material& material = Get();
                return SelectByIndexCompiled<Index>(MaterialAccess::s_RenderMode, material);
            }
        };

        using Build = DeclaredBuild<
            Interface
            , BindingTexture<0ull, CacheBufferMode::None, 0ull>
            , BindingUniform<2ull, CacheBufferMode::None, 0ull>
            , BindingRenderMode<0ull>
        >;

        using DefaultController = ControlDescriptor<Interface, Build>;


    }
    
}
