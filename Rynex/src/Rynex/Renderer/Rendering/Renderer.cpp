#include <rypch.h>
#include "Renderer.h"

#include <Rynex/Renderer/RenderMath.h>
#include <Rynex/Renderer/API/Texture.h>
#include <Rynex/Renderer/API/Shader.h>
#include <Rynex/Renderer/Text/Font.h>

#include <Rynex/Renderer/RenderCommand.h>
#include <Rynex/Renderer/Rendering/Render2D/Renderer2D.h>
#include <Rynex/Renderer/Rendering/Render3D/Renderer3D.h>
#include <Rynex/Asset/Base/AssetManager.h>
#include <Rynex/Renderer/PiplineObjects/Piplines/PiplineBase.h>
#include <Rynex/Renderer/RenderPassCollection/RenderPassCollectionScope.h>
#include <Rynex/Renderer/RenderPassCollection/RenderPassCollectionView.h>

#define RY_MULTY_IMAGE_RENDERING 1

namespace Rynex {




	struct Storage
	{
	    static constexpr Renderer::PassIndexUnit s_InvalidIndex = std::numeric_limits<Renderer::PassIndexUnit>::max();
        Renderer::PassIndexUnit m_MainRenderPassIndex = s_InvalidIndex;
		RenderPassCollection m_RenderPassCollection;
	};


	static Scope<Storage> s_Storage;
	static Scope<RenderSettings> s_Settings;

	static Scope<StatusRender> s_State;


	void Renderer::Init()
	{
	    s_Init = true;
	    RenderCommand::Create();

	    s_Storage = CreateScope<Storage>();
	    s_Settings = CreateScope<RenderSettings>();
	    s_State = CreateScope<StatusRender>();

		Renderer2D::Init();
		Renderer3D::Init();

	}

	void Renderer::InitEditor()
	{
        s_EditorInit = true;
		Renderer2D::InitEditor();
		Renderer3D::InitEditor();

	}


	void Renderer::Shutdown()
	{
		AssetManager::Shutdown();
		Renderer2D::Shutdown();
		Renderer3D::Shutdown();
		Texture::Shutdown();
		Shader::Shutdown();
		Font::ResetDefault();

		// The secondary passes are released by the destructor of the RenderPassCollection.


	    RY_DESTROY_SCOPE(s_Storage);
	    RY_DESTROY_SCOPE(s_Settings);
	    RY_DESTROY_SCOPE(s_State);
		RenderCommand::Destroy();
	    s_Init = false;
	}

	void Renderer::ShutdownEditor()
	{
		Renderer2D::ShutdownEditor();
		Renderer3D::ShutdownEditor();

	    s_EditorInit = false;
	}

	void Renderer::BeginFrame()
	{
	    Renderer3D::UpdateEventProxys();
	}

	void Renderer::EndFrame()
	{
	    Renderer3D::FrameFinshed();
	    s_Storage->m_MainRenderPassIndex = GetInvalidRenderPassIndex();
	    s_Storage->m_RenderPassCollection.ResetFrame();
	}

	StatusRender& Renderer::GetStatus()
	{
		return *s_State;
	}

	void Renderer::ClearState()
	{
		s_State->m_SecondaryPasses.clear();
	}






#pragma region SelectedPass
	void Renderer::SetRenderPassName(const PassIndexUnit index, const std::string& name)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.SetName(name);
	}

	void Renderer::SetRenderPassCamera(const PassIndexUnit index, const glm::mat4& model, const Camera& camera)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.SetRenderCamera(model, camera);
	}

	void Renderer::SetRenderPassRenderTarget(const PassIndexUnit index, const Shared<RenderTarget>& target)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.SetRenderTarget(target);
	}

	void Renderer::SetRenderPassViewSize(const PassIndexUnit index, const glm::ivec4& imgeSize)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.SetViewSize(imgeSize);
	}

    Shared<UniformBuffer> Renderer::GetPackegeCameraUniformBuffer(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
        const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetPackegeCameraUniform();
	}

	Shared<UniformBuffer> Renderer::GetProjectionUniformBuffer(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetProjectionUniform();
	}

	Shared<UniformBuffer> Renderer::GetProjectionViewUniformBuffer(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetProjectionViewUniform();
	}

	Shared<UniformBuffer> Renderer::GetPositionUniformBuffer(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetPositionUniform();
	}

	Shared<UniformBuffer> Renderer::GetImageSizeUniformBuffer(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetImageSizeUniform();
	}

	Shared<UniformBuffer> Renderer::GetViewUniformBuffer(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetViewUniform();
	}

	const PiplineSharedBaseVec& Renderer::GetRenderPipline(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetRenderPipline();
	}

    PiplineSharedBaseVec& Renderer::GetRenderPiplineRef(const PassIndexUnit index)
    {
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
        return scope.GetRenderPiplineVec();
    }

    void Renderer::SetShaderDrawResource(const PassIndexUnit index, const Span<const ShaderDrawResource> shaderDrawResourceSpan)
    {
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.SetShaderDrawResource(shaderDrawResourceSpan);
    }

    Span<const ShaderDrawResource> Renderer::GetShaderDrawResource(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetShaderDrawResource();
	}

	const std::array<Plane, 6>& Renderer::GetCameraFrustum(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetCameraFrustum();
	}

	Shared<RenderTarget> Renderer::GetRenderTarget(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetRenderTarget();
	}

	Shared<Framebuffer> Renderer::GetFramebuffer(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetFramebuffer();
	}

	const CameraPackege& Renderer::GetCameraPackege(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
	    return renderPassCollectionView.GetCameraPackege();
	}

	void Renderer::RenderRenderPass(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    RenderPassCollectionScope renderPassCollectionViewScope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
		StatusRenderPasses& status = s_State->m_MainPass;
		const int mode = s_Settings->m_SceneRenderMode;
		if (s_Settings->m_DrawRenderProxy)
		{
			Renderer3D::RenderProxysMain();
		}
		if(s_Settings->useSceneRenderModeInMainPass)
		{
			RenderingPassFromRenderPass(renderPassCollectionViewScope, status, mode);
		}
		else
		{
			RenderingPassFromRenderPass(renderPassCollectionViewScope, status);
		}
	}



	void Renderer::ClearRenderPiplineBase(const PassIndexUnit index)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.ClearPipline();
	}

	bool Renderer::IsInsideViewFrustum(const PassIndexUnit index, const AABB& aabb, const glm::mat4& modelMatrix)
	{
	    RY_CORE_ASSERT(Storage::s_InvalidIndex != index, "index is not valid!");
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassCollectionView(index);
        const std::array<Plane, 6>& cameraFrustum = renderPassCollectionView.GetCameraFrustum();
		return Math::IsInsideViewFrustum(cameraFrustum, aabb, modelMatrix);
	}


#pragma endregion


#pragma region Curent

	Renderer::PassIndexUnit Renderer::GetRenderPassIndex()
	{
		const PassIndexUnit index = s_Storage->m_RenderPassCollection.GetIndex();
		return index;
	}

	bool Renderer::IsRenderPassEmpty()
	{
		return s_Storage->m_RenderPassCollection.IsEmpty();
	}

    Renderer::PassIndexUnit Renderer::GetInvalidRenderPassIndex()
    {
	    return Storage::s_InvalidIndex;
    }

    Renderer::PassIndexUnit Renderer::GetMainRenderPassIndex()
    {
	    const PassIndexUnit index = s_Storage->m_MainRenderPassIndex;
	    RY_CORE_WARN_IF(index == Renderer::GetInvalidRenderPassIndex(), "RenderPassIndex is not valid!");
	    return index;
    }


    bool Renderer::SetRenderPassOnIndex(PassIndexUnit index)
	{
		RY_REMBER_FUNC_CHANGE("Finsh Implemt from Func");
		return false;
	}


	void Renderer::SetRenderPassName(const std::string& name)
	{
		s_Storage->m_RenderPassCollection.SetName(name);
	}

	void Renderer::SetNextRenderPass()
	{
	    s_Storage->m_RenderPassCollection.Next();
	}


    void Renderer::MarkRenderPassAsMain()
    {
	    const PassIndexUnit renderPassIndex = GetRenderPassIndex();
	    MarkRenderPassAsMain(renderPassIndex);
    }

    void Renderer::MarkRenderPassAsMain(const PassIndexUnit index)
    {
	    RY_CORE_ASSERT(index != GetInvalidRenderPassIndex(), "You can not a invalid RenderPassIndex set to use in general!");

	    const uint32_t renderPassCount =  s_Storage->m_RenderPassCollection.GetCount();
	    RY_CORE_ASSERT(index < renderPassCount, "index ({}) is in this frame not jet defined as a RenderPass!", index);
	    const uint32_t renderPassBeforeMainIndex = GetMainRenderPassIndex();
	    RY_CORE_ASSERT(renderPassBeforeMainIndex == GetInvalidRenderPassIndex(), "Main index ({}) is already defined in this frame! and can not be swaped on index ({})!", renderPassBeforeMainIndex, index);
	    s_Storage->m_MainRenderPassIndex = index;
    }

    void Renderer::IncrementRenderPass()
	{
		s_Storage->m_RenderPassCollection.Next();
	}

	void Renderer::SetRenderPassCamera(const glm::mat4& model, const Camera& camera)
	{
		s_Storage->m_RenderPassCollection.SetRenderCamera(model, camera);
	}

	void Renderer::SetRenderPassRenderTarget(const Shared<RenderTarget>& target)
	{
		s_Storage->m_RenderPassCollection.SetRenderTarget(target);
	}

	void Renderer::SetRenderPassViewSize(const glm::ivec4& imageSize)
	{
		s_Storage->m_RenderPassCollection.SetViewSize(imageSize);
	}

	Shared<UniformBuffer> Renderer::GetPackegeCameraUniformBuffer()
	{
	    return s_Storage->m_RenderPassCollection.GetPackegeCameraUniform();
	}

	Shared<UniformBuffer> Renderer::GetViewUniformBuffer()
	{
		return s_Storage->m_RenderPassCollection.GetViewUniform();
	}

	Shared<UniformBuffer> Renderer::GetProjectionUniformBuffer()
	{
		return s_Storage->m_RenderPassCollection.GetProjectionUniform();
	}

	Shared<UniformBuffer> Renderer::GetProjectionViewUniformBuffer()
	{
		return s_Storage->m_RenderPassCollection.GetProjectionViewUniform();
	}

	Shared<UniformBuffer> Renderer::GetPositionUniformBuffer()
	{
		return s_Storage->m_RenderPassCollection.GetPositionUniform();
	}

	Shared<UniformBuffer> Renderer::GetImageSizeUniformBuffer()
	{
		return s_Storage->m_RenderPassCollection.GetImageSizeUniform();
	}

	Shared<RenderTarget> Renderer::GetRenderTarget()
	{
		return s_Storage->m_RenderPassCollection.GetRenderTarget();
	}

	Shared<Framebuffer> Renderer::GetFramebuffer()
	{
		return s_Storage->m_RenderPassCollection.GetFramebuffer();
	}

	const PiplineSharedBaseVec& Renderer::GetRenderPipline()
	{
		return s_Storage->m_RenderPassCollection.GetRenderPipline();
	}

    PiplineSharedBaseVec& Renderer::GetRenderPiplineRef()
    {
	    return s_Storage->m_RenderPassCollection.GetRenderPipline();
    }

    void Renderer::SetShaderDrawResource(const Span<const ShaderDrawResource> shaderDrawResourceSpan)
    {
	    s_Storage->m_RenderPassCollection.SetShaderDrawResource(shaderDrawResourceSpan);
    }

    Span<const ShaderDrawResource> Renderer::GetShaderDrawResource()
	{
	    return s_Storage->m_RenderPassCollection.GetShaderDrawResource();
	}

	const std::array<Plane, 6>& Renderer::GetCameraFrustum()
	{
	    return s_Storage->m_RenderPassCollection.GetCameraFrustum();
	}

	const CameraPackege& Renderer::GetCameraPackege()
	{
		return s_Storage->m_RenderPassCollection.GetCameraPackege();
	}

	void Renderer::ResetCurrentRenderPassPipline()
	{
		s_Storage->m_RenderPassCollection.ResetPipline();
	}


	void Renderer::ForEchStoredPassedRenderPass(const std::function<void(RenderPassCollectionView passView)>& forEchElementFunc)
	{
	    RenderPassCollection& collection = s_Storage->m_RenderPassCollection;
	    const uint32_t count = collection.GetIndex() + 1u;
	    for (uint32_t i = 1u; i < count; i++)
	    {
	        const RenderPassCollectionView renderPassCollectionView = collection.GetRenderPassCollectionView(i);
	        forEchElementFunc(renderPassCollectionView);
	    }
	}

	void Renderer::ForEchStoredPassedRenderPassIndex(const std::function<void(RenderPassCollectionView passView, uint32_t index)>& forEchElementFunc)
	{
	    RenderPassCollection& collection = s_Storage->m_RenderPassCollection;
	    const uint32_t count = collection.GetIndex() + 1u;
		for (uint32_t i = 1u; i < count; i++)
		{
		    const RenderPassCollectionView renderPassCollectionView = collection.GetRenderPassCollectionView(i);
		    forEchElementFunc(renderPassCollectionView, i);

		}
	}

	void Renderer::PassedRenderPassToStart()
	{
		s_Storage->m_RenderPassCollection.ResetFrame();
	}


	void Renderer::RenderRenderPass()
	{
	    const uint32_t currentIndex = s_Storage->m_RenderPassCollection.GetIndex();
		RenderPassCollectionScope renderPassCollectionViewScope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(currentIndex);
	    uint32_t index = currentIndex + 1;
		if (s_State->m_SecondaryPasses.size() <= index)
		{
			index = s_State->m_SecondaryPasses.size();
			s_State->m_SecondaryPasses.emplace_back(StatusRenderPasses{0,0,0});
		}
		StatusRenderPasses& status = s_State->m_SecondaryPasses.at(index);
		if (s_Settings->m_DrawRenderProxy)
		{
			Renderer3D::RenderProxysCurrent();
		}
		RenderingPassFromRenderPass(renderPassCollectionViewScope, status);
	}

	void Renderer::ClearRenderPiplineBase()
	{
		s_Storage->m_RenderPassCollection.ClearPipline();
	}

#pragma endregion

	void Renderer::RenderSubmitScene(PassIndexUnit index)
	{
		RY_PROFILE_FUNCTION();

		const int renderMode = Renderer::GetMode();
	    const PassIndexUnit mainRenderPassIndex = GetMainRenderPassIndex();
		Renderer::RenderRenderPass(mainRenderPassIndex);
		Renderer::ClearRenderPiplineBase(mainRenderPassIndex);
		Renderer::SetMode(renderMode);
		RenderCommand::RestPipline();

	}

	void Renderer::OnWindowsResize(const uint32_t width, const uint32_t height)
	{
		RenderCommand::SetViewPort(0, 0, width, height);
	}

	void Renderer::SetBackgroundGamma(const bool mode)
	{
		s_Settings->m_GammaBackgroundCorrection = mode;
	}

	bool Renderer::GetBackgroundGamma()
	{
		return s_Settings->m_GammaBackgroundCorrection;
	}

	void Renderer::SetGammaValue(const float gamma)
	{
		s_Settings->m_GammaCorrection = gamma;
	}

	float Renderer::GetGammaValue()
	{
		return s_Settings->m_GammaCorrection;
	}

	void Renderer::SetMode(const int mode)
	{
		RenderCommand::SetMode(mode);
	}

	int Renderer::GetMode()
	{
		return RenderCommand::GetMode();
	}

	RenderSettings& Renderer::GetRenderSettings()
	{
		return *s_Settings;
	}

	bool Renderer::IsSceneSubmit3DActive()
	{
		return s_Settings->m_SubmitSceneEntityTo3DRender;
	}

	void Renderer::SetSceneMode(const int mode)
	{
		s_Settings->m_SceneRenderMode = mode;
	}

	int Renderer::GetSceneMode()
	{
		return s_Settings->m_SceneRenderMode;
	}



#pragma region RenderPassFunc


	inline void Renderer::ClearRenderTargetFromRenderPass(Shared<RenderTarget>& target)
	{

	}

	inline void Renderer::RenderingPassFromRenderPass(RenderPassCollectionScope& renderPassCollectionScope, StatusRenderPasses& statePass)
	{
		RY_PROFILE_FUNCTION();
		RY_SCOPE_TIMER(statePass.m_TimeElapsed);
		Shared<RenderTarget> renderTarget = renderPassCollectionScope.GetRenderTarget();



		renderTarget->BindFramebuffer();
		renderTarget->ClearFramebufferImageList();
		renderTarget->ClearFramebufferDepth();

	    if (s_Settings->m_DrawFromRenderPass)
	    {
	        const Span<Shared<PiplineRenderBase>> piplineRenderBaseSpan = renderPassCollectionScope.GetRenderPiplineSpan();
	        RenderPiplineRenderBaseSpan(renderPassCollectionScope, piplineRenderBaseSpan);

	        Span<ShaderDrawResource> shaderDrawResourceConstSpan = renderPassCollectionScope.GetShaderDrawResourceSpan();
	        RenderShaderDrawResourceSpan(shaderDrawResourceConstSpan);
	    }
	}

	inline void Renderer::RenderingPassFromRenderPass(RenderPassCollectionScope& renderPassCollectionScope, StatusRenderPasses& statePass, const int mode)
	{
		RY_PROFILE_FUNCTION();
		RY_SCOPE_TIMER(statePass.m_TimeElapsed);
		Shared<RenderTarget> renderTarget = renderPassCollectionScope.GetRenderTarget();


		renderTarget->BindFramebuffer();
		renderTarget->ClearFramebufferImageList();
		renderTarget->ClearFramebufferDepth();

	    if (s_Settings->m_DrawFromRenderPass)
	    {
	        const Span<Shared<PiplineRenderBase>> piplineRenderBaseSpan = renderPassCollectionScope.GetRenderPiplineSpan();
	        RenderPiplineRenderBaseSpan(renderPassCollectionScope, piplineRenderBaseSpan);

	        Span<ShaderDrawResource> shaderDrawResourceConstSpan = renderPassCollectionScope.GetShaderDrawResourceSpan();
	        RenderShaderDrawResourceSpan(shaderDrawResourceConstSpan, mode);
	    }


	    renderTarget->UnbindFramebuffer();
	}







#pragma endregion


    void Renderer::RenderPiplineRenderBaseSpan(RenderPassCollectionScope& renderPassCollectionViewScope, Span<Shared<PiplineRenderBase>> piplineRenderBaseSpan)
    {
	    if (!s_Settings->m_RenderFromRenderPiplineBase)
	        return;

	    for (Shared<PiplineRenderBase>& piplineRenderBase : piplineRenderBaseSpan)
	    {
	        piplineRenderBase->DrawNow(renderPassCollectionViewScope);
	    }
    }

    void Renderer::RenderPiplineRenderBaseSpan(RenderPassCollectionScope& renderPassCollectionViewScope, Span<Shared<PiplineRenderBase>> piplineRenderBaseSpan, int mode)
	{
	    if (!s_Settings->m_RenderFromRenderPiplineBase)
	        return;

	    for (Shared<PiplineRenderBase>& piplineRenderBase : piplineRenderBaseSpan)
	    {
	        piplineRenderBase->DrawNow(renderPassCollectionViewScope, mode);
	    }
	}


    void Renderer::RenderShaderDrawResourceSpan(const Span<ShaderDrawResource> shaderDrawResourceSpan)
    {
	    if (!s_Settings->m_RenderFromShaderDrawResource)
	        return;

	    for (ShaderDrawResource& shaderDraw : shaderDrawResourceSpan)
	    {
	        Renderer::RenderShaderDrawResource(shaderDraw);
	    }
    }

    void Renderer::RenderShaderDrawResourceSpan(const Span<ShaderDrawResource> shaderDrawResourceSpan, const int mode)
    {
	    if (!s_Settings->m_RenderFromShaderDrawResource)
	        return;

	    for (ShaderDrawResource& shaderDraw : shaderDrawResourceSpan)
	    {
	        Renderer::RenderShaderDrawResource(shaderDraw, mode);
	    }
    }

    void Renderer::RenderShaderDrawResource(ShaderDrawResource& shaderDrawResourceVec)
    {
	   BindShaderDrawResource(shaderDrawResourceVec);
	   const Mesh::PerDrawObject& drawElement = shaderDrawResourceVec.m_DrawElement;
	   RenderCommand::DrawElement(shaderDrawResourceVec.m_VAO, drawElement);
    }

    void Renderer::RenderShaderDrawResource(ShaderDrawResource& shaderDrawResourceVec, const int mode)
    {
	    BindShaderDrawResource(shaderDrawResourceVec);
	    const Mesh::PerDrawObject& drawElement = shaderDrawResourceVec.m_DrawElement;
	    RenderCommand::SetMode(mode);
	    RenderCommand::DrawElement(shaderDrawResourceVec.m_VAO, drawElement);
    }

    void Renderer::BindShaderDrawResource(ShaderDrawResource& shaderDrawResourceVec)
    {
	    uint32_t index = 0u;
#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS
	    for (auto& resource : shaderDrawResourceVec.GetBindStorage())
	    {
	        std::visit([index](auto& ssbo)
                {
                    if (nullptr == ssbo)
                        return;
                    if constexpr (std::is_same_v<decltype(ssbo), BindlessTextureArray>)
                        ssbo->ActivateTextures();

                    ssbo->Bind(index);
                }, resource);

	        index++;
	    }
#else

	    for (Shared<StorageBuffer>& resource : shaderDrawResourceVec.GetBindStorage())
	    {
	        if (nullptr != resource)
	        {
	            // if(resource->IsTransferd())
	            resource->Bind(index);
	        }

	        index++;
	    }
#endif
	    index = 0u;
#ifdef RY_TEXTURE_VARIANTS
	    for (auto& resource : shaderDrawResourceVec.GetBindTexture())
	    {
	        std::visit([index](auto& texture)
                {
                    if (nullptr == texture)
                        return;
                    // if(resource->IsTransferd())
                    texture->Bind(index);

                }, resource);

	        index++;
	    }
#else

	    for (Shared<Texture>& resource : shaderDrawResourceVec.GetBindTexture())
	    {
	        if (nullptr != resource)
	        {
	            // if(resource->IsTransferd())
	            resource->Bind(index);
	        }

	        index++;
	    }
#endif
	    index = 0u;

	    for (Shared<UniformBuffer>& resource : shaderDrawResourceVec.GetBindUniform())
	    {
	        if (nullptr != resource)
	        {
	            // if(resource->IsTransferd())
	            resource->Bind(index);
	        }

	        index++;
	    }
	    index = 0u;
	    shaderDrawResourceVec.m_ShaderProgram->Bind();
    }
}
