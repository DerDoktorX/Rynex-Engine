#pragma once
#include <Rynex/Memory/DynamicDataStruct.h>
#include <Rynex/Renderer/Rendering/Batch3DKey.h>
#include <Rynex/Renderer/Rendering/RenderTarget.h>
#include <Rynex/Renderer/PiplineObjects/Batching/BatchManager.h>


namespace Rynex {

	struct RenderMeshBatch;
	struct RenderProxy;
	struct ProxyGroupView;
	struct BatchedRenderObjectVAO;
	class Batch3DKey;
	enum class RenderProxyDynamicElementData;


	class ProxyDrawCallGenerate
	{
	public:
		using BufferGPU = std::variant<Shared<Texture>, Shared<LinkedTextureArray>, Shared<BindlessTextureArray>>;
		using ElementBufferGPU = std::variant<Shared<VertexBuffer>, Shared<StorageBuffer>, Shared<UniformBuffer>>;
		using ContainerBufferGPU = std::vector<BufferGPU>;
	// public member variable -------------------------------------------------------------------------------------------------
		ProxyDrawCallGenerate();
		virtual ~ProxyDrawCallGenerate();
		void SetRenderTargetLayout(const BufferLayout& layout);
		bool SetProxyData(RenderProxy& proxy);
		bool SetRenderMeshBatch(const RenderProxy& proxy);
		bool SetRenderMeshBatch(const RenderMeshBatch& renderMeshBatch);

		void AddProxyData();
		void AddTransformModelData(const glm::mat4& modelMatrix);
		void AddTransformNormaleData(const glm::mat4& normaleMatrix);


		void SetupShaderDrawList();

		void NextDrawCall(RenderProxy& proxy);
		void NextDrawCall(RenderMeshBatch& meshBatch);
		void SubmitShaderDrawListMain();
		void SubmitShaderDrawListCurrent();
		void Clear();
		void ClearBatchManger();
		void ClearDrawList();

		static bool* GetUseDynamicDatatStruct() { return &s_UseDynamicDatatStruct; }
		virtual void SubmitDraw(ProxyGroupView& groupView);


	private:
		void FinishLastDrawCall();
		void ResetCurrentDrawCall();
		void SetArrayDataBufferGPUContainerVertexTransformation();

		void UploadeArrayDataBufferGPU();
		void UploadArrayDataBufferDynamicGPU();
		void UploadArrayDataBufferStaticGPU();

		void AddProxyDataDynamic();
		void AddProxyDataStatic();


		void UploadVertexBufferFromContainer(Shared<VertexBuffer>& vertexBuffer, const BufferLayout& layout, BufferFlagGPU flag, const uint8_t* dataPtr, uint64_t bytesSize);
		void UploadUniformBufferFromContainer(Shared<UniformBuffer>& uniformBuffer, const BufferLayout& layout, BufferFlagGPU flag, const uint8_t* dataPtr, uint64_t bytesSize);


		void UploadeStorageBufferFromContainer(Shared<StorageBuffer>& storageBuffer, BufferFlagGPU flag, const uint8_t* dataPtr, uint64_t bytesSize);

		void AddDrawListGlobalResources();
		void AddDrawListGlobalResourcesCameraData();
		void AddDrawListGlobalResourcesShadow();

		void PrepareNewDrawCall();
		void SetProxyBufferData();
		void SetArrayDataFromProxy(const RenderProxyDynamicElementData& dynamicElementData, Memory::DynamicDataStruct& dynamicData, uint64_t elementIndex, uint32_t arrayIndex);
		void AddDataArray(uint32_t indexVec, Memory::DynamicDataStruct& dynamicDataStruct, uint32_t currentIndex);
		bool CheckMaterielConfigs(const RenderMeshBatch& meshBatch);
		bool CheckMaterielConfigs(const RenderProxy& proxy);

		void BeforeFirstProxy(RenderMeshBatch& meshBatch);
		void AddProxyData(RenderProxy& proxy);
		void AfterLastProxy();

		RenderProxy* m_ProxyPtr;
		RenderMeshBatch* m_RenderMeshBatchPtr;
		const glm::mat4* m_ModelMatrixPtr;
		const glm::mat4* m_NormaleMatrixPtr;

		BufferLayout m_RenderTargetLayout;
		ShaderDrawResource m_CurrentDrawCall;

		Batch3DKey m_Batch3DKey;
		
		std::vector<ShaderDrawResource> m_DrawCallsVec;
		BatchedRenderObjectVAO* m_BatchRenderObjectVertexAttributeObjectPtr;
		BatchManager m_BatchManager;
		DrawSpecification::BatchConfig m_DrawSpecification;
		uint32_t m_SubmitCount;

		inline static bool s_UseDynamicDatatStruct = true;
	};
}
