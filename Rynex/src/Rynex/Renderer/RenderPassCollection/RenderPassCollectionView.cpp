// RenderPassCollectionView created in Project Rynex-Rendering on 27/12/2026.
#include <rypch.h>
#include "RenderPassCollectionView.h"
#include <Rynex/Renderer/RenderPassCollection/RenderPassCollectionScope.h>

namespace Rynex {


    Shared<UniformBuffer> RenderPassCollectionView::GetPackegeCameraUniform() const
    {
        return m_RenderPassCollectionScope.GetPackegeCameraUniform();
    }

    Shared<UniformBuffer> RenderPassCollectionView::GetProjectionUniform() const
    {
        return m_RenderPassCollectionScope.GetProjectionUniform();
    }

    Shared<UniformBuffer> RenderPassCollectionView::GetProjectionViewUniform() const
    {
        return m_RenderPassCollectionScope.GetProjectionViewUniform();
    }

    Shared<UniformBuffer> RenderPassCollectionView::GetPositionUniform() const
    {
        return m_RenderPassCollectionScope.GetPositionUniform();
    }

    Shared<UniformBuffer> RenderPassCollectionView::GetImageSizeUniform() const
    {
        return m_RenderPassCollectionScope.GetImageSizeUniform();
    }

    Shared<UniformBuffer> RenderPassCollectionView::GetViewUniform() const
    {
        return m_RenderPassCollectionScope.GetViewUniform();
    }

    const  PiplineSharedBaseVec& RenderPassCollectionView::GetRenderPipline() const
    {
        return m_RenderPassCollectionScope.GetRenderPiplineVec();
    }

    const CameraPackege& RenderPassCollectionView::GetCameraPackege() const
    {
        return m_RenderPassCollectionScope.GetCameraPackege();
    }

    Span<const ShaderDrawResource> RenderPassCollectionView::GetShaderDrawResource() const
    {
        return m_RenderPassCollectionScope.GetShaderDrawResourceSpan();
    }

    const std::array<Plane, 6>& RenderPassCollectionView::GetCameraFrustum() const
    {
        return m_RenderPassCollectionScope.GetCameraFrustum();
    }

    Shared<RenderTarget> RenderPassCollectionView::GetRenderTarget() const
    {
        return m_RenderPassCollectionScope.GetRenderTarget();
    }

    Shared<Framebuffer> RenderPassCollectionView::GetFramebuffer() const
    {
        return m_RenderPassCollectionScope.GetFramebuffer();
    }


    const std::string& RenderPassCollectionView::GetName() const
    {
        return m_RenderPassCollectionScope.GetName();
    }

    bool RenderPassCollectionView::IsEmpty() const
    {
        return m_RenderPassCollectionScope.IsEmpty();
    }

    RenderPassCollectionView& RenderPassCollectionView::operator=(const RenderPassCollectionView& right)
    {
        m_RenderPassCollectionScope = right.m_RenderPassCollectionScope;
        return *this;
    }

    RenderPassCollectionView::RenderPassCollectionView(RenderPassCollectionScope renderPassCollectionScope)
        : m_RenderPassCollectionScope(renderPassCollectionScope)
    {
    }
}
