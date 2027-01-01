// RenderPassCollection created in Project Rynex-Rendering on 25/12/2026.
#include <rypch.h>
#include "RenderPassCollection.h"

#include <Rynex/Renderer/RenderMath.h>
#include <Rynex/Renderer/RenderPassCollection/RenderPassCollectionScope.h>
#include <Rynex/Renderer/RenderPassCollection/RenderPassCollectionView.h>

namespace Rynex {
    RenderPassCollection::RenderPassCollection()
        : m_RenderPassStorage()
        , m_RenderPassCollectionScope(nullptr)
    {
        Prepare();
    }

    RenderPassCollection::~RenderPassCollection()
    {
        // Destroys every slot (also the not committed ones) and with it all held references.
        m_RenderPassStorage.Destroy();
    }

    void RenderPassCollection::SetName(const std::string& name)
    {
        m_RenderPassCollectionScope.SetName(name);
    }

    void RenderPassCollection::SetRenderCamera(const glm::mat4& model, const Camera& camera)
    {
        m_RenderPassCollectionScope.SetRenderCamera(model, camera);
    }

    void RenderPassCollection::SetRenderTarget(const Shared<RenderTarget>& renderTarget)
    {
        m_RenderPassCollectionScope.SetRenderTarget(renderTarget);
    }

    void RenderPassCollection::SetViewSize(const glm::ivec4& imageSize)
    {
        m_RenderPassCollectionScope.SetViewSize(imageSize);
    }

    void RenderPassCollection::SetViewSizeUniform()
    {
        m_RenderPassCollectionScope.SetViewSizeUniform();
    }

    void RenderPassCollection::SetShaderDrawResource(const Span<const ShaderDrawResource> shaderDrawResourceSpan)
    {
        m_RenderPassCollectionScope.SetShaderDrawResource(shaderDrawResourceSpan);
    }


    void RenderPassCollection::Prepare()
    {
        m_RenderPassStorage.Check();
        m_RenderPassCollectionScope = RenderPassCollectionScope(
            m_RenderPassStorage.GetDataEndPtr()
        );
    }

    void RenderPassCollection::Next()
    {
        m_RenderPassStorage.Increment();

        Prepare();
        const uint32_t maxCount = 4;
        const uint32_t count = m_RenderPassStorage.GetCurentCount<uint32_t>();

    }

    void RenderPassCollection::ResetPipline()
    {
        m_RenderPassCollectionScope.ResetPipline();
    }

    void RenderPassCollection::ClearPipline()
    {
        m_RenderPassCollectionScope.ClearPipline();
    }

    void RenderPassCollection::ResetFrame()
    {
        m_RenderPassStorage.Reset();
        Prepare();
    }


    RenderPassCollectionView RenderPassCollection::GetRenderPassCollectionView(const uint32_t viewIndex)
    {
        RenderPassCollectionScope renderPassCollectionScope = GetRenderPassCollectionScope(viewIndex);
        return RenderPassCollectionView(renderPassCollectionScope);
    }

    RenderPassCollectionScope RenderPassCollection::GetRenderPassCollectionScope(const uint32_t scopeIndex)
    {
        const uint32_t count = GetCount();
        RY_CORE_ASSERT(scopeIndex < count, "index: {} outside valid range off {}!", scopeIndex, count);

        RenderPass* renderPassPtr = m_RenderPassStorage.GetPtr(scopeIndex);
        return RenderPassCollectionScope(renderPassPtr);
    }

    Shared<UniformBuffer> RenderPassCollection::GetPackegeCameraUniform() const
    {
        return m_RenderPassCollectionScope.GetPackegeCameraUniform();
    }

    Shared<UniformBuffer> RenderPassCollection::GetProjectionUniform() const
    {
        return m_RenderPassCollectionScope.GetProjectionUniform();
    }

    Shared<UniformBuffer> RenderPassCollection::GetProjectionViewUniform() const
    {
        return m_RenderPassCollectionScope.GetProjectionViewUniform();
    }

    Shared<UniformBuffer> RenderPassCollection::GetPositionUniform() const
    {
        return m_RenderPassCollectionScope.GetPositionUniform();
    }

    Shared<UniformBuffer> RenderPassCollection::GetImageSizeUniform() const
    {
        return m_RenderPassCollectionScope.GetImageSizeUniform();
    }

    Shared<UniformBuffer> RenderPassCollection::GetViewUniform() const
    {
        return m_RenderPassCollectionScope.GetViewUniform();
    }

    PiplineSharedBaseVec& RenderPassCollection::GetRenderPipline()
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        return renderPassPtr->m_PiplineRefBaseVec;
    }

    const PiplineSharedBaseVec& RenderPassCollection::GetRenderPipline() const
    {
        return m_RenderPassCollectionScope.GetRenderPiplineVec();
    }

    const CameraPackege& RenderPassCollection::GetCameraPackege() const
    {
        return m_RenderPassCollectionScope.GetCameraPackege();
    }

    Span<const ShaderDrawResource> RenderPassCollection::GetShaderDrawResource() const
    {
        return m_RenderPassCollectionScope.GetShaderDrawResourceSpan();
    }

    const std::array<Plane, 6>& RenderPassCollection::GetCameraFrustum() const
    {
        return m_RenderPassCollectionScope.GetCameraFrustum();
    }

    Shared<RenderTarget> RenderPassCollection::GetRenderTarget() const
    {
        return m_RenderPassCollectionScope.GetRenderTarget();
    }

    Shared<Framebuffer> RenderPassCollection::GetFramebuffer() const
    {
        return m_RenderPassCollectionScope.GetFramebuffer();
    }

    const std::string& RenderPassCollection::GetName() const
    {
        return m_RenderPassCollectionScope.GetName();
    }

    bool RenderPassCollection::IsEmpty() const
    {
        return m_RenderPassCollectionScope.IsEmpty() || m_RenderPassStorage.IsEmpty();
    }

    uint32_t RenderPassCollection::GetIndex() const
    {
        return m_RenderPassStorage.GetCurentCount<uint32_t>();
    }

    uint32_t RenderPassCollection::GetCount() const
    {
        return GetIndex() + 1;
    }

    RenderPassCollectionScope RenderPassCollection::GetRenderPassCollectionScope()
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        return RenderPassCollectionScope(renderPassPtr);
    }

}
