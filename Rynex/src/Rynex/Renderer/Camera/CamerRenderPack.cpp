#include <rypch.h>
#include "CamerRenderPack.h"

#include <Rynex/Renderer/Rendering/Renderer.h>

namespace Rynex {

	namespace Utils {


		template<typename N>
		static void UpdatePackegeBuffer(BufferDataPackage<UniformBuffer, N>& packege, uint32_t slot = 0)
		{

			if (packege.HasNoBuffer())
			{
				const N& data = packege.GetData();
				const N* dataPtr = &data;
				uint32_t sizeByte = sizeof(N);

				Shared<UniformBuffer> buffer = UniformBuffer::Create(dataPtr, sizeByte);
				packege.SetBuffer(buffer);
				packege.ForceLoadeAllDataUpNeeded();

				
				
			}
			else if (packege.NeedUpdated())
			{
				packege.ForceLoadeAllDataUpNeeded();
			}
		}

	}

	CameraRenderPackages::CameraRenderPackages()
		: m_RenderTarget()
		, m_CamerPackage(CameraPackage())
		, m_DisplayPackage(DisplayPackage())
		, m_DebugePackage(DebugCameraPackage())
	{
	}

	CameraRenderPackages::CameraRenderPackages(const Shared<Framebuffer>& fb, const glm::ivec4& display, const glm::mat4& model, const glm::mat4& projection)
		: m_RenderTarget(fb)
		, m_CamerPackage(CameraPackage())
		, m_DisplayPackage(display)
		, m_DebugePackage(DebugCameraPackage())
	{
		CameraData& camerData = m_CamerPackage.ConfigData();
		camerData.m_ProjectionMatrix = projection;
		SetCameraDataModel(model);
	}

	CameraRenderPackages::CameraRenderPackages(const Shared<Framebuffer>& fb, const glm::mat4& model, const glm::mat4& projection)
		: m_RenderTarget(fb)
		, m_CamerPackage(CameraPackage())
		, m_DisplayPackage(DisplayPackage(DisplayData()))
		, m_DebugePackage(DebugCameraPackage())
	{
		DisplayData diplayData = m_DisplayPackage.ConfigData();
		const glm::uvec3& size = fb->GetFramebufferSize();
		diplayData.m_ViewPortConf.x = static_cast<int>(size.x);
		diplayData.m_ViewPortConf.y = static_cast<int>(size.y);
		diplayData.m_ViewPortConf.w = 0;
		diplayData.m_ViewPortConf.z = 0;

		CameraData& camerData = m_CamerPackage.ConfigData();
		camerData.m_ProjectionMatrix = projection;
		SetCameraDataModel(model);
	}

	

	CameraRenderPackages::~CameraRenderPackages()
	{
		DestoryBuffers();
	}

	void CameraRenderPackages::SetFromViewPass(const ViewPassData& viewPass)
	{
		CameraData& camerData = m_CamerPackage.ConfigData();
		glm::vec3 forward = glm::normalize(
			glm::vec3(
				viewPass.m_ViewMatrix[0].z,
				viewPass.m_ViewMatrix[1].z,
				viewPass.m_ViewMatrix[2].z
			));
		camerData = CameraData{
			viewPass.m_ProjectionViewMatrix,
			viewPass.m_ViewMatrix,
			viewPass.m_ProjectionMatrix,
			viewPass.m_Position,
			forward,
			viewPass.m_GammeCorrection
		};
		
		SetDisplayDataModel(viewPass.m_ViewSpace);

		glm::mat4 debugMat4 = glm::inverse(camerData.m_ViewProjectionMatrix);
		m_DebugePackage.SetData(debugMat4);

		SetFramebuffer(viewPass.m_FrameBuffer);
	}

	

	void CameraRenderPackages::SetCameraDataModel(const glm::mat4& model)
	{
		CameraData& camerData = m_CamerPackage.ConfigData();
		glm::mat4 view = glm::inverse(model);
		camerData.m_ViewMatrix = view;
		camerData.m_ViewProjectionMatrix = camerData.m_ViewMatrix * camerData.m_ProjectionMatrix;
		camerData.m_Position = glm::vec3(model[3].x, model[3].y, model[3].z);
		camerData.m_ViewDirection = glm::vec3(view[0].z, view[1].z, view[2].z);

		
		glm::mat4 debugMat4 = glm::inverse(camerData.m_ViewProjectionMatrix);
		m_DebugePackage.SetData(debugMat4);
	}

	void CameraRenderPackages::SetCameraDataView(const glm::mat4& view)
	{ 
		CameraData& camerData = m_CamerPackage.ConfigData();
		glm::mat4 model = glm::inverse(view);
		camerData.m_ViewMatrix = view;
		camerData.m_ViewProjectionMatrix = camerData.m_ViewMatrix * camerData.m_ProjectionMatrix;
		camerData.m_Position = glm::vec3(model[3]);
		camerData.m_ViewDirection = glm::vec3(view[0].z, view[1].z, view[2].z);

		glm::mat4 debugMat4 = glm::inverse(camerData.m_ViewProjectionMatrix);
		m_DebugePackage.SetData(debugMat4);
	}

	void CameraRenderPackages::SetCameraDataProjection(const glm::mat4& projection)
	{
		CameraData& camerData = m_CamerPackage.ConfigData();
		camerData.m_ProjectionMatrix = projection;
		camerData.m_ViewProjectionMatrix = camerData.m_ViewMatrix * camerData.m_ProjectionMatrix;


		glm::mat4 debugMat4 = glm::inverse(camerData.m_ViewProjectionMatrix);
		m_DebugePackage.SetData(debugMat4);
	}

	void CameraRenderPackages::SetCameraDataViewProjection(const glm::mat4& view, const glm::mat4& projection)
	{
		CameraData& camerData = m_CamerPackage.ConfigData();


		glm::mat4 model = glm::inverse(view);
		camerData.m_ViewMatrix = view;
		camerData.m_ProjectionMatrix = projection;

		camerData.m_ViewProjectionMatrix = camerData.m_ViewMatrix * camerData.m_ProjectionMatrix;
		camerData.m_Position = glm::vec3(model[3]);
		camerData.m_ViewDirection = glm::vec3(view[0].z, model[1].z, model[2].z);

		glm::mat4 debugMat4 = glm::inverse(camerData.m_ViewProjectionMatrix);
		m_DebugePackage.SetData(debugMat4);
	}

	void CameraRenderPackages::SetDisplayDataModel(const glm::ivec4& display)
	{
		m_DisplayPackage.SetData(display);
		m_RenderTarget.ResizeView(display);
	}


	void CameraRenderPackages::SetCameraPackageOnSlot(Shared<ShaderDrawList>& list, uint32_t bindSlot)
	{
		RY_CORE_ASSERT(bindSlot < list->GetBindUniform().size(), "Data Overflow!");
		list->GetBindUniform()[bindSlot] = m_CamerPackage.GetBuffer();
	}

	void CameraRenderPackages::SetDisplayPackageOnSlot(Shared<ShaderDrawList>& list, uint32_t bindSlot)
	{
		RY_CORE_ASSERT(bindSlot < list->GetBindUniform().size(), "Data Overflow!");
		list->GetBindUniform()[bindSlot] = m_DisplayPackage.GetBuffer();
	}

	void CameraRenderPackages::SetDebugPackageOnSlot(Shared<ShaderDrawList>& list, uint32_t bindSlot)
	{
		RY_CORE_ASSERT(bindSlot < list->GetBindUniform().size(), "Data Overflow!");
		list->GetBindUniform()[bindSlot] = m_DebugePackage.GetBuffer();
	}


	void CameraRenderPackages::DestoryBuffers()
	{	
		m_CamerPackage.DestroyPackege();
		m_DisplayPackage.DestroyPackege();
		m_DebugePackage.DestroyPackege();

		m_RenderTarget.ClearFramebuffer();
	}

	void CameraRenderPackages::UpdateBuffers()
	{
		if (m_CamerPackage.IsNotRady())
			Utils::UpdatePackegeBuffer(m_CamerPackage, s_DefaultBindSlotCamerPackage);

		if (m_DebugePackage.IsNotRady())
			Utils::UpdatePackegeBuffer(m_DebugePackage, s_DefaultBindSlotDebugePackage);

		if (m_DisplayPackage.IsNotRady())
			Utils::UpdatePackegeBuffer(m_DisplayPackage, s_DefaultBindSlotDisplayPackage);
	}


}