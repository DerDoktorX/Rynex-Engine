// RenderPassCollection created in Project Rynex-Rendering on 25/12/2026.
#include <rypch.h>
#include "RenderPassCollection.h"

#include <Rynex/Renderer/RenderMath.h>


namespace Rynex {
    RenderPassCollection::RenderPassCollection()
        : m_RenderPassStorage()
        , m_RenderPassCollectionView(nullptr)
    {
    }

    RenderPassCollection::~RenderPassCollection()
    {
        for (RenderPass& renderPass : m_RenderPassStorage)
        {
            RY_DESTROY_REF(renderPass.m_RenderTarget);
            RY_DESTROY_REF(renderPass.m_ImageSizeUB);
            RY_DESTROY_REF(renderPass.m_CameraDataPackBufferUB);
            RY_DESTROY_REF(renderPass.m_ProjectionViewMatrixUB);
            RY_DESTROY_REF(renderPass.m_ProjectionMatrixUB);
            RY_DESTROY_REF(renderPass.m_ViewMatrixUB);
            RY_DESTROY_REF(renderPass.m_PositionUB);

            PiplineSharedBaseVec& piplineSharedBaseVec = renderPass.m_PiplineRefBaseVec;
            piplineSharedBaseVec.Destroy();

            renderPass.m_Name.clear();
        }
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
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        renderPassPtr->m_RenderTarget = renderTarget;
    }

    void RenderPassCollection::SetViewSize(const glm::ivec4& imageSize)
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        renderPassPtr->m_ImageSize = imageSize;
    }

    void RenderPassCollection::Next()
    {
        m_RenderPassStorage.Check();
        m_RenderPassCollectionView = RenderPassCollectionView(
            m_RenderPassStorage.GetDataEndPtr()
        );
    }

    void RenderPassCollection::ResetPipline()
    {
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        PiplineSharedBaseVec& piplineSharedBaseVec = renderPassPtr->m_PiplineRefBaseVec;
        piplineSharedBaseVec.ResetFramePipline();
    }

    void RenderPassCollection::ClearPipline()
    {
        ResetPipline();
        RenderPass* renderPassPtr = m_RenderPassStorage.GetDataEndPtr();
        Shared<RenderTarget>& renderTarget = renderPassPtr->m_RenderTarget;
        renderTarget->ClearPiplineList();
        renderTarget->ClearAlphaPiplineList();
        renderTarget->ClearShaderDrawList();
    }

    void RenderPassCollection::ResetFrame()
    {
        m_RenderPassStorage.Reset();
        m_RenderPassCollectionView = RenderPassCollectionView(
            nullptr
        );
    }

    RenderPassCollectionView RenderPassCollection::GetRenderPassScope(uint32_t scopeIndex)
    {
        const uint32_t count = m_RenderPassStorage.GetCurentCount<uint32_t>();
        RY_CORE_ASSERT(scopeIndex < count, "index: {} outside valid range off {}!", scopeIndex, count);
        RenderPass const* const renderPassPtr = m_RenderPassStorage.GetPtr(scopeIndex);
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

    uint32_t RenderPassCollection::GetCount() const
    {
        return m_RenderPassStorage.GetCurentCount<uint32_t>();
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

    uint32_t RenderPassCollection::GetIndex() const
    {
        const uint32_t count = GetCount();
        const uint32_t index = count - 1;
        return index;
    }

}
