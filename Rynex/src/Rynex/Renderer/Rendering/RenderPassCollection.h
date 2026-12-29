#pragma once
// RenderPassCollection created in Project Rynex-Rendering on 25/12/2026.
#include <Rynex/Renderer/Rendering/RenderPassCollectionView.h>
#include <Rynex/Renderer/Rendering/StoreSubmite.h>

namespace Rynex {

    struct StatusRenderPasses
    {
        int64_t m_TimeElapsed;
        uint32_t m_DrawCallsCount;
        uint32_t m_PiplineCallsCount;
    };

    class RenderPassCollection
    {
    public:
        RenderPassCollection();
        ~RenderPassCollection();

        // The view points into the own storage, a copy would point into the wrong object.
        RenderPassCollection(const RenderPassCollection&) = delete;
        RenderPassCollection& operator=(const RenderPassCollection&) = delete;

        void SetName(const std::string& name);
        void SetRenderCamera(const glm::mat4& model, const Camera& camera);


        void SetRenderTarget(const Shared<RenderTarget>& renderTarget);
        // imageSize [ Size(x,y) / Offset(z,w) ]
        void SetViewSize(const glm::ivec4& imageSize);
        void SetViewSizeUniform();
        void SetShaderDrawResource(Span<const ShaderDrawResource> shaderDrawResourceSpan);
        void SetShaderDrawResource(uint32_t index, Span<const ShaderDrawResource> shaderDrawResourceSpan);


        // Commits the current slot and prepares the following one.
        void Next();

        void ResetPipline();
        void ClearPipline();
        void ClearPipline(uint32_t index);
        void ResetFrame();

        // Only committed passes [0, GetCount()).
        RenderPassCollectionView GetRenderPassView(uint32_t viewIndex) const;

        Shared<UniformBuffer> GetPackegeCameraUniform() const;
        Shared<UniformBuffer> GetProjectionUniform() const;
        Shared<UniformBuffer> GetProjectionViewUniform() const;
        Shared<UniformBuffer> GetPositionUniform() const;
        Shared<UniformBuffer> GetImageSizeUniform() const;
        Shared<UniformBuffer> GetViewUniform() const;
        PiplineSharedBaseVec& GetRenderPipline();
        PiplineSharedBaseVec& GetRenderPipline(uint32_t index);
        const PiplineSharedBaseVec& GetRenderPipline() const;

        const CameraPackege& GetCameraPackege() const;
        Span<const ShaderDrawResource> GetShaderDrawResource() const;
        const std::array<Plane, 6>& GetCameraFrustum() const;
        Shared<RenderTarget> GetRenderTarget() const;
        Shared<Framebuffer> GetFramebuffer() const;

        const std::string& GetName() const;
        bool IsEmpty() const;
        uint32_t GetIndex() const;
        uint32_t GetCount() const;


    private:
        static void SetCameraData(RenderPass* renderPassPtr, const glm::mat4& model, const Camera& camera);
        static void SetCameraUniformBuffer(RenderPass* renderPassPtr);
        static void InitCameraUniformBuffer(RenderPass* renderPassPtr);
        static void InitImageSizeUniformBuffer(RenderPass* renderPassPtr);
        static void ResetPipline(RenderPass* renderPassPtr);
        static void ClearPipline(RenderPass* renderPassPtr);
        static void SetShaderDrawResource(RenderPass* renderPassPtr, Span<const ShaderDrawResource> shaderDrawResourceSpan);

        // Makes sure the current slot exists. Can reallocate, old RenderPass references get invalid.
        void Prepare();

    // private member variable ------------------------------------------------------------------------------------------------
        Memory::StoreSubmite<RenderPass> m_RenderPassStorage;
        // Read current RenderPass, no double implementation problem with getters methods.
        RenderPassCollectionView m_RenderPassCollectionView;
    };


}
