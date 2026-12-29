#pragma once
// RenderPassCollection created in Project Rynex-Rendering on 25/12/2026.
#include <Rynex/Renderer/Camera/Camera.h>
#include <Rynex/Renderer/Rendering/PiplineVec.h>
#include <Rynex/Renderer/Rendering/RenderTarget.h>

namespace Rynex {


    class RenderPassCollection;
    struct RenderPass;

    class RenderPassCollectionScope
    {
    public:
        RenderPassCollectionScope() = delete;
        RenderPassCollectionScope(const RenderPassCollectionScope&) = delete;
        RenderPassCollectionScope& operator=(const RenderPassCollectionScope&) = delete;

        ~RenderPassCollectionScope() = default;

        // The view points into the own storage, a copy would point into the wrong object.

        void SetName(const std::string& name);
        void SetRenderCamera(const glm::mat4& model, const Camera& camera);

        PiplineSharedBaseVec& GetRenderPipline();
        void SetRenderTarget(const Shared<RenderTarget>& renderTarget);
        // imageSize [ Size(x,y) / Offset(z,w) ]
        void SetViewSize(const glm::ivec4& imageSize);
        void SetViewSizeUniform();
        void SetShaderDrawResource(Span<const ShaderDrawResource> shaderDrawResourceSpan);
        void ResetPipline();
        void ClearPipline();
    private:
        explicit RenderPassCollectionScope(RenderPass* renderPassPtr);


        // Makes sure the current slot exists. Can reallocate, old RenderPass references get invalid.
        void SetCameraData(const glm::mat4& model, const Camera& camera);
        void InitCameraUniformBuffer();
        void InitImageSizeUniformBuffer();
        void SetCameraUniformBuffer();

    // private member variable ------------------------------------------------------------------------------------------------
        RenderPass* m_RenderPassPtr;
        friend RenderPassCollection;
    };



}
