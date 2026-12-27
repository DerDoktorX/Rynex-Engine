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

        void SetName(const std::string& name);
        void SetRenderCamera(const glm::mat4& model, const Camera& camera);
        void SetRenderTarget(const Shared<RenderTarget>& renderTarget);
        void SetViewSize(const glm::ivec4& imageSize);
        void Next();

        void ResetPipline();
        void ClearPipline();
        void ResetFrame();


        void RenderingPass(StatusRenderPasses& statePass, int mode);

        RenderPassCollectionView GetRenderPassScope(uint32_t scopeIndex);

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
        uint32_t GetIndex() const;
        uint32_t GetCount() const;

    // public member variable -------------------------------------------------------------------------------------------------
    private:
        static void SetCameraData(RenderPass* renderPassPtr, const glm::mat4& model, const Camera& camera);
        static void SetCameraUniformBuffer(RenderPass* renderPassPtr);
        static void InitCameraUniformBuffer(RenderPass* renderPassPtr);
    // private static methode -------------------------------------------------------------------------------------------------
    // private member methode -------------------------------------------------------------------------------------------------
    // private member variable ------------------------------------------------------------------------------------------------
        Memory::StoreSubmite<RenderPass> m_RenderPassStorage;
        // Read current RenderPass, no double implementation problem with getters methodes.
        RenderPassCollectionView m_RenderPassCollectionView;
    };


}
