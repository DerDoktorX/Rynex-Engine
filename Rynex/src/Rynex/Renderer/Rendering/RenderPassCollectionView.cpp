// RenderPassCollectionView created in Project Rynex-Rendering on 27/12/2026.
#include <rypch.h>
#include "RenderPassCollectionView.h"


namespace Rynex {


    Shared<UniformBuffer> RenderPassCollectionView::GetPackegeCameraUniform() const
    {
        return m_RenderPassPtr->m_CameraDataPackBufferUB;
    }

    Shared<UniformBuffer> RenderPassCollectionView::GetProjectionUniform() const
    {
        return m_RenderPassPtr->m_ProjectionMatrixUB;
    }

    Shared<UniformBuffer> RenderPassCollectionView::GetProjectionViewUniform() const
    {
        return m_RenderPassPtr->m_ProjectionViewMatrixUB;
    }

    Shared<UniformBuffer> RenderPassCollectionView::GetPositionUniform() const
    {
        return m_RenderPassPtr->m_PositionUB;
    }

    Shared<UniformBuffer> RenderPassCollectionView::GetImageSizeUniform() const
    {
        return m_RenderPassPtr->m_DirectionUB;
    }

    Shared<UniformBuffer> RenderPassCollectionView::GetViewUniform() const
    {
        return m_RenderPassPtr->m_ViewMatrixUB;
    }

    const  PiplineSharedBaseVec& RenderPassCollectionView::GetRenderPipline() const
    {
        return m_RenderPassPtr->m_PiplineRefBaseVec;
    }

    const CameraPackege& RenderPassCollectionView::GetCameraPackege() const
    {
        return m_RenderPassPtr->m_CameraDataPackege;
    }

    Span<const ShaderDrawResource> RenderPassCollectionView::GetShaderDrawResource() const
    {
        const std::vector<ShaderDrawResource>& shaderDrawResourceVec = m_RenderPassPtr->m_ShaderDrawVec;
        const Span<const ShaderDrawResource> shaderDrawResourceSpan(
            shaderDrawResourceVec.data(), shaderDrawResourceVec.size()
        );
        return shaderDrawResourceSpan;
    }

    const std::array<Plane, 6>& RenderPassCollectionView::GetCameraFrustum() const
    {
        return m_RenderPassPtr->m_BoundingArray;
    }

    Shared<RenderTarget> RenderPassCollectionView::GetRenderTarget() const
    {
        return m_RenderPassPtr->m_RenderTarget;
    }

    Shared<Framebuffer> RenderPassCollectionView::GetFramebuffer() const
    {
        const Shared<RenderTarget>& renderTarget = m_RenderPassPtr->m_RenderTarget;
        return renderTarget->GetFramebuffer();
    }


    const std::string& RenderPassCollectionView::GetName() const
    {
        return m_RenderPassPtr->m_Name;
    }

    bool RenderPassCollectionView::IsEmpty() const
    {
        return nullptr == m_RenderPassPtr;
    }

    RenderPassCollectionView& RenderPassCollectionView::operator=(const RenderPassCollectionView& right)
    {
        m_RenderPassPtr = right.m_RenderPassPtr;
        return *this;
    }

    RenderPassCollectionView::RenderPassCollectionView(RenderPass const* renderPass)
        : m_RenderPassPtr(renderPass)
    {
    }
}
