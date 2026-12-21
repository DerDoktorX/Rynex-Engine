#pragma once
// DefaultCommand created in Project Rynex-Rendering on 16/10/2026.
#include <rypch.h>
#include <Rynex/Renderer/DrawList/DrawListTypes.h>
#include <Rynex/Renderer/DrawList/Controller/CommandBuildBase.h>
#include <Rynex/Renderer/DrawList/Controller/InterfaceBase.h>


namespace Rynex::Controller {



    namespace CommandDefault {

        struct SourceType
        {
            Shared<Shader> m_Shader;
            Shared<UniformBuffer> m_Camera;

            SourceType()
                : m_Shader(nullptr)
                , m_Camera(nullptr)
            {
            }

            SourceType(const SourceType& source) = default;
            SourceType(SourceType&& source) = default;
            SourceType(const Shared<UniformBuffer>& camera, const Shared<Shader>& shader)
                : m_Shader(shader)
                , m_Camera(camera)
            {}

            bool operator==(const SourceType& right) const
            {
                return m_Shader == right.m_Shader && m_Camera == right.m_Camera;
            }

            explicit operator bool() const
            {
                return !IsEmpty();
            }

            SourceType& operator=(const SourceType& source) = default;

            bool IsEmpty() const
            {
                return nullptr == m_Shader || nullptr ==  m_Camera;
            }


        };

        class Interface : public InterfaceBase<DrawElementsIndirectCommand>
        {
        public:
            using Indices = int;
            using Source = SourceType;

            bool SectionFlush(DrawElementsIndirectCommand& indirectCommand, const Unit instanceCount, const Unit materielCount)
            {
                indirectCommand.m_InstancesCount = instanceCount;
                indirectCommand.m_BaseInstance = 0u;
                Section& section = Current();
                section = indirectCommand;
                return true;
            }

            SectionFill GetSectionFill() const
            {
                const Section& section = Current();
                return section.IsEmpty() ? SectionFill::HasRoom : SectionFill::Full;
            }

            uint32_t GetSectionStorageCount() const
            {
                const Section& section = Current();
                return section.IsEmpty() ? 0u : 1u;
            }

            bool IsSectionStorageEmpty() const
            {
                return  0u == GetSectionStorageCount();
            }

            Indices GetInstance() const
            {
                const Section* section = this->GetSection();
                return nullptr == section || section->IsEmpty() ? 0 : 1;
            }

            DrawSplit HasStorage(const Source& source) const
            {
                if(nullptr == m_GlobalCommand.m_Shader && nullptr == m_GlobalCommand.m_Camera)
                    return DrawSplit::NewDraw;

                if(source.m_Shader == m_GlobalCommand.m_Shader && source.m_Camera == m_GlobalCommand.m_Camera)
                    return DrawSplit::Same;

                return DrawSplit::NewDraw;
            }

            bool IsStorageSet() const
            {
                return nullptr != m_GlobalCommand.m_Shader && nullptr != m_GlobalCommand.m_Camera;
            }

            DrawSplit SetStorage(const SourceType& source)
            {
                const DrawSplit split = HasStorage(source);
                m_GlobalCommand = source;

                return split;
            }

            template<size_t Index>
            Shared<Shader> GetShader() const
            {
                static_assert(0u == Index, "Index out of range! -> ( 0 )");
                return m_GlobalCommand.m_Shader;
            }

            template<size_t Index>
            Shared<UniformBuffer> GetUniformBuffer() const
            {
                static_assert(0u == Index, "Index out of range! -> ( 0 )");
                return m_GlobalCommand.m_Camera;
            }

            template<typename Buffer, size_t Index>
            Shared<Buffer> GetBuffer() const
            {
                if constexpr (std::is_same_v<Buffer, UniformBuffer>)
                    return GetUniformBuffer<Index>();
                else
                    static_assert(false, "Buffer is not expect to receive in Interface! -> only ( UniformBuffer ).");
                return Shared<Buffer>{ nullptr };
            }

            [[nodiscard]] const DrawElementsIndirectCommand& GetCommand() const
            {
                return this->Current();
            }

            static bool IsSourceEmpty(const Source& source)
            {
                return source.IsEmpty();
            }

            static bool IsSourceEqual(const Source& left, const Source& right)
            {
                return left == right;
            }
        private:
            SourceType m_GlobalCommand;
        };


        using Build = DeclaredBuild<
            Interface
            , BindingSingleCommand
            , BindingUniform<0, CacheBufferMode::None, 0>
            , BindingShader<0u>
        >;

        using DefaultController = ControlDescriptor<Interface, Build>;

    }

}

