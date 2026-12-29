// RenderPassCollection created in Project Rynex-Rendering on 25/12/2026.
#include <rypch.h>
#include "RenderPassCollection.h"

#include <Rynex/Renderer/RenderMath.h>
#include <Rynex/Renderer/Rendering/RenderPassCollectionScope.h>


namespace Rynex {
    RenderPassCollection::RenderPassCollection()
        : m_RenderPassStorage()
        , m_RenderPassCollectionView(nullptr)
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
        RenderPassCollectionScope scope = GetRenderPassCollectionScope();
        scope.SetName(name);
    }

    void RenderPassCollection::SetRenderCamera(const glm::mat4& model, const Camera& camera)
    {
        RenderPassCollectionScope scope = GetRenderPassCollectionScope();
        scope.SetRenderCamera(model, camera);
    }

    void RenderPassCollection::SetRenderTarget(const Shared<RenderTarget>& renderTarget)
    {
        RenderPassCollectionScope scope = GetRenderPassCollectionScope();
        scope.SetRenderTarget(renderTarget);
    }

    void RenderPassCollection::SetViewSize(const glm::ivec4& imageSize)
    {
        RenderPassCollectionScope scope = GetRenderPassCollectionScope();
        scope.SetViewSize(imageSize);
    }

    void RenderPassCollection::SetViewSizeUniform()
    {
        RenderPassCollectionScope scope = GetRenderPassCollectionScope();
        scope.SetViewSizeUniform();
    }

    void RenderPassCollection::SetShaderDrawResource(const Span<const ShaderDrawResource> shaderDrawResourceSpan)
    {
        RenderPassCollectionScope scope = GetRenderPassCollectionScope();
        scope.SetShaderDrawResource(shaderDrawResourceSpan);
    }


    void RenderPassCollection::Prepare()
    {
        m_RenderPassStorage.Check();
        m_RenderPassCollectionView = RenderPassCollectionView(
            m_RenderPassStorage.GetDataEndPtr()
        );
    }

    void RenderPassCollection::Next()
    {
        m_RenderPassStorage.Incroment();

        Prepare();
        const uint32_t maxCount = 4;
        const uint32_t count = m_RenderPassStorage.GetCurentCount<uint32_t>();
        RY_CORE_ASSERT(maxCount < count, "outside expect Range");

    }

    void RenderPassCollection::ResetPipline()
    {
        RenderPassCollectionScope scope = GetRenderPassCollectionScope();
        scope.ResetPipline();
    }

    void RenderPassCollection::ClearPipline()
    {
        RenderPassCollectionScope scope = GetRenderPassCollectionScope();
        scope.ClearPipline();
    }

    void RenderPassCollection::ResetFrame()
    {
        m_RenderPassStorage.Reset();
        Prepare();
    }

    RenderPassCollectionView RenderPassCollection::GetRenderPassView(const uint32_t viewIndex) const
    {
        const uint32_t count = GetCount();
        RY_CORE_ASSERT(viewIndex < count, "index: {} outside valid range off {}!", viewIndex, count);
        RenderPass const* renderPassPtr = m_RenderPassStorage.GetPtr(viewIndex);
        const RenderPassCollectionView view(
            renderPassPtr
        );
        return view;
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
        return m_RenderPassCollectionView.GetPackegeCameraUniform();
    }

    Shared<UniformBuffer> RenderPassCollection::GetProjectionUniform() const
    {
        return m_RenderPassCollectionView.GetProjectionUniform();
    }

    Shared<UniformBuffer> RenderPassCollection::GetProjectionViewUniform() const
    {
        return m_RenderPassCollectionView.GetProjectionViewUniform();
    }

    Shared<UniformBuffer> RenderPassCollection::GetPositionUniform() const
    {
        return m_RenderPassCollectionView.GetPositionUniform();
    }

    Shared<UniformBuffer> RenderPassCollection::GetImageSizeUniform() const
    {
        return m_RenderPassCollectionView.GetImageSizeUniform();
    }

    Shared<UniformBuffer> RenderPassCollection::GetViewUniform() const
    {
        return m_RenderPassCollectionView.GetViewUniform();
    }

    PiplineSharedBaseVec& RenderPassCollection::GetRenderPipline()
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        return renderPassPtr->m_PiplineRefBaseVec;
    }

    const PiplineSharedBaseVec& RenderPassCollection::GetRenderPipline() const
    {
        return m_RenderPassCollectionView.GetRenderPipline();
    }

    const CameraPackege& RenderPassCollection::GetCameraPackege() const
    {
        return m_RenderPassCollectionView.GetCameraPackege();
    }

    Span<const ShaderDrawResource> RenderPassCollection::GetShaderDrawResource() const
    {
        return m_RenderPassCollectionView.GetShaderDrawResource();
    }

    const std::array<Plane, 6>& RenderPassCollection::GetCameraFrustum() const
    {
        return m_RenderPassCollectionView.GetCameraFrustum();
    }

    Shared<RenderTarget> RenderPassCollection::GetRenderTarget() const
    {
        return m_RenderPassCollectionView.GetRenderTarget();
    }

    Shared<Framebuffer> RenderPassCollection::GetFramebuffer() const
    {
        return m_RenderPassCollectionView.GetFramebuffer();
    }

    const std::string& RenderPassCollection::GetName() const
    {
        return m_RenderPassCollectionView.GetName();
    }

    bool RenderPassCollection::IsEmpty() const
    {
        return m_RenderPassCollectionView.IsEmpty() || m_RenderPassStorage.IsEmpty();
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
