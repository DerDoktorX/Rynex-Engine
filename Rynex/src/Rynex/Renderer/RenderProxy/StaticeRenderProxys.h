#pragma once
#include <Rynex/Renderer/API/ProtypeAPI.h>
#include <Rynex/Renderer/Mesh/MeshSingle.h>
#include <Rynex/Renderer/Objects/BoundingVolume.h>
#include <Rynex/Renderer/RenderProxy/RenderProxysListData.h>

#include <Rynex/Renderer/PiplineObjects/Batching/BatchManager.h>
#include <Rynex/Renderer/RenderProxy/ProxyDrawCallGenerate.h>

#include <Rynex/Renderer/Rendering/RenderTarget.h>
#include <Rynex/Memory/ThreadQueue.h>

#define RY_PROCESS_ON_THREAD_MAIN
#define RY_RENDER_PROXY_VEC_CLASS
// #define RY_BATCHING_UPDATE_BUFFER_RANGE_CHANGE_BASED
// #define RY_TEST_DRAW_CALL
#define RY_THREAD_QUEUE
#define RY_NO_EXAPTION_HANDLING
#define RY_RENDER_PRROXY_INSTAECING
// #define RY_SORTED_PROXY_LIST
#if 0 && defined(RY_TEXTURE_VARIENTS)
	#define RY_ALBEDO_TEXTURE_ARRAY
#endif
#define RY_DRAW_GENRATER
// #define RY_RENDER_PROXY_LIST_DATA_INLINE
// #define RY_USE_SORTED_PROXY_LIST

namespace Rynex {
	struct ShaderDrawList;
	
	class StaticeRenderProxys
	{
	private:
		struct AddFuncArgs
		{
			AddFuncArgs() = delete;
			AddFuncArgs(AddFuncArgs&&) = delete;
			AddFuncArgs(const AddFuncArgs&) = default;

			RenderProxy proxy;
			glm::mat4 model;
		};

		struct UpdateFuncArgs
		{
			int entity;
			uint32_t subMesh;
			glm::mat4 model;

			UpdateFuncArgs() = delete;
			UpdateFuncArgs(UpdateFuncArgs&&) = delete;
			UpdateFuncArgs(const UpdateFuncArgs&) = default;

			UpdateFuncArgs(int entity, uint32_t subMesh, const glm::mat4& model)
				: entity(entity)
				, subMesh(subMesh)
				, model(model)
			{
			}
		};

		struct RemoveFuncArgs
		{
			int entity;
			uint32_t subMesh;
			RemoveFuncArgs() = delete;
			RemoveFuncArgs(RemoveFuncArgs&&) = delete;
			RemoveFuncArgs(const RemoveFuncArgs&) = default;

			RemoveFuncArgs(int entity, uint32_t subMesh)
				: entity(entity)
				, subMesh(subMesh)
			{
			}
		};

		struct RemoveFuncArgs2
		{
			int entity;
			RemoveFuncArgs2() = delete;
			RemoveFuncArgs2(RemoveFuncArgs2&&) = delete;
			RemoveFuncArgs2(const RemoveFuncArgs2&) = default;

			RemoveFuncArgs2(int entity)
				: entity(entity)
			{
			}
		};

		struct DrawRenderResource
		{
			Shared<Texture> textureShadow = nullptr;
			Shared<UniformBuffer> shadowCameraBuffer = nullptr;
			Shared<UniformBuffer> cameraBuffer = nullptr;
			BufferLayout layoutOutPut;

		};

		struct DrawCallResource
		{
			const Shared<Texture>& texture;
			const Shared<Shader>& shader;
			const BatchedRenderObjectVAO& batchVAO;
			const Mesh::PerDrawObject& perDrawObject;
			int renderMode;

			DrawCallResource() = delete;
			DrawCallResource(const DrawCallResource&) = delete;
			DrawCallResource(
				const Shared<Texture>& texture,
				const Shared<Shader>& shader, const BatchedRenderObjectVAO& batchVAO
				, const Mesh::PerDrawObject& perDrawObject, int renderMode)
				: texture(texture)
				, shader(shader)
				, batchVAO(batchVAO)
				, perDrawObject(perDrawObject)
				, renderMode(renderMode)
			{
			}
		};

		
	public:
		using IndicesPair = std::pair<uint32_t, uint32_t>;

		StaticeRenderProxys();
		~StaticeRenderProxys();


		void Clear();
		void BatchesClear();

		void Add(int entity, uint32_t subMesh, const Shared<MeshSingle>& mesh, const Shared<Material>& materiel, const glm::mat4& model);
		void UpdateTransform(int entity, const glm::mat4& model);
		void UpdateTransform(int entity, uint32_t subMesh, const glm::mat4& model);

		void Remove(int entity);
		bool HasEntity(int entity);

		void EventCallback();
		void RenderProxysMainGenerate();
		void RenderProxysMainSubmitDrawList();

		void RenderProxysCurrentGenerate();
		void RenderProxysCurrentSubmitDrawList();


		static bool* GetTestDrawCall() { return &s_TestDrawCall; }
		static bool* GetRenderProxyInstancing() { return &s_RenderProxyInstancing; }
		static bool* GetUseDynamicDatatStruct() { return ProxyDrawCallGenerate::GetUseDynamicDatatStruct(); }
	private:
		bool CreateDrawListMain();
		bool CreateDrawListCurrent();
	    bool CreateDrawList(ProxyDrawCallGenerate* proxyDrawCallGenerate);

		uint32_t CreateToDrawList(const DrawRenderResource& drawResources, uint32_t proxyIndex);

		void GenerateDrawCall(const DrawRenderResource& drawResources, const DrawCallResource& drawCallResource);
		void SubmitDrawList();
		uint32_t RenderProxysMainBatch(uint32_t proxyIndex, const RenderProxy& first, uint32_t proxyCount);

		static void SetupVertexBufferRenderObject(BatchedRenderObjectVAO& batchedRenderObjectVAO, const Shared<MeshSingle>& meshSingle, int lodLevel);
		static void CreateVertexBufferRenderObject(BatchedRenderObjectVAO& batchedRenderObjectVAO, const Shared<MeshSingle>& meshSingle, int lodLevel);
		static void ResizeVertexBufferRenderObject(BatchedRenderObjectVAO& batchedRenderObjectVAO);
		static void UploadeVertexBufferRenderObject(BatchedRenderObjectVAO& batchedRenderObjectVAO);


		bool CheckProxyFromIndex(uint32_t proxyIndex, uint32_t proxyCount, ProxyDrawCallGenerate& drawCallGenerate);

		ProxyDrawCallGenerate m_ProxyDrawCallGenerateMain;
		ProxyDrawCallGenerate m_ProxyDrawCallGenerateCurrent;

		RenderProxysListData m_RenderProxysListData;
		BatchManager m_BatchManager;
		std::vector<ShaderDrawResource> m_DrawCallsVec;

		inline static bool s_TestDrawCall = true;
		inline static bool s_RenderProxyInstancing = true;


	};


}
