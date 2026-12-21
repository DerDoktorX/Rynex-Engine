#pragma once
#include <Rynex/Renderer/API/VertexArray.h>
#include <Rynex/Renderer/API/Framebuffer.h>
#include <Rynex/Renderer/Rendering/RenderTarget.h>



namespace Rynex {


	enum class CallFace {
		None = 0,
		Front,
		Back,
		FrontBack
	};

	class RendererAPI
	{
	public:
		enum class API
		{
			None = 0, OpenGL = 1
		};

	public:
        virtual ~RendererAPI() {}

		virtual void Init() = 0;

		virtual void ActivePolyGunMode(bool activ) = 0;
		virtual void SetDephtTest(bool activ) = 0;
		virtual void SetFace(CallFace callFace) = 0;

		virtual void SetMode(int mode) = 0;
		virtual void SetModeForce(int mode) = 0;
		virtual int GetMode() = 0;
		virtual bool IsModeEqual(int mode) = 0;
		virtual void SetBiasGPU(float factor, float units) = 0;
		virtual void DisableBiasGPU() = 0;
		

		virtual void CreateComputePipline(glm::vec3& size) = 0;

		virtual void SetViewPort(uint32_t x, uint32_t y, uint32_t withe, uint32_t height) = 0;

		virtual void SetClearColor(const glm::vec4& color) = 0;
		virtual void Clear() = 0;
		virtual void ClearNoDepth() = 0;
		virtual void ClearDepth() = 0;

		virtual void DrawIndexedMesh(const Shared<VertexArray>& vertexArray, uint32_t indexCount = 0) = 0;
		virtual void DrawIndexedMeshInstancing(uint32_t instancing, const Shared<VertexArray>& vertexArray, uint32_t indexCount = 0) = 0;

		virtual void DrawIndexedPoints(const Shared<VertexArray>& vertexArray, uint32_t indexCount = 0) = 0;

		virtual void DrawStripsMesh(const Shared<VertexArray>& vertexArray, uint32_t indexCount = 0) = 0;

		virtual void DrawIndexedLine(const Shared<VertexArray>& vertexArray, uint32_t indexCount = 0) = 0;
		virtual void DrawIndexedLineLoop(const Shared<VertexArray>& vertexArray, uint32_t indexCount = 0) = 0;//instancing
		virtual void DrawMultyMeshIndirect(const Shared<VertexArray>& vertexArray, uint32_t drawCount, void* indirectDraw, uint32_t indirectStrideSize) = 0;
		virtual void DrawMultyMeshIndirect(const Shared<VertexArray>& vertexArray, uint32_t drawCount, uint32_t indirectStrideSize) = 0;
		virtual void DrawMultyMeshIndirect(const Shared<VertexArray>& vertexArray, const Shared<IndirectBuffer>& indirectBuffer) = 0;
		virtual void DrawMultyMeshIndirect(const Shared<VertexArray>& vertexArray, const Shared<IndirectBuffer>& indirectBuffer, uint32_t drawCount) = 0;
		virtual void DrawPatches(const Shared<VertexArray>& vertexArray, uint32_t indexCount = 0) = 0;
		virtual void DrawElement(const Shared<VertexArray>& vertexArray, const Mesh::PerDrawObject& drawObject) = 0;
		

		virtual void DispatchCompute(const glm::vec<3, uint32_t>& groups) = 0;

		virtual void DrawError() = 0;
		virtual void RestPipline() = 0;

		inline static API GetAPI() { return s_API; }

	private:
		static API s_API;
	};
}