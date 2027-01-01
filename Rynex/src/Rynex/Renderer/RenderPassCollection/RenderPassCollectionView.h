#pragma once
// RenderPassCollectionView created in Project Rynex-Rendering on 27/12/2026.
#include <Rynex/Renderer/RenderPassCollection/RenderPassCollectionScope.h>


namespace Rynex {

    class RenderPassCollectionView
    {
    public:
        ~RenderPassCollectionView() = default;
        RenderPassCollectionView(const RenderPassCollectionView&) = default;
        explicit RenderPassCollectionView(RenderPassCollectionView&&) = default;

        Shared<UniformBuffer> GetPackegeCameraUniform() const;
        Shared<UniformBuffer> GetProjectionUniform() const;
        Shared<UniformBuffer> GetProjectionViewUniform() const;
        Shared<UniformBuffer> GetPositionUniform() const;
        Shared<UniformBuffer> GetImageSizeUniform() const;
        Shared<UniformBuffer> GetViewUniform() const;
        const PiplineSharedBaseVec& GetRenderPipline() const;

        const CameraPackege& GetCameraPackege() const;
        Span<const ShaderDrawResource> GetShaderDrawResource() const;
        const std::array<Plane, 6>& GetCameraFrustum() const;
        Shared<RenderTarget> GetRenderTarget() const;
        Shared<Framebuffer> GetFramebuffer() const;
        const std::string& GetName() const;

        bool IsEmpty() const;

        RenderPassCollectionView& operator=(const RenderPassCollectionView& right);
    private:

        explicit RenderPassCollectionView(RenderPassCollectionScope renderPass);


    // private member variable -----------------------------------------------------------------------------------------------
        RenderPassCollectionScope m_RenderPassCollectionScope;
        // friend -----------------------------------------------------------------------------------------------------------------
        friend RenderPassCollection;
        friend RenderPassCollectionScope;
    };

}
