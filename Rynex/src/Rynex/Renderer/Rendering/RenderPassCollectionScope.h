#pragma once
// RenderPassCollection created in Project Rynex-Rendering on 25/12/2026.
#include <Rynex/Renderer/Camera/Camera.h>
#include <Rynex/Renderer/Rendering/PiplineVec.h>
#include <Rynex/Renderer/Rendering/RenderTarget.h>

namespace Rynex {
    class RenderPassCollection;
    class RenderPassCollectionView;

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

    class RenderPassCollectionScope
    {
    public:
        RenderPassCollectionScope() = delete;
        ~RenderPassCollectionScope() = default;

        // The view points into the own storage, a copy would point into the wrong object.

        void SetName(const std::string& name);
        void SetRenderCamera(const glm::mat4& model, const Camera& camera);


        void SetRenderTarget(const Shared<RenderTarget>& renderTarget);
        // imageSize [ Size(x,y) / Offset(z,w) ]
        void SetViewSize(const glm::ivec4& imageSize);
        void SetViewSizeUniform();
        void SetShaderDrawResource(Span<const ShaderDrawResource> shaderDrawResourceSpan);
        void ResetPipline();
        void ClearPipline();

        Shared<UniformBuffer> GetPackegeCameraUniform() const;
        Shared<UniformBuffer> GetProjectionUniform() const;
        Shared<UniformBuffer> GetProjectionViewUniform() const;
        Shared<UniformBuffer> GetPositionUniform() const;
        Shared<UniformBuffer> GetImageSizeUniform() const;
        Shared<UniformBuffer> GetViewUniform() const;
        const PiplineSharedBaseVec& GetRenderPiplineVec() const;
        PiplineSharedBaseVec& GetRenderPiplineVec();


        Span<const ShaderDrawResource> GetShaderDrawResourceSpan() const;
        Span<ShaderDrawResource> GetShaderDrawResourceSpan();

        Span<const Shared<PiplineRenderBase>> GetRenderPiplineSpan() const;
        Span<Shared<PiplineRenderBase>> GetRenderPiplineSpan();

        const CameraPackege& GetCameraPackege() const;

        const std::array<Plane, 6>& GetCameraFrustum() const;
        Shared<RenderTarget> GetRenderTarget() const;
        Shared<Framebuffer> GetFramebuffer() const;
        const std::string& GetName() const;
        bool IsEmpty() const;


    private:
        RenderPassCollectionScope(const RenderPassCollectionScope&) = default;
        explicit RenderPassCollectionScope(RenderPass* renderPassPtr);

        RenderPassCollectionScope& operator=(const RenderPassCollectionScope& right);



        // Makes sure the current slot exists. Can reallocate, old RenderPass references get invalid.
        void SetCameraData(const glm::mat4& model, const Camera& camera);
        void InitCameraUniformBuffer();
        void InitImageSizeUniformBuffer();
        void SetCameraUniformBuffer();

    // private member variable ------------------------------------------------------------------------------------------------
        RenderPass* m_RenderPassPtr;
    // friend -----------------------------------------------------------------------------------------------------------------
        friend RenderPassCollection;
        friend RenderPassCollectionView;
    };



}
