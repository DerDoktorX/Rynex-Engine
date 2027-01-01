#pragma once
#include <Rynex/Renderer/Camera/CameraBufferLayouts.h>
#include <Rynex/Renderer/Rendering/RenderTarget.h>
#include <Rynex/Renderer/Objects/BufferDataPack.h>

namespace Rynex {
	struct ViewPassData;

	class CameraRenderPackages
	{
	public:
		using CameraPackage = UniformDataPackage<CameraData>;
		using DisplayPackage = UniformDataPackage<DisplayData>;
		using DebugCameraPackage = UniformDataPackage<glm::mat4>;
	public:
		CameraRenderPackages();
		CameraRenderPackages(const Shared<Framebuffer>& fb, const glm::ivec4& display, const glm::mat4& model, const glm::mat4& projection);
		CameraRenderPackages(const Shared<Framebuffer>& fb, const glm::mat4& model, const glm::mat4& projection);
		~CameraRenderPackages();

		RenderTarget& GetRenderTarget()  { return m_RenderTarget; }
		const RenderTarget& GetRenderTarget() const { return m_RenderTarget; }
		const Shared<Framebuffer>& GetFramebuffer() const { return m_RenderTarget.GetFramebuffer(); }
		


		CameraPackage& GetCameraPackage() { UpdateBuffers();  return m_CamerPackage; }
		DisplayPackage& GetDisplayPackage() { UpdateBuffers();  return m_DisplayPackage; }
		DebugCameraPackage& GetDebugPackage() { UpdateBuffers(); return m_DebugePackage; }

		[[nodiscard]] glm::vec4 GetViewSpace() const { return m_DisplayPackage.GetData().m_ViewPortConf; }
		


		void SetFromViewPass(const ViewPassData& viewPass);
		void SetShadeRenderTarget(const RenderTarget& renderTarget) { m_RenderTarget = renderTarget; }
		void SetFramebuffer(const Shared<Framebuffer>& fb) { m_RenderTarget.SetFramebuffer(fb); }


		void SetCameraDater(const CameraData& cameraDater) { m_CamerPackage.SetData(cameraDater);  }
		void SetDisplayDater(const DisplayData& displayDater) { m_DisplayPackage.SetData( displayDater); }
		void SetDebugCameraDater(const glm::mat4& debugDater) { m_DebugePackage.SetData(debugDater); }


		void SetCameraDataModel(const glm::mat4& model);
		void SetCameraDataView(const glm::mat4& view);
		void SetCameraDataProjection(const glm::mat4& projection);
		void SetCameraDataViewProjection(const glm::mat4& view, const glm::mat4& projection);

		void SetDisplayDataModel(const glm::ivec4& display);
		

		void SetCameraPackageOnSlot(Shared<ShaderDrawList>& list, uint32_t bindSlot);
		void SetDisplayPackageOnSlot(Shared<ShaderDrawList>& list, uint32_t bindSlot);
		void SetDebugPackageOnSlot(Shared<ShaderDrawList>& list, uint32_t bindSlot);

		void DestoryBuffers();

	private:
		void UpdateBuffers();
	private:
		RenderTarget m_RenderTarget;

		CameraPackage m_CamerPackage;
		DisplayPackage m_DisplayPackage;
		DebugCameraPackage m_DebugePackage;
		

		constexpr static uint32_t s_DefaultBindSlotCamerPackage = 0u;
		constexpr static uint32_t s_DefaultBindSlotDebugePackage = 1u;
		constexpr static uint32_t s_DefaultBindSlotDisplayPackage = 2u;
		
	};
}
