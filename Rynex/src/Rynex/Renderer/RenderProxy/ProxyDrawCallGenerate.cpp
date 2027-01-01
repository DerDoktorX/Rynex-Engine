#include <rypch.h>
#include "ProxyDrawCallGenerate.h"

#include <Rynex/Renderer/Rendering/Renderer.h>
#include <Rynex/Renderer/RenderProxy/StaticeRenderProxys.h>


#define RY_DYNAMIC_DATA_STRUCT
namespace Rynex {

	ProxyDrawCallGenerate::ProxyDrawCallGenerate()
        : m_ProxyPtr(nullptr)
        , m_RenderMeshBatchPtr(nullptr)
        , m_ModelMatrixPtr(nullptr)
        , m_NormaleMatrixPtr(nullptr)
        , m_Batch3DKey()
        , m_BatchRenderObjectVertexAttributeObjectPtr(nullptr)
        , m_DrawSpecification(0)
        , m_SubmitCount(0)
    {
    }

	ProxyDrawCallGenerate::~ProxyDrawCallGenerate()
	{
		
	}

	void ProxyDrawCallGenerate::SetRenderTargetLayout(const BufferLayout& layout)
	{
		m_RenderTargetLayout = layout;
	}

	bool ProxyDrawCallGenerate::SetProxyData(RenderProxy& proxy)
	{		

		proxy.Check();
		if (!CheckMaterielConfigs(proxy))
			return false;
		m_ProxyPtr = &proxy;
		return true;
	}

	bool ProxyDrawCallGenerate::SetRenderMeshBatch(const RenderProxy& proxy)
	{
		return SetRenderMeshBatch(proxy.m_MeshBatch);
	}

	bool ProxyDrawCallGenerate::SetRenderMeshBatch(const RenderMeshBatch& renderMeshBatch)
	{
		renderMeshBatch.Check();
		bool result = CheckMaterielConfigs(renderMeshBatch);
		RY_CORE_ASSERT(result, "expect to get only new data!");
		return result;
	}

	void ProxyDrawCallGenerate::SetupShaderDrawList()
	{
		FinishLastDrawCall();
	}

	void ProxyDrawCallGenerate::SubmitShaderDrawListMain()
	{
	    const Span<const ShaderDrawResource> shaderDrawResourceSpan(m_DrawCallsVec.data(), m_DrawCallsVec.size());
	    Renderer::SetShaderDrawResource(Renderer::Main, shaderDrawResourceSpan);
	}

	void ProxyDrawCallGenerate::SubmitShaderDrawListCurrent()
	{
	    const Span<const ShaderDrawResource> shaderDrawResourceSpan(m_DrawCallsVec.data(), m_DrawCallsVec.size());
        Renderer::SetShaderDrawResource(shaderDrawResourceSpan);
	}

	void ProxyDrawCallGenerate::Clear()
	{
		m_CurrentDrawCall.Clear();
		m_ProxyPtr = nullptr;
		m_Batch3DKey = Batch3DKey();
		ClearBatchManger();
		ClearDrawList();
	}

	void ProxyDrawCallGenerate::ClearBatchManger()
	{		
		m_BatchManager.Clear();
	}

	void ProxyDrawCallGenerate::ClearDrawList()
	{
		m_DrawCallsVec.clear();
	}


	void ProxyDrawCallGenerate::SubmitDraw(ProxyGroupView& groupView)
	{
#if 0
		RenderProxy& proxy = groupView.First();

		SetRenderMeshBatch(groupView.m_RenderMeshBatch);
		NextDrawCall(groupView.m_RenderMeshBatch);


		for (RenderProxy& renderProxy : groupView)
		{
			SetProxyData(proxy);
			AddProxyData();
		}
		SetupShaderDrawList();
#else
		BeforeFirstProxy(groupView.m_RenderMeshBatch);
		for (RenderProxy& renderProxy : groupView)
		{
			AddProxyData(renderProxy);
		}
		AfterLastProxy();
#endif
	}


	void ProxyDrawCallGenerate::AddProxyData()
	{
		if (s_UseDynamicDatatStruct)
		{
			AddProxyDataDynamic();
		}
		else
		{
			AddProxyDataStatic();
		}


		m_CurrentDrawCall.m_DrawElement.m_InstancesCount++;
	}

	void ProxyDrawCallGenerate::AddTransformModelData(const glm::mat4& modelMatrix)
	{
		m_ModelMatrixPtr = &modelMatrix;
	}

	void ProxyDrawCallGenerate::AddTransformNormaleData(const glm::mat4& normaleMatrix)
	{
		m_NormaleMatrixPtr = &normaleMatrix;
	}

	void ProxyDrawCallGenerate::NextDrawCall(RenderProxy& proxy)
	{
		if(CheckMaterielConfigs(proxy))
		{
			proxy.Check();
			m_ProxyPtr = &proxy;
			NextDrawCall(proxy.m_MeshBatch);
		}
	}

	void ProxyDrawCallGenerate::NextDrawCall(RenderMeshBatch& meshBatch)
	{
		meshBatch.Check();
		m_RenderMeshBatchPtr = &meshBatch;
		ResetCurrentDrawCall();

		BatchVAO& storeSubmitVertexAttributeObject = m_BatchManager.GetBatchVertexAttributeObject(m_Batch3DKey);
		storeSubmitVertexAttributeObject.Check();
		storeSubmitVertexAttributeObject.Reset();
		m_BatchRenderObjectVertexAttributeObjectPtr = storeSubmitVertexAttributeObject.GetDataEndPtr();
	    RY_CORE_ASSERT(nullptr != m_BatchRenderObjectVertexAttributeObjectPtr, "No valid ptr received!");
		PrepareNewDrawCall();
	}

	void ProxyDrawCallGenerate::FinishLastDrawCall()
	{
		if (nullptr == m_CurrentDrawCall.m_ShaderProgram || (nullptr == m_CurrentDrawCall.m_VAO && 0u == m_CurrentDrawCall.m_IndicesCount && nullptr == m_CurrentDrawCall.m_DrawBuffer &&
				(0u == m_CurrentDrawCall.m_DrawElement.m_InstancesCount || 0u == m_CurrentDrawCall.m_DrawElement.m_IndexCount || -1 == m_CurrentDrawCall.m_DrawElement.m_BaseVertex)))
		{
			RY_CORE_ERROR("m_CurrentDrawCall has some write resource not set!");
			return;
		}
		UploadeArrayDataBufferGPU();
		AddDrawListGlobalResources();

		m_DrawCallsVec.emplace_back(m_CurrentDrawCall);

		constexpr int levelLOD = 0;
		const Shared<Material>& materiel = m_ProxyPtr->GetMaterial();
		if (materiel->HasSpecForDraw(m_RenderTargetLayout, levelLOD))
		{

		}

	}

	void ProxyDrawCallGenerate::ResetCurrentDrawCall()
	{		
		m_CurrentDrawCall = ShaderDrawResource();
	}

	void ProxyDrawCallGenerate::SetArrayDataBufferGPUContainerVertexTransformation()
	{
		RY_CORE_ASSERT(nullptr != m_BatchRenderObjectVertexAttributeObjectPtr);

		if (!s_UseDynamicDatatStruct)
			return;

		std::vector<RenderProxyDynamicElementData>& renderProxyDynamicDataTypeVec = m_BatchRenderObjectVertexAttributeObjectPtr->renderProxyDynamicDataTypeVec;
		Memory::DynamicDataStruct& dynamicDataStruct = m_BatchRenderObjectVertexAttributeObjectPtr->renderObjectDynamicElementStruct;

	

		if(m_RenderTargetLayout.Empty())
		{
			BufferLayout layout = BufferLayout({
				{ SDT::Float4x4 ,"TransformMatrix" },
			}, 1u);

			dynamicDataStruct = Memory::DynamicDataStruct(layout);
			if (renderProxyDynamicDataTypeVec.size() <= 1)
			{
				renderProxyDynamicDataTypeVec.resize(1);
				renderProxyDynamicDataTypeVec.at(0) = RenderProxyDynamicElementData::TransformMatrix;
			}
		}
		else
		{
			
			BufferLayout layout = BufferLayout({
				{ SDT::Float4x4 ,"TransformMatrix" },
				{ SDT::Float4x4 ,"NormaleMatrix" },
				{ SDT::Int ,"Entity" },
				}, 1u);
			layout.SetAutoCompress(true);
			dynamicDataStruct = Memory::DynamicDataStruct(layout);
			constexpr uint64_t maxCount = 3ull;
			if (renderProxyDynamicDataTypeVec.size() <= maxCount)
			{
				renderProxyDynamicDataTypeVec.resize(maxCount);

				renderProxyDynamicDataTypeVec.at(0) = RenderProxyDynamicElementData::TransformMatrix;
				renderProxyDynamicDataTypeVec.at(1) = RenderProxyDynamicElementData::NormaleMatrix;
				renderProxyDynamicDataTypeVec.at(2) = RenderProxyDynamicElementData::EntityID;
			}
		}
	}

	void ProxyDrawCallGenerate::UploadeArrayDataBufferGPU()
	{
		if (!m_BatchRenderObjectVertexAttributeObjectPtr->needUpdate)
		{
			return;
		}

		if (s_UseDynamicDatatStruct)
			UploadArrayDataBufferDynamicGPU();
		else
			UploadArrayDataBufferStaticGPU();

		m_BatchRenderObjectVertexAttributeObjectPtr->currentIndex = 0;
		m_BatchRenderObjectVertexAttributeObjectPtr->needUpdate = false;
	}

	void ProxyDrawCallGenerate::UploadArrayDataBufferDynamicGPU()
	{
		using DynamicStructPtr = Memory::DynamicDataStruct::ContainerValueTypePtr;


		
		Memory::DynamicDataStruct& dynamicDataStruct = m_BatchRenderObjectVertexAttributeObjectPtr->renderObjectDynamicElementStruct;
		BufferLayout layout = dynamicDataStruct.GetLayout();
		DynamicStructPtr dataPtr = dynamicDataStruct.Data();
		const uint64_t layouteBytesSize = dynamicDataStruct.LayouteBytesSize();
		const uint64_t& instanceCount = m_CurrentDrawCall.m_DrawElement.m_InstancesCount;

		const uint64_t count = dynamicDataStruct.Size();
		const uint64_t dynamicDataStructByteSize = dynamicDataStruct.BufferByteSize();
		const uint64_t bytesSize = layouteBytesSize * instanceCount;
		RY_CORE_ASSERT(instanceCount <= count, "Buffer overflow by element count!");
		RY_CORE_ASSERT(bytesSize <= dynamicDataStructByteSize, "Buffer overflow by byte Size!");

		
		uint8_t* bytePtr = reinterpret_cast<uint8_t*>(dataPtr);
		UploadVertexBufferFromContainer(m_BatchRenderObjectVertexAttributeObjectPtr->instanceObjectBuffer, layout, BufferFlag::None, bytePtr, bytesSize);

	}

	void ProxyDrawCallGenerate::UploadArrayDataBufferStaticGPU()
	{

		const BufferFlagGPU flag = BufferFlag::Dynamic;

		if (m_RenderTargetLayout.Empty())
		{
			static const BufferLayout layoutDepth = BufferLayout({
			   { SDT::Float4x4 ,"TransformMatrix" },
			}, 1u);
			Batch::Render3DMeshObjectTransform* dataBufferPtr = m_BatchRenderObjectVertexAttributeObjectPtr->renderObjectTransformVec.data();
			const uint8_t* dataPtr = reinterpret_cast<uint8_t*>(dataBufferPtr);
			constexpr uint64_t layoutBytesSize = sizeof(Batch::Render3DMeshObject);
			const uint32_t instanceCount = m_CurrentDrawCall.m_DrawElement.m_InstancesCount;

			const uint64_t bytesSize = layoutBytesSize * instanceCount;
			UploadVertexBufferFromContainer(m_BatchRenderObjectVertexAttributeObjectPtr->instanceObjectBuffer, layoutDepth, flag, dataPtr, bytesSize);

			return;
		}
		static const BufferLayout layoutShade = BufferLayout({
			   { SDT::Float4x4 ,"TransformMatrix" },
			   { SDT::Float4x4 ,"NormaleMatrix" },
			   { SDT::Int ,"Entity" },
			   { SDT::Int3 ,"Empty" }
		}, 1u);
		Batch::Render3DMeshObject* dataBufferPtr = m_BatchRenderObjectVertexAttributeObjectPtr->renderObjectVec.data();
		const uint8_t* dataPtr = reinterpret_cast<uint8_t*>(dataBufferPtr);
        constexpr uint64_t layoutBytesSize = sizeof(Batch::Render3DMeshObject);
		const uint32_t instanceCount = m_CurrentDrawCall.m_DrawElement.m_InstancesCount;
		const uint64_t bytesSize = layoutBytesSize * instanceCount;
		UploadVertexBufferFromContainer(m_BatchRenderObjectVertexAttributeObjectPtr->instanceObjectBuffer, layoutShade, flag, dataPtr, bytesSize);
	}

	void ProxyDrawCallGenerate::AddProxyDataDynamic()
	{
	    RY_CORE_ASSERT(nullptr!=m_BatchRenderObjectVertexAttributeObjectPtr, "nullptr invalid");
		AddDataArray(0, m_BatchRenderObjectVertexAttributeObjectPtr->renderObjectDynamicElementStruct, m_BatchRenderObjectVertexAttributeObjectPtr->currentIndex);
		m_BatchRenderObjectVertexAttributeObjectPtr->needUpdate = true;
		m_BatchRenderObjectVertexAttributeObjectPtr->currentIndex++;
	}

	void ProxyDrawCallGenerate::AddProxyDataStatic()
	{
		const int entityID = m_ProxyPtr->m_Entity;
#ifdef RY_USE_SINGLE_DATA_STRUCTS_FOR_DATA
		const glm::mat4& transfromMatrix = *m_ModelMatrixPtr;
		const glm::mat4& normaleMatrix = *m_NormaleMatrixPtr;
		if (m_RenderTargetLayout.Empty())
		{
			Batch::Render3DMeshObject batchedRenderObjectVAO = Batch::Render3DMeshObject{
				transfromMatrix
			};
			m_BatchRenderObjectVertexAttributeObjectPtr->AddRenderObject(batchedRenderObjectVAO);
			return;
		}
#else

		const glm::mat4& transformMatrix = m_ProxyPtr->m_Model;
		if (m_RenderTargetLayout.Empty())
		{
			Batch::Render3DMeshObject batchedRenderObjectVAO = Batch::Render3DMeshObject{
				transformMatrix
			};
			m_BatchRenderObjectVertexAttributeObjectPtr->AddRenderObject(batchedRenderObjectVAO);
			return;
		}
		glm::mat4 normaleMatrix = glm::inverse(glm::transpose(transformMatrix));
#endif
		const Batch::Render3DMeshObject batchedRenderObjectVAO = Batch::Render3DMeshObject{
			transformMatrix, normaleMatrix,
			glm::vec4{ entityID, -10, -11, -12 }
		};
		m_BatchRenderObjectVertexAttributeObjectPtr->AddRenderObject(batchedRenderObjectVAO);
	}

#ifdef RY_OPENGL_USE_ARRAY_BUFFER
	void ProxyDrawCallGenarter::UploadVertexBufferFromContainer(Ref<VertexBuffer>& vertexBuffer, const BufferLayout& layout, BufferDataUsage usage, const uint8_t* dataPtr, uint64_t bytesSize)
#else
	void ProxyDrawCallGenerate::UploadVertexBufferFromContainer(Shared<VertexBuffer>& vertexBuffer, const BufferLayout& layout, BufferFlagGPU flag, const uint8_t* dataPtr, uint64_t bytesSize)

#endif
	{
		RY_CORE_ASSERT(nullptr != m_CurrentDrawCall.m_VAO);

		if (nullptr == vertexBuffer)
		{
#ifdef RY_OPENGL_USE_ARRAY_BUFFER
			vertexBuffer = VertexBuffer::Create(dataPtr, bytesSize, usage, layout);
#else
			vertexBuffer = VertexBuffer::Create(dataPtr, bytesSize, flag, layout);
#endif
			m_CurrentDrawCall.m_VAO->AddVertexBuffer(vertexBuffer, layout);
		}
		else
		{
			uint32_t bufferByteSize = vertexBuffer->GetByteSize();
			if (bufferByteSize < bytesSize)
			{
				vertexBuffer->ResizeBuffer(dataPtr, bytesSize);
			}
			else
			{
				vertexBuffer->SetData(dataPtr, bytesSize);
			}
		}
	}


	void ProxyDrawCallGenerate::UploadeStorageBufferFromContainer(Shared<StorageBuffer>& storageBuffer, BufferFlagGPU flag, const uint8_t* dataPtr, uint64_t bytesSize)
	{
		if (nullptr == storageBuffer)
		{
			storageBuffer = StorageBuffer::Create(dataPtr, bytesSize, flag);
		}
		else
		{
			const uint32_t bufferByteSize = storageBuffer->GetByteSize();
			if (bufferByteSize < bytesSize)
			{
				storageBuffer->ResizeBuffer(dataPtr, bytesSize);
			}
			else
			{
				storageBuffer->SetData(dataPtr, bytesSize);
			}
		}
	}

#ifdef RY_OPENGL_OLD_UNIFORM
	void ProxyDrawCallGenarter::UploadUniformBufferFromContainer(Ref<UniformBuffer>& uniformBuffer, const BufferLayout& layout, BufferDataUsage usage, const uint8_t* dataPtr, uint64_t bytesSize)
#else
	void ProxyDrawCallGenerate::UploadUniformBufferFromContainer(Shared<UniformBuffer>& uniformBuffer, const BufferLayout& layout, BufferFlagGPU flag, const uint8_t* dataPtr, uint64_t bytesSize)
#endif
	{
		if (nullptr == uniformBuffer)
		{
#ifdef RY_OPENGL_OLD_UNIFORM
			uniformBuffer = UniformBuffer::Create(dataPtr, bytesSize, layout, usage);
#else
			uniformBuffer = UniformBuffer::Create(dataPtr, bytesSize, layout, flag);
#endif


		}
		else
		{
			uint32_t bufferByteSize = uniformBuffer->GetByteSize();
			if (bufferByteSize < bytesSize)
			{
#ifdef RY_OPENGL_OLD_UNIFORM
				uniformBuffer = UniformBuffer::Create(dataPtr, bytesSize, layout, usage);
#else
				uniformBuffer = UniformBuffer::Create(dataPtr, bytesSize, layout, flag);
#endif

			}
			else
			{
				uniformBuffer->SetData(dataPtr, bytesSize);
			}
		}
	}

	void ProxyDrawCallGenerate::AddDrawListGlobalResources()
	{
		AddDrawListGlobalResourcesCameraData();
		AddDrawListGlobalResourcesShadow();
	}

	void ProxyDrawCallGenerate::AddDrawListGlobalResourcesCameraData()
	{
		constexpr uint32_t bindSlotCameraUB = 1;
		Shared<UniformBuffer> buffer;
		if (m_RenderTargetLayout.Empty())
		{
			buffer = Renderer::GetPackegeCameraUniformBuffer();
		}
		else
		{
			buffer = Renderer::GetPackegeCameraUniformBuffer(Renderer::Main);
		}
		m_CurrentDrawCall.GetBindUniform().at(bindSlotCameraUB) = buffer;
	}

	void ProxyDrawCallGenerate::AddDrawListGlobalResourcesShadow()
	{
		if (m_RenderTargetLayout.Empty())
			return;
		uint32_t foundCount = 0;
		
		constexpr uint32_t bindSlotShadowUB = 2;
		constexpr uint32_t bindSlotDepthShadowTex = 1;
		constexpr uint32_t maxCount = 1;

		Renderer::ForEchStoredPassedRenderPass(
			[&](const RenderPassCollectionView renderPassCollectionView)->void
			{
				if(maxCount <= foundCount)
					return;
				if ("Shadow" != renderPassCollectionView.GetName())
					return;

				Shared<RenderTarget> target = renderPassCollectionView.GetRenderTarget();
				if (nullptr == target)
					return;

				const Shared<Framebuffer>& framebuffer = target->GetFramebuffer();
				if (nullptr == framebuffer)
					return;

				Shared<Texture> depthTexture = framebuffer->GetDepthTexture();
				if (nullptr == depthTexture)
					return;

				const Shared<UniformBuffer>& packegeCameraUniform = renderPassCollectionView.GetPackegeCameraUniform();
				if (nullptr == packegeCameraUniform)
					return;

				m_CurrentDrawCall.GetBindUniformAt(bindSlotShadowUB) = packegeCameraUniform;
				m_CurrentDrawCall.GetBindTextureAt(bindSlotShadowUB) = depthTexture;
				foundCount++;
				
			}
		);

		if (maxCount <= foundCount)
			return;

		m_CurrentDrawCall.GetBindUniformAt(bindSlotShadowUB) = Renderer::GetPackegeCameraUniformBuffer(Renderer::Main);
		m_CurrentDrawCall.GetBindTextureAt(bindSlotDepthShadowTex) = Texture::White();

	}

	

	void ProxyDrawCallGenerate::PrepareNewDrawCall()
	{
		constexpr uint32_t bindSlotMaterielUB = 3;
		constexpr uint32_t bindTexAlbedo = 0;

		constexpr int levelLOD = 0;
		const Shared<Material>& materiel = m_ProxyPtr->GetMaterial();
		const Shared<MeshSingle>& meshSingle = m_ProxyPtr->GetMesh();

		Shared<VertexArray>& vertexArrayObject = m_BatchRenderObjectVertexAttributeObjectPtr->vertexArray;
		const Shared<IndexBuffer>& iab = m_RenderTargetLayout.Empty() ? meshSingle->GetDepthIndexBuffer() : meshSingle->GetShadeIndexBuffer();
		
		// Renderer::GetDrawContext().PushScope("Mesh", mesh->Handle);
		if (nullptr == vertexArrayObject)
		{
			vertexArrayObject = VertexArray::Create();
		    const Shared<VertexBuffer>& vertexAttributeBufferPosition = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributePosition);
		    const Shared<VertexBuffer>& vertexAttributeBufferTextureCoord = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributeTextureCoord);
		    const Shared<VertexBuffer>& vertexAttributeBufferNormale = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributeNormale);
		    vertexArrayObject->AddVertexBuffer(vertexAttributeBufferPosition);
		    vertexArrayObject->AddVertexBuffer(vertexAttributeBufferTextureCoord);
		    vertexArrayObject->AddVertexBuffer(vertexAttributeBufferNormale);
			vertexArrayObject->SetIndexBuffer(iab);
			SetArrayDataBufferGPUContainerVertexTransformation();
			m_BatchRenderObjectVertexAttributeObjectPtr->needUpdate = true;
		}
		else if (s_UseDynamicDatatStruct && m_BatchRenderObjectVertexAttributeObjectPtr->renderObjectDynamicElementStruct.Empty())
		{
		    SetArrayDataBufferGPUContainerVertexTransformation();
		    m_BatchRenderObjectVertexAttributeObjectPtr->needUpdate = true;
		}
		

		if (nullptr == m_BatchRenderObjectVertexAttributeObjectPtr->materielUB)
		{
			m_BatchRenderObjectVertexAttributeObjectPtr->materielUB = materiel->GetMaterielUniformBuffer();
		}
		m_CurrentDrawCall.m_DrawElement.m_BaseInstance = 0;
		m_CurrentDrawCall.m_DrawElement.m_BaseVertex = 0;
		m_CurrentDrawCall.m_VAO = vertexArrayObject;
		m_CurrentDrawCall.m_DrawElement.m_IndexCount = iab->GetCount();

		if(materiel->HasSpecForDraw(m_RenderTargetLayout, levelLOD))
		{
			// Renderer::GetDrawContext().PushScope("Materiel", materiel->Handle);
			m_DrawSpecification = materiel->GetDrawSpecification(m_RenderTargetLayout, levelLOD);
			m_CurrentDrawCall.m_ShaderProgram = materiel->GetShaderForDraw(m_RenderTargetLayout, levelLOD);

			if (!m_RenderTargetLayout.Empty())
			{
				m_CurrentDrawCall.GetBindTexture().at(bindTexAlbedo) = materiel->GetTextureForDraw(m_RenderTargetLayout, levelLOD).front();
				m_CurrentDrawCall.GetBindUniform().at(bindSlotMaterielUB) = m_BatchRenderObjectVertexAttributeObjectPtr->materielUB;
			}
			m_CurrentDrawCall.m_RenderMode = materiel->GetRenderMode(m_RenderTargetLayout, levelLOD);

		}
		
		m_CurrentDrawCall.m_DrawElement.m_InstancesCount = 0;

	}

	void ProxyDrawCallGenerate::SetProxyBufferData()
	{
		uint32_t index = 0;
		
	}

	void ProxyDrawCallGenerate::SetArrayDataFromProxy(const RenderProxyDynamicElementData& dynamicElementData, Memory::DynamicDataStruct& dynamicData, uint64_t elementIndex, uint32_t arrayIndex)
	{
		switch (dynamicElementData)
		{
		case RenderProxyDynamicElementData::None:
			break;

		case RenderProxyDynamicElementData::EntityID:
		{
			RY_CORE_ASSERT(nullptr != m_ProxyPtr, "not set ptr");
			const int& entityID = m_ProxyPtr->m_Entity;
			dynamicData.Set<int>(elementIndex, arrayIndex, entityID);
			break;
		}
		case RenderProxyDynamicElementData::TransformMatrix:
		{
#ifdef RY_USE_SINGLE_DATA_STRUCTS_FOR_DATA
			RY_CORE_ASSERT(nullptr != m_ModelMatrixPtr, "not set ptr");
			const glm::mat4& transfromMatrix = *m_ModelMatrixPtr;
#else
			const glm::mat4& transformMatrix = m_ProxyPtr->m_Model;
#endif
			dynamicData.Set<glm::mat4>(elementIndex, arrayIndex, transformMatrix);
			break;
		}
		case RenderProxyDynamicElementData::NormaleMatrix:
		{
#ifdef RY_USE_SINGLE_DATA_STRUCTS_FOR_DATA
			RY_CORE_ASSERT(nullptr != m_NormaleMatrixPtr, "not set ptr");
			const glm::mat4& normaleMatrix = *m_NormaleMatrixPtr;
#else
			const glm::mat4& transformMatrix = m_ProxyPtr->m_Model;
			const glm::mat4 normaleMatrix = glm::inverse(glm::transpose(transformMatrix));
#endif
			dynamicData.Set<glm::mat4>(elementIndex, arrayIndex, normaleMatrix);
			break;
		}
		case RenderProxyDynamicElementData::Empty_Int_1:
		case RenderProxyDynamicElementData::Empty_Uint_1:
		{
            constexpr int empty0 = -10;
			dynamicData.Set<int>(elementIndex, arrayIndex, empty0);
			break;
		}
		case RenderProxyDynamicElementData::Empty_Int_2:
		case RenderProxyDynamicElementData::Empty_Uint_2:
		{
			constexpr glm::ivec2 empty1 = { -10, -11 };
			dynamicData.Set<glm::ivec2>(elementIndex, arrayIndex, empty1);
			break;
		}
		case RenderProxyDynamicElementData::Empty_Int_3:
		case RenderProxyDynamicElementData::Empty_Uint_3:
		{
			constexpr glm::ivec3 empty2 = { -10, -11, -12 };
			dynamicData.Set<glm::ivec3>(elementIndex, arrayIndex, empty2);
			break;
		}

		case RenderProxyDynamicElementData::Empty_Int_4:
		case RenderProxyDynamicElementData::Empty_Uint_4:
		{
			constexpr glm::ivec4 empty3 = { -10, -11, -12, -13 };
			dynamicData.Set<glm::ivec4>(elementIndex, arrayIndex, empty3);
			break;
		}

		case RenderProxyDynamicElementData::Empty_Float_1:
		{
			constexpr float empty0 = -10.0f;
			dynamicData.Set<float>(elementIndex, arrayIndex, empty0);
			break;
		}
		case RenderProxyDynamicElementData::Empty_Float_2:
		{
			constexpr glm::vec2 empty1 = { -10.0f, -11.0f };
			dynamicData.Set<glm::vec2>(elementIndex, arrayIndex, empty1);
			break;
		}
		case RenderProxyDynamicElementData::Empty_Float_3:
		{
			constexpr glm::vec3 empty2 = { -10.0f, -11.0f, -12.0f };
			dynamicData.Set<glm::vec3>(elementIndex, arrayIndex, empty2);
			break;
		}
		case RenderProxyDynamicElementData::Empty_Float_4:
		{
			constexpr glm::vec4 empty3 = { -10.0f, -11.0f, -12.0f,- 13.0f };
			dynamicData.Set<glm::vec4>(elementIndex, arrayIndex, empty3);
			break;
		}

		case RenderProxyDynamicElementData::Texture_0_Index:
		case RenderProxyDynamicElementData::Texture_1_Index:
		case RenderProxyDynamicElementData::Texture_2_Index:
		case RenderProxyDynamicElementData::Texture_3_Index:
		case RenderProxyDynamicElementData::Texture_4_Index:
		case RenderProxyDynamicElementData::Texture_5_Index:
		case RenderProxyDynamicElementData::Texture_6_Index:
		case RenderProxyDynamicElementData::Texture_7_Index:
		case RenderProxyDynamicElementData::MaterielIndex:
		{
			RY_CORE_FATAL("not defined behavior for enum: {}.", magic_enum::enum_name(dynamicElementData));
		}
		default:
		{
			RY_CORE_ASSERT(false);
			break;
		}
			
		}
	}

	void ProxyDrawCallGenerate::AddDataArray(uint32_t indexVec, Memory::DynamicDataStruct& dynamicData, uint32_t currentIndex)
	{
		RY_CORE_ASSERT(nullptr != m_ProxyPtr);
		const uint64_t elementCount = dynamicData.LayoutElementCount();

		if (dynamicData.Size() <= currentIndex)
		{
			const uint64_t resizeSize = currentIndex + 1ull;
			dynamicData.Resize(resizeSize);
		}

		RY_CORE_ASSERT(currentIndex < dynamicData.Size());

		for(uint64_t i = 0ull; i < elementCount; i++)
		{
			const RenderProxyDynamicElementData& renderProxyDynamicTypeData = m_BatchRenderObjectVertexAttributeObjectPtr->renderProxyDynamicDataTypeVec.at(i);
			SetArrayDataFromProxy(renderProxyDynamicTypeData, dynamicData, i, currentIndex);
		}
		
	}

	bool ProxyDrawCallGenerate::CheckMaterielConfigs(const RenderProxy& proxy)
	{
		return CheckMaterielConfigs(proxy.m_MeshBatch);
	}

	void ProxyDrawCallGenerate::BeforeFirstProxy(RenderMeshBatch& meshBatch)
	{
	}

	void ProxyDrawCallGenerate::AddProxyData(RenderProxy& proxy)
	{
		SetProxyData(proxy);
		AddProxyData();
	}

	void ProxyDrawCallGenerate::AfterLastProxy()
	{
		SetupShaderDrawList();
	}

	bool ProxyDrawCallGenerate::CheckMaterielConfigs(const RenderMeshBatch& meshBatch)
	{
		constexpr int levelLOD = 0;
		const Shared<Material>& materiel = meshBatch.m_Materiel;
		const Shared<MeshSingle>& mesh = meshBatch.m_Mesh;
		DrawSpecification::BatchConfig darwSpec = materiel->GetDrawSpecification(m_RenderTargetLayout, levelLOD);
		Batch3DKey batch3DKey = Batch3DKey(materiel, mesh, m_RenderTargetLayout, levelLOD);
		bool result = batch3DKey == m_Batch3DKey;
		if (!result)
		{
			m_Batch3DKey = batch3DKey;
		}

		return result;
	}
}