// RenderPassCollectionScope created in Project Rynex-Rendering on 25/12/2026.
#include <rypch.h>
#include "RenderPassCollectionScope.h"

#include <Rynex/Renderer/RenderMath.h>
#include <Rynex/Renderer/RenderPassCollection/RenderPassCollection.h>
#include <Rynex/Renderer/Rendering/PiplineVec.h>

namespace Rynex {
    RenderPassCollectionScope::RenderPassCollectionScope(RenderPass* renderPassPtr)
        : m_RenderPassPtr(renderPassPtr)
    {
    }

    RenderPassCollectionScope& RenderPassCollectionScope::operator=(const RenderPassCollectionScope& right)
    {
        m_RenderPassPtr = right.m_RenderPassPtr;
        return *this;
    }

    void RenderPassCollectionScope::SetName(const std::string& name)
    {
        m_RenderPassPtr->m_Name = name;
    }

    void RenderPassCollectionScope::SetRenderCamera(const glm::mat4& model, const Camera& camera)
    {
        SetCameraData(model, camera);
        SetCameraUniformBuffer();
    }

    PiplineSharedBaseVec& RenderPassCollectionScope::GetRenderPiplineVec()
    {
        return m_RenderPassPtr->m_PiplineRefBaseVec;
    }

    void RenderPassCollectionScope::SetRenderTarget(const Shared<RenderTarget>& renderTarget)
    {
        RY_CORE_ASSERT(nullptr != renderTarget, "RenderTarget is expected to be set!");
        const glm::vec4& viewSize = renderTarget->GetRenderViewSize();
        const glm::ivec4 viewSizeInt = static_cast<glm::ivec4>(viewSize);

        m_RenderPassPtr->m_RenderTarget = renderTarget;
        SetViewSize(viewSizeInt);
    }

    void RenderPassCollectionScope::SetViewSize(const glm::ivec4& imageSize)
    {
        m_RenderPassPtr->m_ImageSize = imageSize;
        if (nullptr != m_RenderPassPtr->m_RenderTarget)
        {
            m_RenderPassPtr->m_RenderTarget->ResizeView(imageSize);
        }
        SetViewSizeUniform();
    }

    void RenderPassCollectionScope::SetViewSizeUniform()
    {
        if (nullptr == m_RenderPassPtr->m_ImageSizeUB)
        {
            InitImageSizeUniformBuffer();
            return;
        }
        m_RenderPassPtr->m_ImageSizeUB->SetData(&(m_RenderPassPtr->m_ImageSize), sizeof((m_RenderPassPtr->m_ImageSize)));
    }

    void RenderPassCollectionScope::SetShaderDrawResource(Span<const ShaderDrawResource> shaderDrawResourceSpan)
    {
        std::vector<ShaderDrawResource>& shaderDrawResourceVec = m_RenderPassPtr->m_ShaderDrawVec;
        shaderDrawResourceVec.insert(shaderDrawResourceVec.end(), shaderDrawResourceSpan.begin(), shaderDrawResourceSpan.end());
    }

    void RenderPassCollectionScope::ResetPipline()
    {
        PiplineSharedBaseVec& piplineSharedBaseVec = m_RenderPassPtr->m_PiplineRefBaseVec;
        piplineSharedBaseVec.ResetFramePipline();
        m_RenderPassPtr->m_ShaderDrawVec.clear();
    }

    void RenderPassCollectionScope::ClearPipline()
    {
        ResetPipline();
        Shared<RenderTarget>& renderTarget = m_RenderPassPtr->m_RenderTarget;
        RY_CORE_ASSERT(nullptr != renderTarget, "RenderTarget is expected to be set!");
        renderTarget->ClearPiplineList();
        renderTarget->ClearShaderDrawList();
    }

    void RenderPassCollectionScope::SetCameraData(const glm::mat4& model, const Camera& camera)
    {
        m_RenderPassPtr->m_ModelMatrix = model;
        CameraPackege& packege = m_RenderPassPtr->m_CameraDataPackege;
        packege.m_ViewMatrix = glm::inverse(m_RenderPassPtr->m_ModelMatrix);
        packege.m_Position = glm::vec4(m_RenderPassPtr->m_ModelMatrix[3]);
        packege.m_Direction = glm::vec4(
            packege.m_ViewMatrix[0].z,
            packege.m_ViewMatrix[1].z,
            packege.m_ViewMatrix[2].z,
            0.0f
        ); // NOT FORWARD DIRECTION
        packege.m_ProjectionMatrix = camera.GetProjection();
        packege.m_ViewProjectionMatrix = packege.m_ProjectionMatrix * packege.m_ViewMatrix;

        m_RenderPassPtr->m_BoundingArray = Math::CreateFrustum(packege.m_ViewProjectionMatrix);
    }

    void RenderPassCollectionScope::SetCameraUniformBuffer()
    {
        if (nullptr == m_RenderPassPtr->m_ProjectionMatrixUB)
        {
            InitCameraUniformBuffer();
            return;
        }
        const CameraPackege& packege = m_RenderPassPtr->m_CameraDataPackege;
        m_RenderPassPtr->m_ProjectionMatrixUB->SetData(&(packege.m_ProjectionMatrix), sizeof(packege.m_ProjectionMatrix));
        m_RenderPassPtr->m_ViewMatrixUB->SetData(&(packege.m_ViewMatrix), sizeof(packege.m_ViewMatrix));
        m_RenderPassPtr->m_ProjectionViewMatrixUB->SetData(&(packege.m_ViewProjectionMatrix), sizeof(packege.m_ViewProjectionMatrix));
        m_RenderPassPtr->m_PositionUB->SetData(&(packege.m_Position), sizeof(packege.m_Position));
        m_RenderPassPtr->m_DirectionUB->SetData(&(packege.m_Direction), sizeof(packege.m_Direction));
        m_RenderPassPtr->m_CameraDataPackBufferUB->SetData(&packege, sizeof(packege));
    }

    void RenderPassCollectionScope::InitCameraUniformBuffer()
    {
        const CameraPackege& packege = m_RenderPassPtr->m_CameraDataPackege;
        m_RenderPassPtr->m_ProjectionMatrixUB = UniformBuffer::Create(
            std::addressof(packege.m_ProjectionMatrix), sizeof(packege.m_ProjectionMatrix)
            , { {SDT::Float4x4, "ProjectionMatrix"} }
            , BufferFlag::Dynamic
        );
        m_RenderPassPtr->m_ViewMatrixUB = UniformBuffer::Create(
            std::addressof(packege.m_ViewMatrix), sizeof(packege.m_ViewMatrix)
            , { {SDT::Float4x4, "ViewMatrix"} }
            , BufferFlag::Dynamic
        );
        m_RenderPassPtr->m_ProjectionViewMatrixUB = UniformBuffer::Create(
            std::addressof(packege.m_ViewProjectionMatrix), sizeof(packege.m_ViewProjectionMatrix)
            , { {SDT::Float4x4, "ViewProjectionMatrix"} }
            , BufferFlag::Dynamic
        );
        m_RenderPassPtr->m_PositionUB = UniformBuffer::Create(
            std::addressof(packege.m_Position), sizeof(packege.m_Position)
            , { {SDT::Float4, "Position"} }
            , BufferFlag::Dynamic
        );
        m_RenderPassPtr->m_DirectionUB = UniformBuffer::Create(
            std::addressof(packege.m_Direction), sizeof(packege.m_Direction)
            , { {SDT::Float4, "Direction"} }
            , BufferFlag::Dynamic
        );

        m_RenderPassPtr->m_CameraDataPackBufferUB = UniformBuffer::Create(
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

    void RenderPassCollectionScope::InitImageSizeUniformBuffer()
    {
        m_RenderPassPtr->m_ImageSizeUB = UniformBuffer::Create(
            std::addressof(m_RenderPassPtr->m_ImageSize), sizeof(m_RenderPassPtr->m_ImageSize)
            , { {SDT::Int4, "ImageSize"} }
            , BufferFlag::Dynamic
        );
    }

    Shared<UniformBuffer> RenderPassCollectionScope::GetPackegeCameraUniform() const
    {
        return m_RenderPassPtr->m_CameraDataPackBufferUB;
    }

    Shared<UniformBuffer> RenderPassCollectionScope::GetProjectionUniform() const
    {
        return m_RenderPassPtr->m_ProjectionMatrixUB;
    }

    Shared<UniformBuffer> RenderPassCollectionScope::GetProjectionViewUniform() const
    {
        return m_RenderPassPtr->m_ProjectionViewMatrixUB;
    }

    Shared<UniformBuffer> RenderPassCollectionScope::GetPositionUniform() const
    {
        return m_RenderPassPtr->m_PositionUB;
    }

    Shared<UniformBuffer> RenderPassCollectionScope::GetImageSizeUniform() const
    {
        return m_RenderPassPtr->m_DirectionUB;
    }

    Shared<UniformBuffer> RenderPassCollectionScope::GetViewUniform() const
    {
        return m_RenderPassPtr->m_ViewMatrixUB;
    }

    const  PiplineSharedBaseVec& RenderPassCollectionScope::GetRenderPiplineVec() const
    {
        return m_RenderPassPtr->m_PiplineRefBaseVec;
    }

    const CameraPackege& RenderPassCollectionScope::GetCameraPackege() const
    {
        return m_RenderPassPtr->m_CameraDataPackege;
    }

    Span<const ShaderDrawResource> RenderPassCollectionScope::GetShaderDrawResourceSpan() const
    {
        const std::vector<ShaderDrawResource>& shaderDrawResourceVec = m_RenderPassPtr->m_ShaderDrawVec;
        const Span<const ShaderDrawResource> shaderDrawResourceSpan(
            shaderDrawResourceVec.data(), shaderDrawResourceVec.size()
        );
        return shaderDrawResourceSpan;
    }

    Span<ShaderDrawResource> RenderPassCollectionScope::GetShaderDrawResourceSpan()
    {
        std::vector<ShaderDrawResource>& shaderDrawResourceVec = m_RenderPassPtr->m_ShaderDrawVec;
        const Span<ShaderDrawResource> shaderDrawResourceSpan(
            shaderDrawResourceVec.data(), shaderDrawResourceVec.size()
        );
        return shaderDrawResourceSpan;
    }

    Span<const Shared<PiplineRenderBase>> RenderPassCollectionScope::GetRenderPiplineSpan() const
    {
        const PiplineSharedBaseVec& piplineSharedBaseVec = m_RenderPassPtr->m_PiplineRefBaseVec;
        const Span<const Shared<PiplineRenderBase>> shaderDrawResourceSpan(
            piplineSharedBaseVec.GetData(), piplineSharedBaseVec.GetIndexSize()
        );
        return shaderDrawResourceSpan;
    }

    Span<Shared<PiplineRenderBase>> RenderPassCollectionScope::GetRenderPiplineSpan()
    {
        PiplineSharedBaseVec& piplineSharedBaseVec = m_RenderPassPtr->m_PiplineRefBaseVec;
        const Span<Shared<PiplineRenderBase>> shaderDrawResourceSpan(
            piplineSharedBaseVec.GetData(), piplineSharedBaseVec.GetIndexSize()
        );
        return shaderDrawResourceSpan;
    }

    const std::array<Plane, 6>& RenderPassCollectionScope::GetCameraFrustum() const
    {
        return m_RenderPassPtr->m_BoundingArray;
    }

    Shared<RenderTarget> RenderPassCollectionScope::GetRenderTarget() const
    {
        return m_RenderPassPtr->m_RenderTarget;
    }

    Shared<Framebuffer> RenderPassCollectionScope::GetFramebuffer() const
    {
        const Shared<RenderTarget>& renderTarget = m_RenderPassPtr->m_RenderTarget;
        return renderTarget->GetFramebuffer();
    }


    const std::string& RenderPassCollectionScope::GetName() const
    {
        return m_RenderPassPtr->m_Name;
    }

    bool RenderPassCollectionScope::IsEmpty() const
    {
        return nullptr == m_RenderPassPtr;
    }





}
