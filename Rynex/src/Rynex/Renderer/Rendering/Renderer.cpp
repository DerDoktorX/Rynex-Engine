#include <rypch.h>
#include "Renderer.h"

#include <Rynex/Renderer/API/Texture.h>
#include <Rynex/Renderer/API/Shader.h>
#include <Rynex/Renderer/Text/Font.h>

#include <Rynex/Renderer/RenderCommand.h>
#include <Rynex/Renderer/Rendering/Render2D/Renderer2D.h>
#include <Rynex/Renderer/Rendering/Render3D/Renderer3D.h>
#include <Rynex/Asset/Base/AssetManager.h>
#include <Rynex/Renderer/PiplineObjects/Piplines/PiplineBase.h>

#define RY_MULTY_IMAGE_RENDERING 1

namespace Rynex {




	struct Storage
	{
#ifdef RY_RENDERPASS_DATA_ELEMENT_ARRAY
		RenderPassVec AllRenderPassStorage;
		RenderPass MainRenderPassStorage;
#else
		RenderPass m_MainRenderPassStorage;
		Memory::StoreSubmite<RenderPass> m_RenderPassStorage;
#endif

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
#ifdef RY_RENDERPASS_DATA_ELEMENT_ARRAY
		RenderPassVec allRenderPassStorage;
		allRenderPassStorage.Check();
#else

	    s_Storage = CreateScope<Storage>();
	    s_Settings = CreateScope<RenderSettings>();
	    s_State = CreateScope<StatusRender>();

		RenderPass& mainViewPass = s_Storage->m_MainRenderPassStorage;
		s_Storage->m_RenderPassStorage.Check();
#endif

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


#ifndef RY_RENDERPASS_DATA_ELEMENT_ARRAY

		Renderer::ShutdownRenderPass(s_Storage->m_MainRenderPassStorage);
		for (RenderPass& renderPass : s_Storage->m_RenderPassStorage)
		{
			Renderer::ShutdownRenderPass(renderPass);
		}
		s_Storage->m_RenderPassStorage.Destroy();



#else
		for (RenderPass& renderPassPtr : s_Storage->AllRenderPassStorage)
		{
			Renderer::ShutdownRenderPass(renderPassPtr);
		}
		s_Storage->m_RenderPassStorage.Destroy();
		s_State->m_SecondaryPasses.clear();
#endif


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

	void Renderer::SetOnMainCameraCurrentCamera()
	{

		RenderPass& passMain = s_Storage->m_MainRenderPassStorage;
		RenderPass& passCurrent = s_Storage->m_RenderPassStorage.GetDataRef();
		passCurrent.m_BoundingArray = passMain.m_BoundingArray;
		passCurrent.m_CameraDataPackBufferUB = passMain.m_CameraDataPackBufferUB;
		passCurrent.m_DirectionUB = passMain.m_DirectionUB;
		passCurrent.m_ModelMatrix = passMain.m_ModelMatrix;
		passCurrent.m_CameraDataPackege = passMain.m_CameraDataPackege;
		passCurrent.m_ProjectionViewMatrixUB = passMain.m_ProjectionViewMatrixUB;
	}

	void Renderer::SetOnCurrentPassMainPass()
	{
		RenderPass& passMain = s_Storage->m_MainRenderPassStorage;
		RenderPass* passCurrentPtr = s_Storage->m_RenderPassStorage.GetDataEndPtr();
		*passCurrentPtr = passMain;
	}

	void Renderer::SetRenderPassNameMain(const std::string& name)
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		SetRenderPassNameFromRenderPass(pass, name);
	}

	void Renderer::SetRenderCameraMain(const glm::mat4& model, const Camera& camera)
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		SetFromRenderPassCameraData(pass, camera, model);
		SetFromRenderPassCameraUB(pass);
	}

	void Renderer::SetRenderTargetMain(const Shared<RenderTarget>& target)
	{
		const glm::vec4& viewSize = target->GetRenderViewSize();
		glm::ivec4 viewSizeInt = static_cast<glm::ivec4>(viewSize);

		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		SetRenderTargetFromRenderPass(pass, target);
		SetViewSizeMain(viewSizeInt);
	}

	void Renderer::SetViewSizeMain(const glm::ivec4& imgeSize)
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;

		SetFromRenderPassDisplayData(pass, imgeSize);
		SetFromRenderPassDisplayUB(pass);
	}

	Shared<UniformBuffer>& Renderer::GetPackegeCameraUniformMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetPackegeCameraUniformFromRenderPass(pass);
	}

	Shared<UniformBuffer>& Renderer::GetProjectionUniformMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetProjectionUniformFromRenderPass(pass);
	}

	Shared<UniformBuffer>& Renderer::GetProjectionViewUniformMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetProjectionViewUniformFromRenderPass(pass);
	}

	Shared<UniformBuffer>& Renderer::GetPositionUniformMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetPositionUniformFromRenderPass(pass);
	}

	Shared<UniformBuffer>& Renderer::GetImageSizeUniformMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetImageSizeUniformFromRenderPass(pass);
	}

	Shared<UniformBuffer>& Renderer::GetViewUniformMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetViewUniformFromRenderPass(pass);
	}

	PiplineSharedBaseVec& Renderer::GetRenderPiplineMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetRenderPiplineFromRenderPass(pass);
	}

	std::vector<ShaderDrawResource>& Renderer::GetShaderDrawResourceMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetShaderDrawResourceFromRenderPass(pass);
	}

	std::array<Plane, 6>& Renderer::GetCameraFrustumMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetCameraFrustumFromRenderPass(pass);
	}

	Shared<RenderTarget>& Renderer::GetRenderTargetMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetRenderTargetFromRenderPass(pass);
	}

	Shared<Framebuffer> Renderer::GetFramebufferMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetFramebufferFromRenderPass(pass);
	}

	const CameraPackege& Renderer::GetCameraPackegeMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return GetCameraPackegeFromRenderPass(pass);
	}

	void Renderer::RenderingPassMain()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		StatusRenderPasses& status = s_State->m_MainPass;
		int mode = s_Settings->m_SceneRenderMode;
		if (s_Settings->m_DrawRenderProxy)
		{
			Renderer3D::RenderProxysMain();
		}
		if(s_Settings->useSceneRenderModeInMainPass)
		{
			RenderingPassFromRenderPass(pass, status, mode);
		}
		else
		{
			RenderingPassFromRenderPass(pass, status);
		}
	}

	void Renderer::ResetMainRenderPassPipline()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		ResetFromRenderPassRenderPassPipline(pass);
	}

	void Renderer::ClearMainPipline()
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		ClearPiplineFromRenderPass(pass);
	}

	bool Renderer::IsInsideMainViewFrustum(const AABB& aabb, const glm::mat4& modelMatrix)
	{
		RenderPass& pass = s_Storage->m_MainRenderPassStorage;
		return IsInsideFromRenderPassViewFrustum(pass, aabb, modelMatrix);
	}


#pragma endregion


#pragma region Curent

	uint32_t Renderer::GetCurrentIndex()
	{
		Memory::StoreSubmite<RenderPass>& renderPass = s_Storage->m_RenderPassStorage;
		uint32_t index = renderPass.GetCurentCount();
		return index;
	}

	bool Renderer::IsCurrentEmpty()
	{
		return s_Storage->m_RenderPassStorage.IsEmpty();
	}

	bool Renderer::SetCurrentPassOnOldIndex(uint32_t index)
	{
		RY_REMBER_FUNC_CHANGE("Finsh Implemt from Func");
		return false;
	}

	void Renderer::SetCurrentPassOnEnd()
	{
		RenderPass* ptr = s_Storage->m_RenderPassStorage.GetDataEndPtr();
	}



	void Renderer::SetRenderPassNameCurrent(const std::string& name)
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		uint32_t index = s_Storage->m_RenderPassStorage.GetCurentCount<uint32_t>();
		SetRenderPassNameFromRenderPass(pass, name);
	}

	void Renderer::SetNextCurrentRenderPass(uint32_t& index)
	{
		CheckCurrentRenderPass();
		RenderPass* ptr = s_Storage->m_RenderPassStorage.GetDataEndPtr(index);
	}

	void Renderer::ResetCurrentRenderPassFrame()
	{
		s_Storage->m_RenderPassStorage.Reset();
	}

	void Renderer::CheckCurrentRenderPass()
	{
		s_Storage->m_RenderPassStorage.Check();
	}

	void Renderer::IncrementCurrentRenderPass()
	{
		s_Storage->m_RenderPassStorage.Incroment();
	}

	void Renderer::SetRenderCameraCurrent(const glm::mat4& model, const Camera& camera)
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		SetFromRenderPassCameraData(pass, camera, model);
	}

	void Renderer::SetRenderCameraCurrentUB()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		Renderer::SetFromRenderPassCameraUB(pass);
	}

	void Renderer::SetRenderTargetCurrent(const Shared<RenderTarget>& target)
	{
		const glm::vec4& viewSize = target->GetRenderViewSize();
		glm::ivec4 viewSizeInt = static_cast<glm::ivec4>(viewSize);

		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		SetRenderTargetFromRenderPass(pass, target);
		SetViewSizeCurrent(viewSizeInt);
	}

	void Renderer::SetViewSizeCurrent(const glm::ivec4& imageSize)
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();

		SetFromRenderPassDisplayData(pass, imageSize);
		SetFromRenderPassDisplayUB(pass);
	}

	void Renderer::SetViewSizeCurrentUB()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();

		SetFromRenderPassDisplayUB(pass);
	}

	Shared<UniformBuffer>& Renderer::GetPackegeCameraUniformCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetPackegeCameraUniformFromRenderPass(pass);
	}

	Shared<UniformBuffer>& Renderer::GetViewUniformCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetViewUniformFromRenderPass(pass);
	}

	Shared<UniformBuffer>& Renderer::GetProjectionUniformCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetProjectionUniformFromRenderPass(pass);
	}

	Shared<UniformBuffer>& Renderer::GetProjectionViewUniformCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetProjectionViewUniformFromRenderPass(pass);
	}

	Shared<UniformBuffer>& Renderer::GetPositionUniformCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetPositionUniformFromRenderPass(pass);
	}

	Shared<UniformBuffer>& Renderer::GetImageSizeUniformCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetImageSizeUniformFromRenderPass(pass);
	}

	Shared<RenderTarget>& Renderer::GetRenderTargetCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetRenderTargetFromRenderPass(pass);
	}

	Shared<Framebuffer> Renderer::GetFramebufferCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetFramebufferFromRenderPass(pass);
	}

	PiplineSharedBaseVec& Renderer::GetRenderPiplineCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetRenderPiplineFromRenderPass(pass);
	}

	std::vector<ShaderDrawResource>& Renderer::GetShaderDrawResourceCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetShaderDrawResourceFromRenderPass(pass);
	}

	std::array<Plane, 6>& Renderer::GetCameraFrustumCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetCameraFrustumFromRenderPass(pass);
	}

	const CameraPackege& Renderer::GetCameraPackegeCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return GetCameraPackegeFromRenderPass(pass);
	}

	void Renderer::ResetCurrentRenderPassPipline()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		ResetFromRenderPassRenderPassPipline(pass);
	}

	bool Renderer::IsInsideCurrentViewFrustum(const AABB& aabb, const glm::mat4& modelMatrix)
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		return IsInsideFromRenderPassViewFrustum(pass, aabb, modelMatrix);
	}

	void Renderer::ForEchStoredPassedRenderPass(const std::function<void(const RenderPass& pass)>& forEchElementFunc)
	{
	    const Memory::StoreSubmite<RenderPass>& renderPassStorage = s_Storage->m_RenderPassStorage;
	    const uint32_t count = renderPassStorage.GetCurentCount();
	    for (uint32_t i = 0u; i < count; i++)
	    {
	        const RenderPass* passDataPtr = renderPassStorage.GetPtr(i);
	        const RenderPass& passData = *passDataPtr;
	        forEchElementFunc(passData);
	    }
	}

	void Renderer::ForEchStoredPassedRenderPassRef(const std::function<void(RenderPass& pass)>& forEchElementFunc)
	{
	    Memory::StoreSubmite<RenderPass>& renderPassStorage = s_Storage->m_RenderPassStorage;
	    const uint32_t count = renderPassStorage.GetCurentCount();
	    for (uint32_t i = 0u; i < count; i++)
	    {
	        RenderPass* passDataPtr = renderPassStorage.GetPtr(i);
	        RenderPass& passData = *passDataPtr;
			forEchElementFunc(passData);
		}

	}

	void Renderer::ForEchStoredPassedRenderPassIndex(const std::function<void(const RenderPass& pass, uint32_t index)>& forEchElementFunc)
	{
	    const Memory::StoreSubmite<RenderPass>& renderPassStorage = s_Storage->m_RenderPassStorage;
	    const uint32_t count = renderPassStorage.GetCurentCount();
		for (uint32_t i = 0u; i < count; i++)
		{
		    const RenderPass* passDataPtr = renderPassStorage.GetPtr(i);
		    const RenderPass& passData = *passDataPtr;
			forEchElementFunc(passData, i);

		}
	}

	void Renderer::ForEchStoredPassedRenderPassIndexRef(const std::function<void(RenderPass& pass, uint32_t index)>& forEchElementFunc)
	{
	    Memory::StoreSubmite<RenderPass>& renderPassStorage = s_Storage->m_RenderPassStorage;
		const uint32_t count = renderPassStorage.GetCurentCount();
		for (uint32_t i = 0u; i < count; i++)
		{
		    RenderPass* passDataPtr = renderPassStorage.GetPtr(i);
		    RenderPass& passData = *passDataPtr;
			forEchElementFunc(passData, i);
		}
	}

	void Renderer::PassedRenderPassToStart()
	{
		s_Storage->m_RenderPassStorage.Reset();
	}


	void Renderer::RenderingPassCurrent()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		uint32_t index = s_Storage->m_RenderPassStorage.GetCurentCount();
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
		RenderingPassFromRenderPass(pass, status);
	}

	void Renderer::ClearCurrentPipline()
	{
		RenderPass& pass = s_Storage->m_RenderPassStorage.GetDataRef();
		ClearPiplineFromRenderPass(pass);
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


	inline void Renderer::SetRenderPassNameFromRenderPass(RenderPass& renderPass, const std::string& name)
	{
#ifdef RY_RENDERPASS_DATA_ELEMENT_ARRAY
		renderPass.
#else
		renderPass.m_Name = name;
#endif
	}

	inline void Renderer::SetRenderTargetFromRenderPass(RenderPass& renderPass, const Shared<RenderTarget>& target)
	{
		RY_DESTROY_REF(renderPass.m_Target);
		renderPass.m_Target = target;
	}


	inline void Renderer::RenderFromRenderPass(RenderPass& renderPass, StatusRenderPasses& statePass)
	{
		RY_SCOPE_TIMER(statePass.m_TimeElapsed);
		Shared<RenderTarget>& target = renderPass.m_Target;
		statePass.m_DrawCallsCount = target->GetDrawListCount();
		statePass.m_PiplineCallsCount = target->GetPiplineListBaseCount();

		DrawRenderFromRenderPass(target);
	}



	inline void Renderer::RenderFromRenderPass(RenderPass& renderPass, StatusRenderPasses& statePass, int mode)
	{
		RY_SCOPE_TIMER(statePass.m_TimeElapsed);
		Shared<RenderTarget>& target = renderPass.m_Target;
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

	inline void Renderer::InitFromRenderPassDisplayUB(RenderPass& renderPass)
	{
#ifdef RY_OPENGL_OLD_UNIFORM
		renderPass.m_ImageSizeUB = UniformBuffer::Create(
			&renderPass.m_ImageSize, sizeof(renderPass.m_ImageSize)
			, { {SDT::Int4, "ImageSize"} }, BufferDataUsage::DynamicDraw
		);
#else
		renderPass.m_ImageSizeUB = UniformBuffer::Create(
			&renderPass.m_ImageSize, sizeof(renderPass.m_ImageSize)
			, { {SDT::Int4, "ImageSize"} }, BufferFlag::Dynamic
		);
#endif
	}

	inline void Renderer::InitFromRenderPassCameraUB(RenderPass& renderPass)
	{
		CameraPackege* packeg = &renderPass.m_CameraDataPackege;
#ifdef RY_OPENGL_OLD_UNIFORM

		renderPass.m_ProjectionMatrixUB = UniformBuffer::Create(
			&packeg->m_ProjectionMatrix, sizeof(packeg->m_ProjectionMatrix)
			, { {SDT::Float4x4, "ProjetionMatrix"} }
			, BufferDataUsage::DynamicDraw
		);
		renderPass.m_ViewMatrixUB = UniformBuffer::Create(
			&packeg->m_ViewMatrix, sizeof(packeg->m_ViewMatrix)
			, { {SDT::Float4x4, "ViewMatrix"} }
			, BufferDataUsage::DynamicDraw
		);
		renderPass.m_ProjectionViewMatrixUB = UniformBuffer::Create(
			&packeg->m_ViewProjectionMatrix, sizeof(packeg->m_ViewProjectionMatrix)
			, { {SDT::Float4x4, "ViewProjectionMatrix"} }
			, BufferDataUsage::DynamicDraw
		);
		renderPass.m_PositionUB = UniformBuffer::Create(
			&packeg->m_Position, sizeof(packeg->m_Position)
			, { {SDT::Float4, "Postion"} }
			, BufferDataUsage::DynamicDraw
		);
		renderPass.m_DirectionUB = UniformBuffer::Create(
			&packeg->m_Direction, sizeof(packeg->m_Direction)
			, { {SDT::Float4, "Direction"} }
			, BufferDataUsage::DynamicDraw
		);

		renderPass.m_CameraDataPackBufferUB = UniformBuffer::Create(
			packeg, sizeof(CameraPackege)
			, {
				{ SDT::Float4x4,	"ViewMatrix" },
				{ SDT::Float4x4,	"ProjetionMatrix" },
				{ SDT::Float4x4,	"ViewProjectionMatrix" },
				{ SDT::Float4,		"Postion" },
				{ SDT::Float4,		"Direction" }
			}, BufferDataUsage::DynamicDraw
		);
#else
		renderPass.m_ProjectionMatrixUB = UniformBuffer::Create(
			&packeg->m_ProjectionMatrix, sizeof(packeg->m_ProjectionMatrix)
			, { {SDT::Float4x4, "ProjectionMatrix"} }
			, BufferFlag::Dynamic
		);
		renderPass.m_ViewMatrixUB = UniformBuffer::Create(
			&packeg->m_ViewMatrix, sizeof(packeg->m_ViewMatrix)
			, { {SDT::Float4x4, "ViewMatrix"} }
			, BufferFlag::Dynamic
		);
		renderPass.m_ProjectionViewMatrixUB = UniformBuffer::Create(
			&packeg->m_ViewProjectionMatrix, sizeof(packeg->m_ViewProjectionMatrix)
			, { {SDT::Float4x4, "ViewProjectionMatrix"} }
			, BufferFlag::Dynamic
		);
		renderPass.m_PositionUB = UniformBuffer::Create(
			&packeg->m_Position, sizeof(packeg->m_Position)
			, { {SDT::Float4, "Position"} }
			, BufferFlag::Dynamic
		);
		renderPass.m_DirectionUB = UniformBuffer::Create(
			&packeg->m_Direction, sizeof(packeg->m_Direction)
			, { {SDT::Float4, "Direction"} }
			, BufferFlag::Dynamic
		);

		renderPass.m_CameraDataPackBufferUB = UniformBuffer::Create(
			packeg, sizeof(CameraPackege)
			, {
				{ SDT::Float4x4,	"ViewMatrix" },
				{ SDT::Float4x4,	"ProjectionMatrix" },
				{ SDT::Float4x4,	"ViewProjectionMatrix" },
				{ SDT::Float4,		"Position" },
				{ SDT::Float4,		"Direction" }
			}, BufferFlag::Dynamic
		);
#endif

	}

	inline void Renderer::ShutdownRenderPass(RenderPass& renderPass)
	{
		ShutdownFromRenderPassDisplayUB(renderPass);
		ShutdownFromRenderPassCameraUB(renderPass);
		RY_DESTROY_REF(renderPass.m_Target);
		PiplineSharedBaseVec& vec = renderPass.m_PiplineRefBaseVec;
		vec.Destroy();
		renderPass.m_Name.clear();
	}

	inline void Renderer::ShutdownFromRenderPassDisplayUB(RenderPass& renderPass)
	{
		RY_DESTROY_REF(renderPass.m_ImageSizeUB);
	}

	inline void Renderer::ShutdownFromRenderPassCameraUB(RenderPass& renderPass)
	{
		RY_DESTROY_REF(renderPass.m_ProjectionMatrixUB);
		RY_DESTROY_REF(renderPass.m_ProjectionViewMatrixUB);
		RY_DESTROY_REF(renderPass.m_ViewMatrixUB);
		RY_DESTROY_REF(renderPass.m_PositionUB);
		RY_DESTROY_REF(renderPass.m_DirectionUB);
		RY_DESTROY_REF(renderPass.m_CameraDataPackBufferUB);

	}

	inline void Renderer::SetFromRenderPassCameraData(RenderPass& renderPass, const Camera& camera, const glm::mat4& matrix)
	{
		renderPass.m_ModelMatrix = matrix;
		CameraPackege& packeg = renderPass.m_CameraDataPackege;
		packeg.m_ViewMatrix = glm::inverse(renderPass.m_ModelMatrix);
		packeg.m_Position = glm::vec4(renderPass.m_ModelMatrix[3]);
		packeg.m_Direction = glm::vec4(
			packeg.m_ViewMatrix[0].z,
			packeg.m_ViewMatrix[1].z,
			packeg.m_ViewMatrix[2].z,
			0.0f
		); // NOT FORWARD DIRECTION
		packeg.m_ProjectionMatrix = camera.GetProjection();
		packeg.m_ViewProjectionMatrix = packeg.m_ProjectionMatrix * packeg.m_ViewMatrix;

		Renderer::ExtractFrustum(packeg.m_ViewProjectionMatrix, renderPass.m_BoundingArray);
	}

	inline void Renderer::SetFromRenderPassCameraUB(RenderPass& renderPass)
	{
		CameraPackege* packeg = &renderPass.m_CameraDataPackege;
		if (nullptr == renderPass.m_ProjectionMatrixUB)
		{
			InitFromRenderPassCameraUB(renderPass);
		}
		else
		{
			renderPass.m_ProjectionMatrixUB->SetData(&packeg->m_ProjectionMatrix, sizeof(packeg->m_ProjectionMatrix));
			renderPass.m_ViewMatrixUB->SetData(&packeg->m_ViewMatrix, sizeof(packeg->m_ViewMatrix));
			renderPass.m_ProjectionViewMatrixUB->SetData(&packeg->m_ViewProjectionMatrix, sizeof(packeg->m_ViewProjectionMatrix));
			renderPass.m_PositionUB->SetData(&packeg->m_Position, sizeof(packeg->m_Position));
			renderPass.m_DirectionUB->SetData(&packeg->m_Direction, sizeof(packeg->m_Direction));
			renderPass.m_CameraDataPackBufferUB->SetData(packeg, sizeof(*packeg));
		}
	}

	inline void Renderer::SetFromRenderPassDisplayData(RenderPass& renderPass, const glm::ivec4& imgeSize)
	{
		renderPass.m_ImageSize = imgeSize;
		if (nullptr != renderPass.m_Target)
		{
			renderPass.m_Target->ResizeView(imgeSize);
		}
	}

	inline void Renderer::SetFromRenderPassDisplayUB(RenderPass& renderPass)
	{
		if (nullptr == renderPass.m_ImageSizeUB)
		{
			InitFromRenderPassDisplayUB(renderPass);
		}
		else
		{
			renderPass.m_ImageSizeUB->SetData(&renderPass.m_ImageSize, sizeof(renderPass.m_ImageSize));
		}
	}

	inline Shared<UniformBuffer>& Renderer::GetPackegeCameraUniformFromRenderPass(RenderPass& renderPass)
	{
		if (nullptr == renderPass.m_CameraDataPackBufferUB)
			InitFromRenderPassCameraUB(renderPass);
		return renderPass.m_CameraDataPackBufferUB;
	}

	inline Shared<UniformBuffer>& Renderer::GetViewUniformFromRenderPass(RenderPass& renderPass)
	{
		if (nullptr == renderPass.m_ViewMatrixUB)
			InitFromRenderPassCameraUB(renderPass);
		return renderPass.m_ViewMatrixUB;
	}

	inline Shared<UniformBuffer>& Renderer::GetProjectionUniformFromRenderPass(RenderPass& renderPass)
	{
		if (nullptr == renderPass.m_ProjectionMatrixUB)
			InitFromRenderPassCameraUB(renderPass);
		return renderPass.m_ProjectionMatrixUB;
	}

	inline Shared<UniformBuffer>& Renderer::GetProjectionViewUniformFromRenderPass(RenderPass& renderPass)
	{
		if (nullptr == renderPass.m_ProjectionViewMatrixUB)
			InitFromRenderPassCameraUB(renderPass);
		return renderPass.m_ProjectionViewMatrixUB;
	}

	inline Shared<UniformBuffer>& Renderer::GetPositionUniformFromRenderPass(RenderPass& renderPass)
	{
		if (nullptr == renderPass.m_PositionUB)
			InitFromRenderPassCameraUB(renderPass);
		return renderPass.m_PositionUB;
	}

	inline Shared<UniformBuffer>& Renderer::GetImageSizeUniformFromRenderPass(RenderPass& renderPass)
	{
		if (nullptr == renderPass.m_ImageSizeUB)
			InitFromRenderPassDisplayUB(renderPass);
		return renderPass.m_ImageSizeUB;
	}

	inline Shared<RenderTarget>& Renderer::GetRenderTargetFromRenderPass(RenderPass& renderPass)
	{
		return renderPass.m_Target;
	}

	inline Shared<Framebuffer> Renderer::GetFramebufferFromRenderPass(RenderPass& renderPass)
	{
		Shared<RenderTarget>& target = GetRenderTargetFromRenderPass(renderPass);
		return target->GetFramebuffer();
	}

	inline std::array<Plane, 6>& Renderer::GetCameraFrustumFromRenderPass(RenderPass& renderPass)
	{
		return renderPass.m_BoundingArray;
	}

	inline glm::ivec4& Renderer::GetImageSizeFromRenderPass(RenderPass& renderPass)
	{
		return renderPass.m_ImageSize;
	}

	inline const CameraPackege& Renderer::GetCameraPackegeFromRenderPass(RenderPass& renderPass)
	{
		return renderPass.m_CameraDataPackege;
	}

	inline const std::string& Renderer::GetFromRenderPassName(RenderPass& renderPass)
	{
		return renderPass.m_Name;
	}

	inline bool Renderer::IsInsideFromRenderPassViewFrustum(RenderPass& renderPass, const AABB& aabb, const glm::mat4& modelMatrix)
	{
		glm::vec4 max4 = GetGlobalEge(modelMatrix, aabb.m_Max);
		glm::vec4 min4 = GetGlobalEge(modelMatrix, aabb.m_Min);
		return IsInsideFromRenderPassViewFrustumAABB(renderPass.m_BoundingArray, max4, min4);
	}

	inline bool Renderer::IsInsideFromRenderPassViewFrustum(RenderPass& renderPass, const Sphere& aabb, const glm::mat4& modelMatrix)
	{
		RY_CORE_NOT_IMPL();
		return false;
	}

	inline bool Renderer::IsInsideFromRenderPassViewFrustum(RenderPass& renderPass, const Plane& plane, const glm::mat4& modelMatrix)
	{
		RY_CORE_NOT_IMPL();
		return false;
	}

	inline glm::vec4 Renderer::GetGlobalEge(const glm::mat4& modelMatrix, const glm::vec3& ege)
	{
		glm::vec4 ege4 = modelMatrix * glm::vec4(ege, 1.0f);
		return ege4;
	}

	inline bool Renderer::IsAABBIntersectWithePlane(const Plane& plane, const glm::vec4& max, const glm::vec4& min)
	{
		glm::vec3 postion(
			plane.Normale.x < 0.0f ? max.x : min.x,
			plane.Normale.y < 0.0f ? max.y : min.y,
			plane.Normale.z < 0.0f ? max.z : min.z
		);

		float dotProduct = glm::dot(plane.Normale, postion);
		dotProduct += plane.Constant;

		bool isInsideViewFustrem = dotProduct >= 0.0f;
		return isInsideViewFustrem;
	}

	inline void Renderer::RenderingPassFromRenderPass(RenderPass& renderPass, StatusRenderPasses& statePass)
	{
		RY_PROFILE_FUNCTION();
		RY_SCOPE_TIMER(statePass.m_TimeElapsed);
		Shared<RenderTarget>& renderTarget = GetRenderTargetFromRenderPass(renderPass);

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
			for (Shared<PiplineRenderBase>& pipline : renderPass.m_PiplineRefBaseVec)
			{
				pipline->DrawNow();
			}
		}
		if (s_Settings->m_DrawShaderDrawListFromRenderPass)
		{

			RenderShaderDrawResourceVec(renderPass.m_ShaderDrawVec);
		}

		if (s_Settings->m_DrawPipelinesFromRenderTarget)
		{
			renderTarget->DrawAlphaPiplineList();
		}

	}

	inline void Renderer::RenderingPassFromRenderPass(RenderPass& renderPass, StatusRenderPasses& statePass, const int mode)
	{
		RY_PROFILE_FUNCTION();
		RY_SCOPE_TIMER(statePass.m_TimeElapsed);
		Shared<RenderTarget>& renderTarget = GetRenderTargetFromRenderPass(renderPass);

		statePass.m_DrawCallsCount = renderTarget->GetDrawListCount();
		statePass.m_PiplineCallsCount = renderTarget->GetPiplineListBaseCount();


		renderTarget->BindFramebuffer();
		renderTarget->ClearFramebufferImageList();
		renderTarget->ClearFramebufferDepth();

		if (s_Settings->m_DrawPipelinesFromRenderTarget && s_Settings->m_SortBeforeDrawFromRenderTarget)
		{
			renderTarget->SortedPiplineList();
			renderTarget->DrawPiplineList(mode);
		}
		else if (s_Settings->m_DrawPipelinesFromRenderTarget)
		{
			renderTarget->DrawPiplineList(mode);
		}

		if (s_Settings->m_DrawShaderDrawListFromRenderTarget)
		{
			renderTarget->DrawBufferList(mode);
		}



		if (s_Settings->m_DrawPipelinesFromRenderPass)
		{
			for (Shared<PiplineRenderBase>& pipline : renderPass.m_PiplineRefBaseVec)
			{
				pipline->DrawNow(mode);
			}
		}
		if (s_Settings->m_DrawShaderDrawListFromRenderPass)
		{

			RenderShaderDrawResourceVec(renderPass.m_ShaderDrawVec, mode);
		}

		if (s_Settings->m_DrawPipelinesFromRenderTarget)
		{
			renderTarget->DrawAlphaPiplineList(mode);
		}
	}

	inline void Renderer::ClearPiplineFromRenderPass(RenderPass& renderPass)
	{
		ResetFromRenderPassRenderPassPipline(renderPass);
		Shared<RenderTarget>& renderTarget = GetRenderTargetFromRenderPass(renderPass);
		renderTarget->ClearPiplineList();
		renderTarget->ClearAlphaPiplineList();
		renderTarget->ClearShaderDrawList();
	}

	inline void Renderer::ResetFromRenderPassRenderPassPipline(RenderPass& renderPass)
	{
		PiplineSharedBaseVec& vec = renderPass.m_PiplineRefBaseVec;
		vec.ResetFramePipline();
		renderPass.m_ShaderDrawVec.clear();
	}

	inline PiplineSharedBaseVec& Renderer::GetRenderPiplineFromRenderPass(RenderPass& renderPass)
	{
		return renderPass.m_PiplineRefBaseVec;
	}

	inline std::vector<ShaderDrawResource>& Renderer::GetShaderDrawResourceFromRenderPass(RenderPass& renderPass)
	{
		return renderPass.m_ShaderDrawVec;
	}



	inline bool Renderer::IsInsideFromRenderPassViewFrustumAABB(const std::array<Plane, 6>& fustrem, const glm::vec4& max, const glm::vec4& min)
	{
		for (const Plane& p : fustrem)
		{
			if (IsAABBIntersectWithePlane(p, max, min))
				return true;
		}
		return false;
	}


#pragma endregion

	void Renderer::ExtractFrustum(const glm::mat4& viewProj, std::array<Plane, 6>& planes)
	{
		glm::mat4 viewProjTranspose = glm::transpose(viewProj);
		const glm::vec4& viewProjTranspose3Comume = viewProjTranspose[3];

		for (int i = 0; i < 3; i++)
		{
			int x = i * 2;
			int y = x + 1;


			const glm::vec4& mRow = viewProjTranspose[i];

			planes[x] = CalculateCorrectViewFrustumPlaneAdd(viewProjTranspose3Comume, mRow);
			planes[y] = CalculateCorrectViewFrustumPlaneSub(viewProjTranspose3Comume, mRow);
		}
	}

	Plane Renderer::CalculateCorrectViewFrustumPlaneAdd(const glm::vec4& matrixColum, const glm::vec4& matrixRow)
	{
		glm::vec4 planeVec4 = matrixColum + matrixRow;
		return CreateViewFrustumPlane(planeVec4);
	}

	Plane Renderer::CalculateCorrectViewFrustumPlaneSub(const glm::vec4& matrixColum, const glm::vec4& matrixRow)
	{
		glm::vec4 planeVec4 = matrixColum - matrixRow;
		return CreateViewFrustumPlane(planeVec4);
	}

	Plane Renderer::CreateViewFrustumPlane(glm::vec4& planeVec4)
	{
		float aPow2 = std::powf(planeVec4.x, 2.0f);
		float bPow2 = std::powf(planeVec4.y, 2.0f);
		float cPow2 = std::powf(planeVec4.z, 2.0f);
		float sum = 0.0f;

		sum += aPow2;
		sum += bPow2;
		sum += cPow2;

		float length = std::sqrtf(sum);
		planeVec4 = planeVec4 / length;

		return Plane(planeVec4, planeVec4.w);
	}

	void Renderer::RenderShaderDrawResourceVec(std::vector<ShaderDrawResource>& shaderDrawResourceVec)
	{
		for (ShaderDrawResource& shaderDraw : shaderDrawResourceVec)
		{

			uint32_t index = 0u;
			for (auto& resource : shaderDraw.GetBindStorage())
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

			index = 0u;

			for (auto& resource : shaderDraw.GetBindTexture())
			{
				std::visit([index](auto& texture)
					{
						if (nullptr == texture)
							return;
						texture->Bind(index);

					}, resource);

				index++;
			}

			index = 0u;

			for (Shared<UniformBuffer>& resource : shaderDraw.GetBindUniform())
			{
				if (nullptr != resource)
				{

					resource->Bind(index);
				}

				index++;
			}
			index = 0u;
			shaderDraw.m_ShaderProgram->Bind();

			const Mesh::PerDrawObject& drawElement = shaderDraw.m_DrawElement;
			RenderCommand::SetMode(shaderDraw.m_RenderMode);

			RenderCommand::DrawElement(shaderDraw.m_VAO, drawElement);

		}

	}

	void Renderer::RenderShaderDrawResourceVec(std::vector<ShaderDrawResource>& shaderDrawResourceVec, const int mode)
	{
		for (ShaderDrawResource& shaderDraw : shaderDrawResourceVec)
		{

			uint32_t index = 0u;
#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS
			for (auto& resource : shaderDraw.GetBindStorage())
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

			for (Shared<StorageBuffer>& resource : shaderDraw.GetBindStorage())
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
			for (auto& resource : shaderDraw.GetBindTexture())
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

			for (Shared<Texture>& resource : shaderDraw.GetBindTexture())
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

			for (Shared<UniformBuffer>& resource : shaderDraw.GetBindUniform())
			{
				if (nullptr != resource)
				{
					// if(resource->IsTransferd())
					resource->Bind(index);
				}

				index++;
			}
			index = 0u;
			shaderDraw.m_ShaderProgram->Bind();

			const Mesh::PerDrawObject& drawElement = shaderDraw.m_DrawElement;
			RenderCommand::SetMode(mode);

			RenderCommand::DrawElement(shaderDraw.m_VAO, drawElement);

		}

	}

}