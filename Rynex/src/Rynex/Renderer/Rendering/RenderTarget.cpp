#include <rypch.h>
#include "RenderTarget.h"
#include <Rynex/Renderer/RenderCommand.h>
#include <Rynex/Renderer/Rendering/Renderer.h>

#include <Rynex/Renderer/PiplineObjects/Piplines/PiplineBase.h>

#define RY_CHECK_FOR_DOUBLE_PIPLINES 0
namespace Rynex {

    namespace Utils {


        template<typename N>
        static void BindOnArrayIndexOrder(const N& bindArray)
        {
#ifdef RY_TEXTURE_VARIANTS
            static_assert(!std::is_same_v<N, TextureBindArray>, "This type is not allowed here!");
#endif
            uint32_t index = 0u;
            for (const auto& resource : bindArray)
            {
                if (nullptr == resource)
                    return;
                resource->Bind(index);
                index++;
            }
        }

#ifdef RY_TEXTURE_VARIANTS




        template<>
        void BindOnArrayIndexOrder<TextureBindArray>(const TextureBindArray& bindArray)
        {
            uint32_t index = 0u;
            for (const auto& resource : bindArray)
            {
                if (std::visit([index](auto& resourceValue)
                    {
                        if (nullptr == resourceValue)
                            return true;
                        resourceValue->Bind(index);
                        return false;
                    }, resource))
                    return;

                index++;
            }
        }
#endif

#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS




        template<>
        void BindOnArrayIndexOrder<StorageBindArray>(const StorageBindArray& bindArray)
        {
            uint32_t index = 0u;
            for (const auto& resource : bindArray)
            {
                if (std::visit([index](auto& resourceValue)
                    {
                        if (nullptr == resourceValue)
                            return true;

                        if constexpr (std::is_same_v<decltype(resourceValue), BindlessTextureArray>)
                            resourceValue->ActivateTextures();

                        resourceValue->Bind(index);
                        return false;
                    }, resource))
                    return;

                index++;
            }
        }
#endif

        static void DrawObjectShaderOrder(const ShaderDrawList& setShaderDraw)
        {
            if (nullptr != setShaderDraw.m_ShaderProgram)
                return;

            setShaderDraw.m_ShaderProgram->Bind();

            BindOnArrayIndexOrder(setShaderDraw.GetBindUniform());
            BindOnArrayIndexOrder<TextureBindArray>(setShaderDraw.GetBindTexture());
            BindOnArrayIndexOrder(setShaderDraw.GetBindStorage());


            if (nullptr != setShaderDraw.m_DrawBuffer)
            {
                RenderCommand::DrawMultyMeshIndriect(setShaderDraw.m_VAO, setShaderDraw.m_DrawBuffer);
#ifdef RY_UNBIND_AFTER_DRAW
                setShaderDraw.m_DrawBuffer->UnBind();
#endif
            }
            else
                RenderCommand::DrawIndexedMesh(setShaderDraw.m_VAO, setShaderDraw.m_IndicesCount);
#ifdef RY_UNBIND_AFTER_DRAW
            setShaderDraw.m_VAO->UnBind();
            setShaderDraw.m_ShaderProgram->UnBind();
#endif
        }


    }


    RenderTarget::RenderTarget()
        : m_Framebuffer(nullptr)
        , m_RenderViewSize(glm::vec4{ 1.0f, 1.0f, 0.0f,0.0f })
    {
    }

    RenderTarget::RenderTarget(const Shared<Framebuffer>& fb)
        : m_Framebuffer(fb)
        , m_RenderViewSize(glm::vec4{ 1.0f, 1.0f, 0.0f,0.0f})
    {
        uint32_t count = m_Framebuffer->GetAttachmentTexturesSize();
        m_ClearColorFuncVec.resize(count);
        const FramebufferSpecification& fbSpec = fb->GetFramebufferSpecification();
        m_RenderViewSize = glm::ivec4{ fbSpec.m_Width, fbSpec.m_Height, 0.0f, 0.0f };
    }

    Shared<RenderTarget> RenderTarget::Copy(const Shared<RenderTarget>& src)
    {

        if(nullptr == src)
            return nullptr;
        Shared<RenderTarget> dst = CreateShared<RenderTarget>();

        dst->m_RenderViewSize = src->m_RenderViewSize;

        if(nullptr != src->m_Framebuffer)
        {
            Shared<Framebuffer> fbDst = Framebuffer::Create(src->m_Framebuffer->GetFramebufferSpecification());
            dst->SetFramebuffer(fbDst);
        }

        return dst;
    }

    RenderTarget::~RenderTarget()
    {
        RY_DESTROY_REF(m_Framebuffer);
        m_ShadeDrawList.clear();
    }

    void RenderTarget::AddDrawPassVec(std::vector<ShaderDrawResource>& drawListVec)
    {
        m_ShadeDrawList.insert(m_ShadeDrawList.end(), drawListVec.begin(), drawListVec.end());
    }

    void RenderTarget::AddDrawPass(Const_ShaderDrawResource_Ref drawList)
    {
        m_ShadeDrawList.push_back(drawList);
    }



    ShaderDrawResource RenderTarget::GetDrawPassOrAdd(const Shared<Shader>& shader)
    {
        for (Const_ShaderDrawResource_Ref drawList : m_ShadeDrawList)
        {
            const Shared<Shader>& shaderCall = drawList.m_ShaderProgram;
            if (shaderCall.get() == shader.get())
            {
                return drawList;
            }
        }
        ShaderDrawResource drawList = CreateShaderDrawResource();
        drawList.m_ShaderProgram = shader;
        return drawList;
    }

    bool RenderTarget::HasDrawPass(Const_ShaderDrawResource_Ref drawList)
    {
        RY_CORE_NOT_IMPL();
        return false;
    }

    bool RenderTarget::HasDrawPass(const Shared<Shader>& shader, uint32_t index)const
    {
        RY_CORE_ASSERT(index < m_ShadeDrawList.size(), "To high Index");
        Const_ShaderDrawResource_Ref shaderDraw = m_ShadeDrawList.at(index);

         const Shared<Shader>& shaderCall = shaderDraw.m_ShaderProgram;

         return shaderCall.get() == shader.get();

    }

    ShaderDrawList& RenderTarget::GetDrawPass(uint32_t index)
    {
        RY_CORE_ASSERT(index < m_ShadeDrawList.size(), "To hige Index");
        ShaderDrawList& shaderDraw = m_ShadeDrawList.at(index);
        return shaderDraw;
    }


    uint32_t RenderTarget::AddNewDrawPass(const Shared<Shader>& shader, Const_ShaderDrawResourceWeak_Ref shaderDrawList)
    {
        const uint32_t index = std::numeric_limits<uint32_t>::max();
        RY_REMBER_FUNC_CHANGE("We need maby a suolution for this funtion or need to delted!");
        return index;
    }

    void RenderTarget::BindFramebuffer() const
    {
        m_Framebuffer->Bind(m_RenderViewSize.x, m_RenderViewSize.y, m_RenderViewSize.z, m_RenderViewSize.w);
    }


    void RenderTarget::UnbindFB() const
    {
        m_Framebuffer->UnBind();
    }

    void RenderTarget::DrawSort() const
    {
        for (const ShaderDrawList& drawList : m_ShadeDrawList)
        {
            Utils::DrawObjectShaderOrder(drawList);
        }
    }

    void RenderTarget::SortShaderDraw()
    {
        for (ShaderDrawList& drawListRef : m_ShadeDrawList)
        {
            ShaderDrawList* drawList = &drawListRef;

                std::sort(drawList->GetBindTexture().begin(), drawList->GetBindTexture().end(),
                    [](auto& refA, auto& refB) -> bool
                    {
                        const bool a = std::visit([](auto& value) { return nullptr != value.get(); }, refA);
                        const bool b = std::visit([](auto& value) { return nullptr == value.get(); }, refB);
                        const bool result = a && b;
                        return  result;
                    });

                std::sort(drawList->GetBindUniform().begin(), drawList->GetBindUniform().end(),
                    [](Shared<UniformBuffer>& refA, Shared<UniformBuffer>& refB) -> bool
                    {
                        const bool a = nullptr != refA.get();
                        const bool b = nullptr == refB.get();
                        const bool result = a && b;
                        return  result;
                    });

                std::sort(drawList->GetBindStorage().begin(), drawList->GetBindStorage().end(),
                    [](auto& refA, auto& refB) -> bool
                    {
                        const bool a = std::visit([](auto& value) { return nullptr != value.get(); }, refA);
                        const bool b = std::visit([](auto& value) { return nullptr == value.get(); }, refB);
                        const bool result = a && b;
                        return  result;
                    });
        }
    }

    void RenderTarget::SortList()
    {
        std::sort(m_ShadeDrawList.begin(), m_ShadeDrawList.end(), &RenderTarget::SortRenderList);
    }

    void RenderTarget::SortedPiplineList()
    {
        std::sort(m_PiplineBaseVec.begin(), m_PiplineBaseVec.end(), &PiplineRenderBase::SortPiplineRenderBase);
    }


    void RenderTarget::ResizeView(const glm::ivec4& renderViewSize)
    {
        if (m_RenderViewSize != renderViewSize)
        {
            m_RenderViewSize = renderViewSize;
            if (nullptr != m_Framebuffer)
            {
                const glm::uvec2 size = m_Framebuffer->GetFramebufferSize();
                const glm::uvec2 size2 = glm::uvec2(m_RenderViewSize.x, m_RenderViewSize.y);
                if(size != size2)
                {
                    m_Framebuffer->Resize2D(m_RenderViewSize.x, m_RenderViewSize.y);
                }
            }
        }


    }

    void RenderTarget::ResizeView(const glm::vec4& renderViewSize)
    {
        const glm::ivec4 renderViewSizeInt(renderViewSize);
        ResizeView(renderViewSizeInt);
    }

    void RenderTarget::ClearShaderDrawList()
    {
        m_ShadeDrawList.clear();
    }

    void RenderTarget::SetFramebuffer(const Shared<Framebuffer>& fb)
    {
        m_ClearColorFuncVec.clear();
        m_Framebuffer = fb;
        if (nullptr == m_Framebuffer)
            return;
        uint32_t count = m_Framebuffer->GetAttachmentTexturesSize();

        m_ClearColorFuncVec.resize(count);
        for (std::function<void(const Shared<Framebuffer>&, uint32_t)>& func : m_ClearColorFuncVec)
        {
            func = [](const Shared<Framebuffer>& framebuffer, const uint32_t index) -> void {
                framebuffer->ClearAttachmentNull(index);
            };
        }

    }

    void RenderTarget::SetClearColorAttachment(const uint32_t index, glm::vec4 clearColor)
    {
        RY_CORE_ASSERT(index < m_ClearColorFuncVec.size(), "Buffer overflow");
        const FramebufferSpecification& fbSpec = m_Framebuffer->GetFramebufferSpecification();


        const FramebufferTextureSpecification& frameTexSpec = fbSpec.m_Attachments[index];
        if (IsDataTypeValidToAttachment(frameTexSpec, clearColor))
        {
            std::function<void(const Shared<Framebuffer>&, uint32_t)>& func = m_ClearColorFuncVec.at(index);
            func = [clearColor](const Shared<Framebuffer>& framebuffer, const uint32_t index) -> void {
                const glm::vec4 clearColorLocale = clearColor;
                framebuffer->ClearAttachment(index, clearColorLocale);
            };
        }
        else
        {
            RY_CORE_ERROR("The set attachment index is not in any expected Texture formate to Clear it!");
        }
    }

    void RenderTarget::SetClearColorAttachment(const uint32_t index, int clearColor)
    {
        RY_CORE_ASSERT(index < m_ClearColorFuncVec.size(), "Buffer overflow");
        const FramebufferSpecification& fbSpec = m_Framebuffer->GetFramebufferSpecification();


        const FramebufferTextureSpecification& frameTexSpec = fbSpec.m_Attachments[index];
        if (IsDataTypeValidToAttachment(frameTexSpec, clearColor))
        {
            std::function<void(const Shared<Framebuffer>&, uint32_t)>& func = m_ClearColorFuncVec.at(index);
            func = [clearColor](const Shared<Framebuffer>& framebuffer, const uint32_t index)-> void {
                framebuffer->ClearAttachment(index, clearColor);
            };
        }
        else
        {
            RY_CORE_ERROR("The set attachment index is not in any expected Texture formate to Clear it!");
        }
    }

    std::vector<Shared<PiplineRenderBase>> RenderTarget::GetPiplineRefVecCopy() const
    {
        std::vector<Shared<PiplineRenderBase>> piplineVecCopy;
        const uint32_t count = m_PiplineBaseVec.size();
        piplineVecCopy.reserve(count);

        for (const Shared<PiplineRenderBase>& pipline : m_PiplineBaseVec)
        {
            piplineVecCopy.emplace_back(pipline->Copy());
        }

        return piplineVecCopy;
    }



    bool RenderTarget::HasShader(const Shared<Shader>& shader) const
    {
        for (const ShaderDrawList& drawListRef : m_ShadeDrawList)
        {
            const ShaderDrawList* drawList = &drawListRef;
            if (drawList->m_ShaderProgram.get() == shader.get())
                return true;

        }
        return false;
    }

    void RenderTarget::AddPipline(Shared<PiplineRenderBase> pipline)
    {
        m_PiplineBaseVec.emplace_back(pipline);
    }


    void RenderTarget::ClearPiplineList()
    {
        m_PiplineBaseVec.clear();
    }

    void RenderTarget::ClearFramebufferImageList()
    {
        uint32_t i = 0;
        for (std::function<void(const Shared<Framebuffer>&, uint32_t)>& func : m_ClearColorFuncVec)
        {
            func(m_Framebuffer, i);
            i++;
        }
    }

    void RenderTarget::ClearFramebufferDepth()
    {
        if(nullptr != m_Framebuffer->GetDepthTexture())
            m_Framebuffer->ClearDeathAttachment();
    }

    Span<ShaderDrawResource> RenderTarget::GetShadeDrawResourceSpan()
    {
        const Span<ShaderDrawResource> shaderDrawResourceSpan(
            m_ShadeDrawList.data(), m_ShadeDrawList.size()
        );
        return shaderDrawResourceSpan;
    }

    bool RenderTarget::SortRenderList(ShaderDrawResourceWeak_Ref aWeak, ShaderDrawResourceWeak_Ref bWeak)
    {
        ShaderDrawResource* aRef = &aWeak;
        ShaderDrawResource* bRef = &bWeak;

        if (SortRenderListNotEqual(aRef, bRef))
            return false;

        const glm::u64vec2 changesTexture = RenderTarget::SortRenderListChangeBindBointCount(aRef->GetBindTexture(), bRef->GetBindTexture());
        const glm::u64vec2 changesUniformBuffer = RenderTarget::SortRenderListChangeBindBointCount<Shared<UniformBuffer>, g_UniformBindArrayCount>(
            aRef->GetBindUniform()
            , bRef->GetBindUniform()
        );
        const glm::u64vec2 changesShaderStorageBufferObject = RenderTarget::SortRenderListChangeBindBointCount(aRef->GetBindStorage(), bRef->GetBindStorage());
        glm::u64vec2 changes = (changesTexture * 60ull) + (changesUniformBuffer * 10ull) + (changesShaderStorageBufferObject * 30ull);

        const int renderModeA = aRef->m_RenderMode;
        const int renderModeB = bRef->m_RenderMode;

        if (renderModeA != renderModeB)
            changes.x++;
        else
            changes.y++;

        return changes.x > changes.y;
    }

    bool RenderTarget::SortRenderListNotEqualShader(const Shared<Shader>& aShader, const Shared<Shader>& bShader)
    {
        return aShader.get() != bShader.get();
    }

    bool RenderTarget::SortRenderListNotEqual(Const_ShaderDrawResource_RefPtr aRef, Const_ShaderDrawResource_RefPtr bRef)
    {

        const Shared<Shader>& aShader = aRef->m_ShaderProgram;
        const Shared<Shader>& bShader = bRef->m_ShaderProgram;

        if (aShader.get() != bShader.get())
            return true;

        const Shared<VertexArray>& aVertexArray = aRef->m_VAO;
        const Shared<VertexArray>& bVertexArray = bRef->m_VAO;

        if (aVertexArray.get() != bVertexArray.get())
            return true;

        const Shared<IndirectBuffer>& aDrawBuffer = aRef->m_DrawBuffer;
        const Shared<IndirectBuffer>& bDrawBuffer = bRef->m_DrawBuffer;

        if (aDrawBuffer.get() != bDrawBuffer.get())
            return true;


        return (aShader.get() != bShader.get())
            && (aVertexArray.get() != bVertexArray.get())
            && (aDrawBuffer.get() != bDrawBuffer.get());
    }

   

    void RenderTarget::CheckExecuteDrawList(uint32_t drawListCount)
    {
        const uint32_t drawListSize = m_ShadeDrawList.size();
        if (drawListCount != drawListSize)
            m_ShadeDrawList.clear();
    }

    

    bool RenderTarget::IsDataTypeValidToAttachment(const FramebufferTextureSpecification& frameTexSpec, const glm::vec4& value)
    {
        constexpr TexFrom validTexFormatsArray[] = {
            TexFrom::R8
            ,  TexFrom::RG8

            ,  TexFrom::RGB8
            ,  TexFrom::S_RGB8
            ,  TexFrom::RGB16F
            ,  TexFrom::RGB32F

            ,  TexFrom::RGBA8
            ,  TexFrom::S_RGBA8
            ,  TexFrom::RGBA16F
            ,  TexFrom::RGBA32F
        };
        const TextureFormat& format = frameTexSpec.m_TextureFormat;
        for (const TextureFormat textureFormat : validTexFormatsArray)
        {
            if (textureFormat == format)
                return true;
        }
        return false;
    }

    Span<Shared<PiplineRenderBase>> RenderTarget::GetPiplineBaseSpan()
    {
        const Span<Shared<PiplineRenderBase>> piplineAlphaBaseSpan(
            m_PiplineBaseVec.data(), m_PiplineBaseVec.size()
        );
        return piplineAlphaBaseSpan;
    }

    Span<Shared<PiplineRenderBase>> RenderTarget::GetAlphaPiplineBaseSpan()
    {
        const Span<Shared<PiplineRenderBase>> piplineAlphaBaseSpan(
           m_PiplineBaseVec.data(), m_PiplineBaseVec.size()
       );

        return piplineAlphaBaseSpan;

    }

    bool RenderTarget::IsDataTypeValidToAttachment(const FramebufferTextureSpecification& frameTexSpec, const int& value)
    {
        constexpr TextureFormat validTexFormatsArray[] = { TextureFormat::RED_INTEGER };
        const TextureFormat& format = frameTexSpec.m_TextureFormat;
        for (const TextureFormat textureFormat : validTexFormatsArray)
        {
            if (textureFormat == format)
                return true;
        }
        return false;
    }

}