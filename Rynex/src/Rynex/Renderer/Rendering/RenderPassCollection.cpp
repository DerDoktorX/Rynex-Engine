// RenderPassCollection created in Project Rynex-Rendering on 25/12/2026.
#include <rypch.h>
#include "RenderPassCollection.h"

#include <Rynex/Renderer/RenderMath.h>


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
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        renderPassPtr->m_Name = name;
    }

    void RenderPassCollection::SetRenderCamera(const glm::mat4& model, const Camera& camera)
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        SetCameraData(renderPassPtr, model, camera);
        SetCameraUniformBuffer(renderPassPtr);
    }

    void RenderPassCollection::SetRenderTarget(const Shared<RenderTarget>& renderTarget)
    {
        RY_CORE_ASSERT(nullptr != renderTarget, "RenderTarget is expected to be set!");
        const glm::vec4& viewSize = renderTarget->GetRenderViewSize();
        const glm::ivec4 viewSizeInt = static_cast<glm::ivec4>(viewSize);

        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        renderPassPtr->m_RenderTarget = renderTarget;
        SetViewSize(viewSizeInt);
    }

    void RenderPassCollection::SetViewSize(const glm::ivec4& imageSize)
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        renderPassPtr->m_ImageSize = imageSize;
        if (nullptr != renderPassPtr->m_RenderTarget)
        {
            renderPassPtr->m_RenderTarget->ResizeView(imageSize);
        }
        SetViewSizeUniform();
    }

    void RenderPassCollection::SetViewSizeUniform()
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        if (nullptr == renderPassPtr->m_ImageSizeUB)
        {
            InitImageSizeUniformBuffer(renderPassPtr);
            return;
        }
        renderPassPtr->m_ImageSizeUB->SetData(&(renderPassPtr->m_ImageSize), sizeof((renderPassPtr->m_ImageSize)));
    }

    void RenderPassCollection::SetShaderDrawResource(Span<const ShaderDrawResource> shaderDrawResourceSpan)
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        SetShaderDrawResource(renderPassPtr, shaderDrawResourceSpan);
    }

    void RenderPassCollection::SetShaderDrawResource(const uint32_t index, Span<const ShaderDrawResource> shaderDrawResourceSpan)
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetPtr(index);
        SetShaderDrawResource(renderPassPtr, shaderDrawResourceSpan);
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
    }

    void RenderPassCollection::ResetPipline()
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        ResetPipline(renderPassPtr);
    }

    void RenderPassCollection::ClearPipline()
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        ClearPipline(renderPassPtr);
    }

    void RenderPassCollection::ClearPipline(const uint32_t index)
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetPtr(index);
        ClearPipline(renderPassPtr);
    }

    void RenderPassCollection::ResetFrame()
    {
        m_RenderPassStorage.Reset();
        Prepare();
    }



    RenderPassCollectionView RenderPassCollection::GetRenderPassView(const uint32_t scopeIndex) const
    {
        const uint32_t count = GetCount();
        RY_CORE_ASSERT(scopeIndex < count, "index: {} outside valid range off {}!", scopeIndex, count);
        RenderPass const* renderPassPtr = m_RenderPassStorage.GetPtr(scopeIndex);
        const RenderPassCollectionView view(
            renderPassPtr
        );
        return view;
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

    PiplineSharedBaseVec& RenderPassCollection::GetRenderPipline(const uint32_t index)
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetPtr(index);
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

    void RenderPassCollection::SetCameraData(RenderPass* renderPassPtr, const glm::mat4& model, const Camera& camera)
    {
        renderPassPtr->m_ModelMatrix = model;
        CameraPackege& packege = renderPassPtr->m_CameraDataPackege;
        packege.m_ViewMatrix = glm::inverse(renderPassPtr->m_ModelMatrix);
        packege.m_Position = glm::vec4(renderPassPtr->m_ModelMatrix[3]);
        packege.m_Direction = glm::vec4(
            packege.m_ViewMatrix[0].z,
            packege.m_ViewMatrix[1].z,
            packege.m_ViewMatrix[2].z,
            0.0f
        ); // NOT FORWARD DIRECTION
        packege.m_ProjectionMatrix = camera.GetProjection();
        packege.m_ViewProjectionMatrix = packege.m_ProjectionMatrix * packege.m_ViewMatrix;

        renderPassPtr->m_BoundingArray = Math::CreateFrustum(packege.m_ViewProjectionMatrix);
    }

    void RenderPassCollection::SetCameraUniformBuffer(RenderPass* renderPassPtr)
    {
        if (nullptr == renderPassPtr->m_ProjectionMatrixUB)
        {
            InitCameraUniformBuffer(renderPassPtr);
            return;
        }
        const CameraPackege& packege = renderPassPtr->m_CameraDataPackege;
        renderPassPtr->m_ProjectionMatrixUB->SetData(&(packege.m_ProjectionMatrix), sizeof(packege.m_ProjectionMatrix));
        renderPassPtr->m_ViewMatrixUB->SetData(&(packege.m_ViewMatrix), sizeof(packege.m_ViewMatrix));
        renderPassPtr->m_ProjectionViewMatrixUB->SetData(&(packege.m_ViewProjectionMatrix), sizeof(packege.m_ViewProjectionMatrix));
        renderPassPtr->m_PositionUB->SetData(&(packege.m_Position), sizeof(packege.m_Position));
        renderPassPtr->m_DirectionUB->SetData(&(packege.m_Direction), sizeof(packege.m_Direction));
        renderPassPtr->m_CameraDataPackBufferUB->SetData(&packege, sizeof(packege));
    }

    void RenderPassCollection::InitCameraUniformBuffer(RenderPass* renderPassPtr)
    {
        const CameraPackege& packege = renderPassPtr->m_CameraDataPackege;
        renderPassPtr->m_ProjectionMatrixUB = UniformBuffer::Create(
            std::addressof(packege.m_ProjectionMatrix), sizeof(packege.m_ProjectionMatrix)
            , { {SDT::Float4x4, "ProjectionMatrix"} }
            , BufferFlag::Dynamic
        );
        renderPassPtr->m_ViewMatrixUB = UniformBuffer::Create(
            std::addressof(packege.m_ViewMatrix), sizeof(packege.m_ViewMatrix)
            , { {SDT::Float4x4, "ViewMatrix"} }
            , BufferFlag::Dynamic
        );
        renderPassPtr->m_ProjectionViewMatrixUB = UniformBuffer::Create(
            std::addressof(packege.m_ViewProjectionMatrix), sizeof(packege.m_ViewProjectionMatrix)
            , { {SDT::Float4x4, "ViewProjectionMatrix"} }
            , BufferFlag::Dynamic
        );
        renderPassPtr->m_PositionUB = UniformBuffer::Create(
            std::addressof(packege.m_Position), sizeof(packege.m_Position)
            , { {SDT::Float4, "Position"} }
            , BufferFlag::Dynamic
        );
        renderPassPtr->m_DirectionUB = UniformBuffer::Create(
            std::addressof(packege.m_Direction), sizeof(packege.m_Direction)
            , { {SDT::Float4, "Direction"} }
            , BufferFlag::Dynamic
        );

        renderPassPtr->m_CameraDataPackBufferUB = UniformBuffer::Create(
            std::addressof(packege), sizeof(packege)
            , {
                { SDT::Float4x4,	"ViewMatrix" },
                { SDT::Float4x4,	"ProjectionMatrix" },
                { SDT::Float4x4,	"ViewProjectionMatrix" },
                { SDT::Float4,		"Position" },
                { SDT::Float4,		"Direction" }
            }, BufferFlag::Dynamic
        );
    }

    void RenderPassCollection::InitImageSizeUniformBuffer(RenderPass* renderPassPtr)
    {
        renderPassPtr->m_ImageSizeUB = UniformBuffer::Create(
            std::addressof(renderPassPtr->m_ImageSize), sizeof(renderPassPtr->m_ImageSize)
            , { {SDT::Int4, "ImageSize"} }
            , BufferFlag::Dynamic
        );
    }

    void RenderPassCollection::ResetPipline(RenderPass* renderPassPtr)
    {
        PiplineSharedBaseVec& piplineSharedBaseVec = renderPassPtr->m_PiplineRefBaseVec;
        piplineSharedBaseVec.ResetFramePipline();
        renderPassPtr->m_ShaderDrawVec.clear();
    }

    void RenderPassCollection::ClearPipline(RenderPass* renderPassPtr)
    {
        ResetPipline(renderPassPtr);
        Shared<RenderTarget>& renderTarget = renderPassPtr->m_RenderTarget;
        RY_CORE_ASSERT(nullptr != renderTarget, "RenderTarget is expected to be set!");
        renderTarget->ClearPiplineList();
        renderTarget->ClearAlphaPiplineList();
        renderTarget->ClearShaderDrawList();
    }

    void RenderPassCollection::SetShaderDrawResource(RenderPass* renderPassPtr, Span<const ShaderDrawResource> shaderDrawResourceSpan)
    {
        std::vector<ShaderDrawResource>& shaderDrawResourceVec = renderPassPtr->m_ShaderDrawVec;
        shaderDrawResourceVec.insert(shaderDrawResourceVec.end(), shaderDrawResourceSpan.begin(), shaderDrawResourceSpan.end());
    }


}
