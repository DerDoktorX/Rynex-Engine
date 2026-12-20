#pragma once
// InstanceVertexArray created in Project Rynex-Rendering on 05/10/2026.
#include <Rynex/Math/Math.h>
#include <Rynex/Renderer/RenderMath.h>
#include <Rynex/Renderer/DrawList/Controller/CommandBuildBase.h>
#include <Rynex/Renderer/DrawList/Controller/VectorInterface.h>
#include <Rynex/Renderer/Rendering/ShaderDrawList.h>

namespace Rynex::Controller  {

    namespace InstanceDefault {

        static constexpr size_t s_MaxElementCount = 500;
        struct Source
        {
            glm::mat4 m_Transform;
            int m_EntityID;
            int m_MaterielIndex;
            int m_ParameterIndex;
            int m_TextureIndex;

            Source() = default;
            Source(const glm::mat4& transform, const int entityID, const int materielIndex, const int parameterIndex, const int textureIndex)
                : m_Transform(transform)
                , m_EntityID(entityID)
                , m_MaterielIndex(materielIndex)
                , m_ParameterIndex(parameterIndex)
                , m_TextureIndex(textureIndex)
            {}

            Source(const Source&) = default;

            Source& operator=(const Source&) = default;

            bool operator==(const Source& source) const
            {
                return m_EntityID == source.m_EntityID
                && m_Transform == source.m_Transform
                && m_TextureIndex == source.m_TextureIndex
                && m_MaterielIndex == source.m_MaterielIndex
                && m_ParameterIndex == source.m_ParameterIndex;
            }

            explicit operator bool() const
            {
                return glm::mat4(0.0) != m_Transform
                && -1 != m_EntityID;
            }

            // empty methode because we dont need any data from Command Controller
            void SetCommand(int geometryCommandInfo)
            {
            }

            // empty methode because we dont need any data from Geometry Controller
            void SetGeometry(int meshIndex)
            {
            }

            // empty methode because we dont need any data from Materiel Controller
            void SetMateriel(int materielIndex)
            {
            }

        };

        class Policy
        {
        public:
            struct Element
            {
                glm::mat4 m_Transform;
                glm::mat4 m_Normals;

                Element(const Element&) = default;

                Element()
                    : m_Transform(1.0f)
                    , m_Normals(1.0f)
                {
                }

                explicit Element(const glm::mat4& transform)
                    : m_Transform(transform)
                    , m_Normals(Math::CalculateNormaleMatrix(transform))
                {
                }
            };


            static Element Make(const Source& source)
            {
                return Element{
                    source.m_Transform
                };
            }

            static BufferLayout GetBufferLayout()
            {
                BufferLayout layout{
                    BufferElement{ SDT::Float4x4,   "m_Transform"  },
                    BufferElement{ SDT::Float4x4,   "m_Normals"}
                };
                layout.SetAutoCompress(true);
                return layout;
            }
        };


        using VectorInterfaceType = Rynex::VectorInterface<Source, s_MaxElementCount, Policy>;
        class Interface : public VectorInterface<Source, s_MaxElementCount, Policy>
        {
        public:
            using Indices = int;
            Interface()
                : VectorInterface<Source, s_MaxElementCount, Policy>()
            {
            }

            ~Interface()
            {
            }

            Indices GetInstance()
            {
                return 0;
            }

        };




        using Build = DeclaredBuild<
            Interface
            , BindingVertex<3ull, CacheBufferMode::AcquireBuffer, 0ull>
        >;

        using DefaultController = ControlDescriptor<Interface, Build>;


    }

}
