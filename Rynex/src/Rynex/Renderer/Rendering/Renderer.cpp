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
#include <Rynex/Renderer/Rendering/RenderPassCollectionScope.h>

#define RY_MULTY_IMAGE_RENDERING 1

namespace Rynex {




	struct Storage
	{

		RenderPassCollection m_RenderPassCollection;
	};



	struct RenderStorage
	{
		glm::mat4 m_Model;
		glm::mat4 m_View;
		glm::mat4 m_Projection;
		std::array<Plane, 6> m_BoundingArray;



		Shared<UniformBuffer> m_CameraUB;
		Shared<UniformBuffer> m_DisplayUB;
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
	}

	void Renderer::EndeFrame()
	{
	}

	StatusRender& Renderer::GetStatus()
	{
		return *s_State;
	}

	void Renderer::ClearState()
	{
		s_State->m_SecondaryPasses.clear();
	}


#pragma region Main


	void Renderer::SetRenderPassNameMain(const std::string& name)
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.SetName(name);
	}

	void Renderer::SetRenderCameraMain(const glm::mat4& model, const Camera& camera)
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.SetRenderCamera(model, camera);
	}

	void Renderer::SetRenderTargetMain(const Shared<RenderTarget>& target)
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.SetRenderTarget(target);
	}

	void Renderer::SetViewSizeMain(const glm::ivec4& imgeSize)
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.SetViewSize(imgeSize);
	}

	Shared<UniformBuffer> Renderer::GetPackegeCameraUniformMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
        const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetPackegeCameraUniform();
	}

	Shared<UniformBuffer> Renderer::GetProjectionUniformMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetProjectionUniform();
	}

	Shared<UniformBuffer> Renderer::GetProjectionViewUniformMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetProjectionViewUniform();
	}

	Shared<UniformBuffer> Renderer::GetPositionUniformMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetPositionUniform();
	}

	Shared<UniformBuffer> Renderer::GetImageSizeUniformMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetImageSizeUniform();
	}

	Shared<UniformBuffer> Renderer::GetViewUniformMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetViewUniform();
	}

	const PiplineSharedBaseVec& Renderer::GetRenderPiplineMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetRenderPipline();
	}

    PiplineSharedBaseVec& Renderer::GetRenderPiplineMainRef()
    {
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
        return scope.GetRenderPipline();
    }

    void Renderer::SetShaderDrawResourceMain(const Span<const ShaderDrawResource> shaderDrawResourceSpan)
    {
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.SetShaderDrawResource(shaderDrawResourceSpan);
    }

    Span<const ShaderDrawResource> Renderer::GetShaderDrawResourceMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetShaderDrawResource();
	}

	const std::array<Plane, 6>& Renderer::GetCameraFrustumMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetCameraFrustum();
	}

	Shared<RenderTarget> Renderer::GetRenderTargetMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetRenderTarget();
	}

	Shared<Framebuffer> Renderer::GetFramebufferMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetFramebuffer();
	}

	const CameraPackege& Renderer::GetCameraPackegeMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
	    return renderPassCollectionView.GetCameraPackege();
	}

	void Renderer::RenderingPassMain()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);

		StatusRenderPasses& status = s_State->m_MainPass;
		const int mode = s_Settings->m_SceneRenderMode;
		if (s_Settings->m_DrawRenderProxy)
		{
			Renderer3D::RenderProxysMain();
		}
		if(s_Settings->useSceneRenderModeInMainPass)
		{
			RenderingPassFromRenderPass(renderPassCollectionView, status, mode);
		}
		else
		{
			RenderingPassFromRenderPass(renderPassCollectionView, status);
		}
	}



	void Renderer::ClearMainPipline()
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    RenderPassCollectionScope scope = s_Storage->m_RenderPassCollection.GetRenderPassCollectionScope(index);
	    scope.ClearPipline();
	}

	bool Renderer::IsInsideMainViewFrustum(const AABB& aabb, const glm::mat4& modelMatrix)
	{
	    constexpr uint32_t index = Renderer::PassIndex::Main;
	    const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(index);
        const std::array<Plane, 6>& cameraFrustum = renderPassCollectionView.GetCameraFrustum();
		return Math::IsInsideViewFrustum(cameraFrustum, aabb, modelMatrix);
	}


#pragma endregion


#pragma region Curent

	uint32_t Renderer::GetCurrentIndex()
	{
		const uint32_t index = s_Storage->m_RenderPassCollection.GetIndex();
		return index;
	}

	bool Renderer::IsCurrentEmpty()
	{
		return s_Storage->m_RenderPassCollection.IsEmpty();
	}

	bool Renderer::SetCurrentPassOnOldIndex(uint32_t index)
	{
		RY_REMBER_FUNC_CHANGE("Finsh Implemt from Func");
		return false;
	}


	void Renderer::SetRenderPassNameCurrent(const std::string& name)
	{
		s_Storage->m_RenderPassCollection.SetName(name);
	}

	void Renderer::SetNextCurrentRenderPass(uint32_t& index)
	{
	    s_Storage->m_RenderPassCollection.Next();
		index = s_Storage->m_RenderPassCollection.GetIndex();
	}

	void Renderer::ResetCurrentRenderPassFrame()
	{
		s_Storage->m_RenderPassCollection.ResetFrame();
	}

	void Renderer::IncrementCurrentRenderPass()
	{
		s_Storage->m_RenderPassCollection.Next();
	}

	void Renderer::SetRenderCameraCurrent(const glm::mat4& model, const Camera& camera)
	{
		s_Storage->m_RenderPassCollection.SetRenderCamera(model, camera);
	}

	void Renderer::SetRenderTargetCurrent(const Shared<RenderTarget>& target)
	{
		s_Storage->m_RenderPassCollection.SetRenderTarget(target);
	}

	void Renderer::SetViewSizeCurrent(const glm::ivec4& imageSize)
	{
		s_Storage->m_RenderPassCollection.SetViewSize(imageSize);
	}

	void Renderer::SetViewSizeCurrentUB()
	{
		s_Storage->m_RenderPassCollection.SetViewSizeUniform();
	}

	Shared<UniformBuffer> Renderer::GetPackegeCameraUniformCurrent()
	{
	    return s_Storage->m_RenderPassCollection.GetPackegeCameraUniform();
	}

	Shared<UniformBuffer> Renderer::GetViewUniformCurrent()
	{
		return s_Storage->m_RenderPassCollection.GetViewUniform();
	}

	Shared<UniformBuffer> Renderer::GetProjectionUniformCurrent()
	{
		return s_Storage->m_RenderPassCollection.GetProjectionUniform();
	}

	Shared<UniformBuffer> Renderer::GetProjectionViewUniformCurrent()
	{
		return s_Storage->m_RenderPassCollection.GetProjectionViewUniform();
	}

	Shared<UniformBuffer> Renderer::GetPositionUniformCurrent()
	{
		return s_Storage->m_RenderPassCollection.GetPositionUniform();
	}

	Shared<UniformBuffer> Renderer::GetImageSizeUniformCurrent()
	{
		return s_Storage->m_RenderPassCollection.GetImageSizeUniform();
	}

	Shared<RenderTarget> Renderer::GetRenderTargetCurrent()
	{
		return s_Storage->m_RenderPassCollection.GetRenderTarget();
	}

	Shared<Framebuffer> Renderer::GetFramebufferCurrent()
	{
		return s_Storage->m_RenderPassCollection.GetFramebuffer();
	}

	const PiplineSharedBaseVec& Renderer::GetRenderPiplineCurrent()
	{
		return s_Storage->m_RenderPassCollection.GetRenderPipline();
	}

    PiplineSharedBaseVec& Renderer::GetRenderPiplineCurrentRef()
    {
	    return s_Storage->m_RenderPassCollection.GetRenderPipline();
    }

    void Renderer::SetShaderDrawResourceCurrent(const Span<const ShaderDrawResource> shaderDrawResourceSpan)
    {
	    s_Storage->m_RenderPassCollection.SetShaderDrawResource(shaderDrawResourceSpan);
    }

    Span<const ShaderDrawResource> Renderer::GetShaderDrawResourceCurrent()
	{
	    return s_Storage->m_RenderPassCollection.GetShaderDrawResource();
	}

	const std::array<Plane, 6>& Renderer::GetCameraFrustumCurrent()
	{
	    return s_Storage->m_RenderPassCollection.GetCameraFrustum();
	}

	const CameraPackege& Renderer::GetCameraPackegeCurrent()
	{
		return s_Storage->m_RenderPassCollection.GetCameraPackege();
	}

	void Renderer::ResetCurrentRenderPassPipline()
	{
		s_Storage->m_RenderPassCollection.ResetPipline();
	}


	void Renderer::ForEchStoredPassedRenderPass(const std::function<void(RenderPassCollectionView passView)>& forEchElementFunc)
	{
	    const RenderPassCollection& collection = s_Storage->m_RenderPassCollection;
	    const uint32_t count = collection.GetIndex() + 1u;
	    for (uint32_t i = 1u; i < count; i++)
	    {
	        RenderPassCollectionView renderPassCollectionView = collection.GetRenderPassView(i);
	        forEchElementFunc(renderPassCollectionView);
	    }
	}

	void Renderer::ForEchStoredPassedRenderPassIndex(const std::function<void(RenderPassCollectionView passView, uint32_t index)>& forEchElementFunc)
	{
	    const RenderPassCollection& collection = s_Storage->m_RenderPassCollection;
	    const uint32_t count = collection.GetIndex() + 1u;
		for (uint32_t i = 1u; i < count; i++)
		{
		    const RenderPassCollectionView renderPassCollectionView = collection.GetRenderPassView(i);
		    forEchElementFunc(renderPassCollectionView, i);

		}
	}

	void Renderer::PassedRenderPassToStart()
	{
		s_Storage->m_RenderPassCollection.ResetFrame();
	}


	void Renderer::RenderingPassCurrent()
	{
	    const uint32_t currentIndex = s_Storage->m_RenderPassCollection.GetIndex();
		const RenderPassCollectionView renderPassCollectionView = s_Storage->m_RenderPassCollection.GetRenderPassView(currentIndex);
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
		RenderingPassFromRenderPass(renderPassCollectionView, status);
	}

	void Renderer::ClearCurrentPipline()
	{
		s_Storage->m_RenderPassCollection.ClearPipline();
	}

#pragma endregion

	void Renderer::RenderSubmitSceneMain()
	{
		RY_PROFILE_FUNCTION();

		int renderMode = Renderer::GetMode();
		Renderer::RenderingPassMain();
		Renderer::ClearMainPipline();
		Renderer::SetMode(renderMode);
		RenderCommand::RestPipline();
		Renderer3D::FrameFinshed();
	}

	void Renderer::OnWindowsResize(uint32_t width, uint32_t height)
	{
		RenderCommand::SetViewPort(0, 0, width, height);
	}

	void Renderer::SetBackgroundGamma(bool mode)
	{
		s_Settings->m_GammaBackgroundCorrection = mode;
	}

	bool Renderer::GetBackgroundGamma()
	{
		return s_Settings->m_GammaBackgroundCorrection;
	}

	void Renderer::SetGammaValue(float gamma)
	{
		s_Settings->m_GammaCorrection = gamma;
	}

	float Renderer::GetGammaValue()
	{
		return s_Settings->m_GammaCorrection;
	}

	void Renderer::SetMode(int mode)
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

	void Renderer::SetSceneMode(int mode)
	{
		s_Settings->m_SceneRenderMode = mode;
	}

	int Renderer::GetSceneMode()
	{
		return s_Settings->m_SceneRenderMode;
	}



#pragma region RenderPassFunc




	inline void Renderer::RenderFromRenderPass(RenderPass& renderPass, StatusRenderPasses& statePass)
	{
		RY_SCOPE_TIMER(statePass.m_TimeElapsed);
		Shared<RenderTarget>& target = renderPass.m_RenderTarget;
		statePass.m_DrawCallsCount = target->GetDrawListCount();
		statePass.m_PiplineCallsCount = target->GetPiplineListBaseCount();

		DrawRenderFromRenderPass(target);
	}



	inline void Renderer::RenderFromRenderPass(RenderPass& renderPass, StatusRenderPasses& statePass, int mode)
	{
		RY_SCOPE_TIMER(statePass.m_TimeElapsed);
		Shared<RenderTarget>& target = renderPass.m_RenderTarget;
		statePass.m_DrawCallsCount = target->GetDrawListCount();
		statePass.m_PiplineCallsCount = target->GetPiplineListBaseCount();


		DrawRenderFromRenderPass(target, mode);
	}

	inline void Renderer::DrawRenderFromRenderPass(Shared<RenderTarget>& target)
	{
		target->BindFramebuffer();
		target->ClearFramebufferImageList();
		target->ClearFramebufferDepth();

		if (s_Settings->m_SortBeforeDrawFromRenderTarget)
		{
			target->SortedPiplineList();
		}
	}

	inline void Renderer::DrawRenderFromRenderPass(Shared<RenderTarget>& target, int mode)
	{
		DrawRenderFromRenderPass(target);
		DrawRenderTargetFromRenderPass(target, mode);
		ClearRenderTargetFromRenderPass(target);
	}

	inline void Renderer::DrawRenderTargetFromRenderPass(Shared<RenderTarget>& target)
	{
		target->DrawPiplineList();
		target->DrawBufferList();
#if 0
		target->DrawPilinesBase();
#endif
		target->SortedPiplineAlphaList();
		target->DrawAlphaPiplineList();
	}

	inline void Renderer::DrawRenderTargetFromRenderPass(Shared<RenderTarget>& target, int mode)
	{
		target->DrawPiplineList(mode);
		target->DrawBufferList(mode);
#if 0
		target->DrawPilinesBase(mode);
#endif
		target->SortedPiplineAlphaList();
		target->DrawAlphaPiplineList(mode);
	}

	inline void Renderer::ClearRenderTargetFromRenderPass(Shared<RenderTarget>& target)
	{
		target->ClearPiplineList();
		target->ClearAlphaPiplineList();
	}

	inline void Renderer::RenderingPassFromRenderPass(const RenderPassCollectionView renderPassCollectionView, StatusRenderPasses& statePass)
	{
		RY_PROFILE_FUNCTION();
		RY_SCOPE_TIMER(statePass.m_TimeElapsed);
		Shared<RenderTarget> renderTarget = renderPassCollectionView.GetRenderTarget();

		statePass.m_DrawCallsCount = renderTarget->GetDrawListCount();
		statePass.m_PiplineCallsCount = renderTarget->GetPiplineListBaseCount();

		renderTarget->BindFramebuffer();
		renderTarget->ClearFramebufferImageList();
		renderTarget->ClearFramebufferDepth();



		if (s_Settings->m_DrawPipelinesFromRenderTarget && s_Settings->m_SortBeforeDrawFromRenderTarget)
		{
			renderTarget->SortedPiplineList();
			renderTarget->DrawPiplineList();
		}
		else if (s_Settings->m_DrawPipelinesFromRenderTarget)
		{
			renderTarget->DrawPiplineList();
		}

		if (s_Settings->m_DrawShaderDrawListFromRenderTarget)
		{
			renderTarget->DrawBufferList();
		}

		if (s_Settings->m_DrawPipelinesFromRenderPass)
		{
		    // TODO: finde a way to awoid const. Not all compiler [MSVC Visuel studio] exapt this logic.
		    //       That you can call not const methodes from a object child and the parent is const).
		    const PiplineSharedBaseVec& piplineRefBaseConstVec = renderPassCollectionView.GetRenderPipline();
		    PiplineSharedBaseVec& piplineRefBaseVec = const_cast<PiplineSharedBaseVec&>(piplineRefBaseConstVec);
		    // TODO: ende
			for (Shared<PiplineRenderBase>& pipline : piplineRefBaseVec)
			{
				pipline->DrawNow();
			}
		}
		if (s_Settings->m_DrawShaderDrawListFromRenderPass)
		{
		    // TODO: finde a way to awoid const. Not all compiler [MSVC Visuel studio] exapt this logic.
		    //       That you can call not const methodes from a object child and the parent is const).
            Span<const ShaderDrawResource> shaderDrawResourceConstSpan = renderPassCollectionView.GetShaderDrawResource();
		    // TODO: ende
			RenderShaderDrawResourceSpan(shaderDrawResourceConstSpan);
		}

		if (s_Settings->m_DrawPipelinesFromRenderTarget)
		{
			renderTarget->DrawAlphaPiplineList();
		}

	}

	inline void Renderer::RenderingPassFromRenderPass(const RenderPassCollectionView renderPassCollectionView, StatusRenderPasses& statePass, const int mode)
	{
		RY_PROFILE_FUNCTION();
		RY_SCOPE_TIMER(statePass.m_TimeElapsed);
		Shared<RenderTarget> renderTarget = renderPassCollectionView.GetRenderTarget();

		statePass.m_DrawCallsCount = renderTarget->GetDrawListCount();
		statePass.m_PiplineCallsCount = renderTarget->GetPiplineListBaseCount();


		renderTarget->BindFramebuffer();
		renderTarget->ClearFramebufferImageList();
		renderTarget->ClearFramebufferDepth();

		if (s_Settings->m_DrawPipelinesFromRenderTarget)
		{
		    if (s_Settings->m_SortBeforeDrawFromRenderTarget)
			    renderTarget->SortedPiplineList();
			renderTarget->DrawPiplineList(mode);
		}

		if (s_Settings->m_DrawShaderDrawListFromRenderTarget)
		{
			renderTarget->DrawBufferList(mode);
		}



		if (s_Settings->m_DrawPipelinesFromRenderPass)
		{
		    // TODO: finde a way to awoid const. Not all compiler [MSVC Visuel studio] exapt this logic.
		    //       That you can call not const methodes from a object child and the parent is const).
		    const PiplineSharedBaseVec& piplineRefBaseConstVec = renderPassCollectionView.GetRenderPipline();
		    PiplineSharedBaseVec& piplineRefBaseVec = const_cast<PiplineSharedBaseVec&>(piplineRefBaseConstVec);
		    // TODO: ende
			for (Shared<PiplineRenderBase>& pipline : piplineRefBaseVec)
			{
				pipline->DrawNow(mode);
			}
		}
		if (s_Settings->m_DrawShaderDrawListFromRenderPass)
		{
		    // TODO: finde a way to awoid const. Not all compiler [MSVC Visuel studio] exapt this logic.
		    //       That you can call not const methodes from a object child and the parent is const).
		    Span<const ShaderDrawResource> shaderDrawResourceConstSpan = renderPassCollectionView.GetShaderDrawResource();
		    // TODO: ende
		    RenderShaderDrawResourceSpan(shaderDrawResourceConstSpan, mode);
		}

		if (s_Settings->m_DrawPipelinesFromRenderTarget)
		{
			renderTarget->DrawAlphaPiplineList(mode);
		}
	}


	inline PiplineSharedBaseVec& Renderer::GetRenderPiplineFromRenderPass(RenderPass& renderPass)
	{
		return renderPass.m_PiplineRefBaseVec;
	}

	inline std::vector<ShaderDrawResource>& Renderer::GetShaderDrawResourceFromRenderPass(RenderPass& renderPass)
	{
		return renderPass.m_ShaderDrawVec;
	}





#pragma endregion





    void Renderer::RenderShaderDrawResourceSpan(const Span<const ShaderDrawResource> shaderDrawResourceSpan)
    {
	    for (const ShaderDrawResource& shaderDrawConst : shaderDrawResourceSpan)
	    {
	        // TODO: finde a way to awoid const. Not all compiler [MSVC Visuel studio] exapt this logic.
	        //       That you can call not const methodes from a object child and the parent is const).
	        ShaderDrawResource& shaderDraw = const_cast<ShaderDrawResource&>(shaderDrawConst);
	        // TODO: ende
	        Renderer::RenderShaderDrawResource(shaderDraw);

	    }
    }

    void Renderer::RenderShaderDrawResourceSpan(Span<const ShaderDrawResource> shaderDrawResourceSpan, const int mode)
    {
	    for (const ShaderDrawResource& shaderDrawConst : shaderDrawResourceSpan)
	    {
	        // TODO: finde a way to awoid const. Not all compiler [MSVC Visuel studio] exapt this logic.
	        //       That you can call not const methodes from a object child and the parent is const).
	        ShaderDrawResource& shaderDraw = const_cast<ShaderDrawResource&>(shaderDrawConst);
	        // TODO: ende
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
