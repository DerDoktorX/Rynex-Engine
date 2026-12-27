#pragma once
// RenderPassCollectionView created in Project Rynex-Rendering on 27/12/2026.
#include <Rynex/Renderer/Camera/Camera.h>
#include <Rynex/Renderer/Rendering/PiplineVec.h>
#include <Rynex/Renderer/Rendering/RenderTarget.h>

namespace Rynex {
    class RenderPassCollection;

    struct CameraPackege
    {
        glm::mat4 m_ViewMatrix;
        glm::mat4 m_ProjectionMatrix;
        glm::mat4 m_ViewProjectionMatrix; // VP
        // glm::mat4 ScaledTransformViewProjectionMatrix; // Matrix: STVP  that is M = VP * 0.5 + 0.5, for texure world space
        glm::vec4 m_Position;
        glm::vec4 m_Direction;
    };
    struct RenderPass
    {
        std::string m_Name;
        glm::mat4 m_ModelMatrix;
        CameraPackege m_CameraDataPackege;
        glm::ivec4 m_ImageSize;
        glm::mat4 m_DebugMatrix;
        std::array<Plane, 6> m_BoundingArray;
        PiplineSharedBaseVec m_PiplineRefBaseVec;
        std::vector<ShaderDrawResource> m_ShaderDrawVec;

        Shared<RenderTarget> m_RenderTarget;
        Shared<UniformBuffer> m_ViewMatrixUB;
        Shared<UniformBuffer> m_ProjectionMatrixUB;
        Shared<UniformBuffer> m_ProjectionViewMatrixUB;
        Shared<UniformBuffer> m_PositionUB;
        Shared<UniformBuffer> m_CameraDataPackBufferUB;
        Shared<UniformBuffer> m_ImageSizeUB;
        Shared<UniformBuffer> m_DirectionUB;

        RenderPass() = default;
        RenderPass(const RenderPass&) = default;
    };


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

        inline RenderPassCollectionView& operator=(const RenderPassCollectionView& right);
    private:

        explicit RenderPassCollectionView(RenderPass const* renderPass);

    // private member variable -----------------------------------------------------------------------------------------------
        RenderPass const* m_RenderPassPtr;
    // private member variable -----------------------------------------------------------------------------------------------
        friend RenderPassCollection;
    };

}
