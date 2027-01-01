#include <rypch.h>
#include "RenderTarget.h"
#include <Rynex/Renderer/RenderCommand.h>
#include <Rynex/Renderer/Rendering/Renderer.h>

#include <Rynex/Renderer/PiplineObjects/Piplines/PiplineBase.h>

namespace Rynex {


    RenderTarget::RenderTarget()
        : m_Framebuffer(nullptr)
        , m_RenderViewSize(glm::vec4{ 1.0f, 1.0f, 0.0f,0.0f })
    {
    }

    RenderTarget::RenderTarget(const Shared<Framebuffer>& framebuffer)
        : m_Framebuffer(framebuffer)
        , m_RenderViewSize(glm::vec4{ 1.0f, 1.0f, 0.0f,0.0f})
    {
        uint32_t count = m_Framebuffer->GetAttachmentTexturesSize();
        m_ClearColorFuncVec.resize(count);
        const FramebufferSpecification& fbSpec = framebuffer->GetFramebufferSpecification();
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
    }




    void RenderTarget::BindFramebuffer() const
    {
        m_Framebuffer->Bind(m_RenderViewSize.x, m_RenderViewSize.y, m_RenderViewSize.z, m_RenderViewSize.w);
    }


    void RenderTarget::UnbindFramebuffer() const
    {
        m_Framebuffer->UnBind();
    }

    void RenderTarget::ResizeView(const glm::ivec4& renderViewSize)
    {
        if (m_RenderViewSize == renderViewSize)
            return;
        m_RenderViewSize = renderViewSize;

        if (nullptr == m_Framebuffer)
            return;

        const glm::uvec2 size = m_Framebuffer->GetFramebufferSize();
        const glm::uvec2 size2 = glm::uvec2(m_RenderViewSize.x, m_RenderViewSize.y);
        if(size == size2)
            return;

        m_Framebuffer->Resize2D(m_RenderViewSize.x, m_RenderViewSize.y);
    }

    void RenderTarget::ResizeView(const glm::vec4& renderViewSize)
    {
        const glm::ivec4 renderViewSizeInt(renderViewSize);
        ResizeView(renderViewSizeInt);
    }

    void RenderTarget::ResizeView(const float xOffset, const float yOffset, const float withe, const float height)
    {
        const glm::vec4 view{ withe, height, xOffset, yOffset };
        ResizeView(view);
    }

    void RenderTarget::ResizeView(const glm::vec2& offset, const glm::vec2& size)
    {
        const glm::vec4 viewSize{ size,  offset };
        ResizeView(viewSize);
    }


    void RenderTarget::SetFramebuffer(const Shared<Framebuffer>& fb)
    {
        m_ClearColorFuncVec.clear();
        m_Framebuffer = fb;
        if (nullptr == m_Framebuffer)
            return;
        const uint32_t count = m_Framebuffer->GetAttachmentTexturesSize();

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
        if(nullptr == m_Framebuffer->GetDepthTexture())
            return;
        m_Framebuffer->ClearDeathAttachment();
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