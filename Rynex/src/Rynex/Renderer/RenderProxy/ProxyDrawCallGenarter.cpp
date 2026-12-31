#include <rypch.h>
#include "ProxyDrawCallGenarter.h"

#include <Rynex/Renderer/Rendering/Renderer.h>
#include <Rynex/Renderer/RenderProxy/StaticeRenderProxys.h>


#define RY_DYNAMIC_DATA_STRUCT
namespace Rynex {

	ProxyDrawCallGenarter::ProxyDrawCallGenarter()
		: m_ProxyPtr(nullptr)
		, m_RenderMeshBatchPtr(nullptr)
		, m_ModelMatrixPtr(nullptr)
		, m_NormaleMatrixPtr(nullptr)
		, m_Batch3DKey()
		, m_DrawSpecifcation(0)
		, m_SubmitCount(0)
	{
	}

	ProxyDrawCallGenarter::~ProxyDrawCallGenarter()
	{
		
	}

	void ProxyDrawCallGenarter::SetRenderTargetLayout(const BufferLayout& layout)
	{
		m_RenderTragetLayoute = layout;
	}

	bool ProxyDrawCallGenarter::SetProxyData(RenderProxy& proxy)
	{		

		proxy.Check();
		if (!CheckMaterielConfigs(proxy))
			return false;
		m_ProxyPtr = &proxy;
		return true;
	}

	bool ProxyDrawCallGenarter::SetRenderMeshBatch(const RenderProxy& proxy)
	{
		return SetRenderMeshBatch(proxy.m_MeshBatch);
	}

	bool ProxyDrawCallGenarter::SetRenderMeshBatch(const RenderMeshBatch& renderMeshBatch)
	{
		renderMeshBatch.Check();
		bool result = CheckMaterielConfigs(renderMeshBatch);
		RY_CORE_ASSERT(result, "expext to get only new data!");
		return result;
	}

	void ProxyDrawCallGenarter::SetubShaderDrawList()
	{
		FinishLastDrawCall();
	}

	void ProxyDrawCallGenarter::SubmiteShaderDrawListMain()
	{
	    Span<const ShaderDrawResource> shaderDrawResourceSpan(m_DrawCallsVec.data(), m_DrawCallsVec.size());
	    Renderer::SetShaderDrawResourceMain(shaderDrawResourceSpan);
	}

	void ProxyDrawCallGenarter::SubmiteShaderDrawListCurent()
	{
	    Span<const ShaderDrawResource> shaderDrawResourceSpan(m_DrawCallsVec.data(), m_DrawCallsVec.size());
        Renderer::SetShaderDrawResourceCurrent(shaderDrawResourceSpan);
	}

	void ProxyDrawCallGenarter::Clear()
	{
		m_CurentDrawCall.Clear();
		m_ProxyPtr = nullptr;
		m_Batch3DKey = Batch3DKey();
		ClearBatchManger();
		ClearDrawList();
	}

	void ProxyDrawCallGenarter::ClearBatchManger()
	{		
		m_BatchManager.Clear();
	}

	void ProxyDrawCallGenarter::ClearDrawList()
	{
		m_DrawCallsVec.clear();
	}


	void ProxyDrawCallGenarter::SubmiteDraw(ProxyGroupView& groupView)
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
		SetubShaderDrawList();
#else
		BeforFirstProxy(groupView.m_RenderMeshBatch);
		for (RenderProxy& renderProxy : groupView)
		{
			AddProxyData(renderProxy);
		}
		AfterLastProxy();
#endif
	}


	void ProxyDrawCallGenarter::AddProxyData()
	{
		if (s_UseDyamincDatatStruct)
		{
			AddProxyDataDynamic();
		}
		else
		{
			AddProxyDataStatic();
		}


		m_CurentDrawCall.m_DrawElement.m_InstancesCount++;
	}

	void ProxyDrawCallGenarter::AddTranfromModelData(const glm::mat4& modelMatrix)
	{
		m_ModelMatrixPtr = &modelMatrix;
	}

	void ProxyDrawCallGenarter::AddTranfromNormaleData(const glm::mat4& normaleMatrix)
	{
		m_NormaleMatrixPtr = &normaleMatrix;
	}

	void ProxyDrawCallGenarter::NextDrawCall(RenderProxy& proxy)
	{
		if(CheckMaterielConfigs(proxy))
		{
			proxy.Check();
			m_ProxyPtr = &proxy;
			NextDrawCall(proxy.m_MeshBatch);
		}
	}

	void ProxyDrawCallGenarter::NextDrawCall(RenderMeshBatch& meshBatch)
	{
		meshBatch.Check();
		m_RenderMeshBatchPtr = &meshBatch;
		ResetCurentDrawCall();

		BatchVAO& storeSubmiteVAO = m_BatchManager.GetBatchVAO(m_Batch3DKey);
		storeSubmiteVAO.Check();
		storeSubmiteVAO.Reset();
		m_BatchRenderObjectVAOPtr = storeSubmiteVAO.GetDataEndPtr();
	    RY_CORE_ASSERT(nullptr!=m_BatchRenderObjectVAOPtr, "No valid ptr received!");
		PertepairNewDrawCall();
	}

	void ProxyDrawCallGenarter::FinishLastDrawCall()
	{
		if (nullptr == m_CurentDrawCall.m_ShaderProgram || (nullptr == m_CurentDrawCall.m_VAO && 0u == m_CurentDrawCall.m_IndicesCount && nullptr == m_CurentDrawCall.m_DrawBuffer &&
				(0u == m_CurentDrawCall.m_DrawElement.m_InstancesCount || 0u == m_CurentDrawCall.m_DrawElement.m_IndexCount || -1 == m_CurentDrawCall.m_DrawElement.m_BaseVertex)))
		{
			RY_CORE_ERROR("m_CurrentDrawCall has some write resource not set!");
			return;
		}
		UplodeArrayDataBufferGPU();
		AddDrawListGlobleResources();

		m_DrawCallsVec.emplace_back(m_CurentDrawCall);

		constexpr int levelLOD = 0;
		const Shared<Material>& materiel = m_ProxyPtr->GetMaterial();
		if (materiel->HasSpecForDraw(m_RenderTragetLayoute, levelLOD))
		{
			// Renderer::GetDrawContext().PopScope();
		}
		// Renderer::GetDrawContext().PopScope();
	}

	void ProxyDrawCallGenarter::ResetCurentDrawCall()
	{		
		m_CurentDrawCall = ShaderDrawResource();
	}

	void ProxyDrawCallGenarter::SetArrayDataBufferGPUContainerVertexTransformtion()
	{
		RY_CORE_ASSERT(nullptr != m_BatchRenderObjectVAOPtr);

		if (!s_UseDyamincDatatStruct)
			return;

		std::vector<RenderProxyDynamicElenenttData>& renderProxyDynamicDataTypeVec = m_BatchRenderObjectVAOPtr->renderProxyDynamicDataTypeVec;
		Memory::DynamicDataStruct& dynamicDataStruct = m_BatchRenderObjectVAOPtr->renderObjectDynamicElementStruct;

	

		if(m_RenderTragetLayoute.Empty())
		{
			BufferLayout layout = BufferLayout({
				{ SDT::Float4x4 ,"TransformMatrix" },
			}, 1u);

			dynamicDataStruct = Memory::DynamicDataStruct(layout);
			if (renderProxyDynamicDataTypeVec.size() <= 1)
			{
				renderProxyDynamicDataTypeVec.resize(1);
				renderProxyDynamicDataTypeVec.at(0) = RenderProxyDynamicElenenttData::TransformMatrix;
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

				renderProxyDynamicDataTypeVec.at(0) = RenderProxyDynamicElenenttData::TransformMatrix;
				renderProxyDynamicDataTypeVec.at(1) = RenderProxyDynamicElenenttData::NormaleMatrix;
				renderProxyDynamicDataTypeVec.at(2) = RenderProxyDynamicElenenttData::EntityID;
			}
		}
	}

	void ProxyDrawCallGenarter::UplodeArrayDataBufferGPU()
	{
		if (!m_BatchRenderObjectVAOPtr->needUpdate)
		{
			return;
		}

		if (s_UseDyamincDatatStruct)
			UplodeArrayDataBufferDynamicGPU();
		else
			UplodeArrayDataBufferStaticGPU();

		m_BatchRenderObjectVAOPtr->currentIndex = 0;
		m_BatchRenderObjectVAOPtr->needUpdate = false;
	}

	void ProxyDrawCallGenarter::UplodeArrayDataBufferDynamicGPU()
	{
		using DynamicStructPtr = Memory::DynamicDataStruct::ContainerValueTypePtr;


		
		Memory::DynamicDataStruct& dynamicDataStruct = m_BatchRenderObjectVAOPtr->renderObjectDynamicElementStruct;
		BufferLayout layout = dynamicDataStruct.GetLayout();
		DynamicStructPtr dataPtr = dynamicDataStruct.Data();
		const uint64_t layouteBytesSize = dynamicDataStruct.LayouteBytesSize();
		const uint64_t& instanceCount = m_CurentDrawCall.m_DrawElement.m_InstancesCount;

		const uint64_t count = dynamicDataStruct.Size();
		const uint64_t dynamicDataStructByteSize = dynamicDataStruct.BufferByteSize();
		const uint64_t bytesSize = layouteBytesSize * instanceCount;
		RY_CORE_ASSERT(instanceCount <= count, "Buffer overflow by element count!");
		RY_CORE_ASSERT(bytesSize <= dynamicDataStructByteSize, "Buffer overflow by byte Size!");

		
		uint8_t* bytePtr = reinterpret_cast<uint8_t*>(dataPtr);
		UplodedeVertexBufferFromContainer(m_BatchRenderObjectVAOPtr->instanceObjectBuffer, layout, BufferFlag::None, bytePtr, bytesSize);

	}

	void ProxyDrawCallGenarter::UplodeArrayDataBufferStaticGPU()
	{

		const BufferFlagGPU flag = BufferFlag::Dynamic;

		if (m_RenderTragetLayoute.Empty())
		{
			static const BufferLayout layoutDepth = BufferLayout({
			   { SDT::Float4x4 ,"TransformMatrix" },
			}, 1u);
			Batch::Render3DMeshObjectTransform* dataBufferPtr = m_BatchRenderObjectVAOPtr->renderObjectTransformVec.data();
			uint8_t* dataPtr = reinterpret_cast<uint8_t*>(dataBufferPtr);
			uint64_t layouteBytesSize = sizeof(Batch::Render3DMeshObject);
			const uint32_t& instaceCount = m_CurentDrawCall.m_DrawElement.m_InstancesCount;

			const uint64_t bytesSize = layouteBytesSize * instaceCount;
			UplodedeVertexBufferFromContainer(m_BatchRenderObjectVAOPtr->instanceObjectBuffer, layoutDepth, flag, dataPtr, bytesSize);

			return;
		}
		static const BufferLayout layoutShade = BufferLayout({
			   { SDT::Float4x4 ,"TransformMatrix" },
			   { SDT::Float4x4 ,"NormaleMatrix" },
			   { SDT::Int ,"Entity" },
			   { SDT::Int3 ,"Empty" }
		}, 1u);
		Batch::Render3DMeshObject* dataBufferPtr = m_BatchRenderObjectVAOPtr->renderObjectVec.data();
		uint8_t* dataPtr = reinterpret_cast<uint8_t*>(dataBufferPtr);
		uint64_t layouteBytesSize = sizeof(Batch::Render3DMeshObject);
		const uint32_t& instaceCount = m_CurentDrawCall.m_DrawElement.m_InstancesCount;
		const uint64_t bytesSize = layouteBytesSize * instaceCount;
		UplodedeVertexBufferFromContainer(m_BatchRenderObjectVAOPtr->instanceObjectBuffer, layoutShade, flag, dataPtr, bytesSize);
	}

	void ProxyDrawCallGenarter::AddProxyDataDynamic()
	{
	    RY_CORE_ASSERT(nullptr!=m_BatchRenderObjectVAOPtr, "nullptr invalid");
		AddDataArray(0, m_BatchRenderObjectVAOPtr->renderObjectDynamicElementStruct, m_BatchRenderObjectVAOPtr->currentIndex);
		m_BatchRenderObjectVAOPtr->needUpdate = true;
		m_BatchRenderObjectVAOPtr->currentIndex++;
	}

	void ProxyDrawCallGenarter::AddProxyDataStatic()
	{
		const int& entityID = m_ProxyPtr->m_Entity;
#ifdef RY_USE_SINGLE_DATA_STRUCTS_FOR_DATA
		const glm::mat4& transfromMatrix = *m_ModelMatrixPtr;
		const glm::mat4& normaleMatrix = *m_NormaleMatrixPtr;
		if (m_RenderTragetLayoute.Empty())
		{
			Batch::Render3DMeshObject batchedRenderObjectVAO = Batch::Render3DMeshObject{
				transfromMatrix
			};
			m_BatchRenderObjectVAOPtr->AddRenderObject(batchedRenderObjectVAO);
			return;
		}
#else

		const glm::mat4& transformMatrix = m_ProxyPtr->m_Model;
		if (m_RenderTragetLayoute.Empty())
		{
			Batch::Render3DMeshObject batchedRenderObjectVAO = Batch::Render3DMeshObject{
				transformMatrix
			};
			m_BatchRenderObjectVAOPtr->AddRenderObject(batchedRenderObjectVAO);
			return;
		}
		glm::mat4 normaleMatrix = glm::inverse(glm::transpose(transformMatrix));
#endif
		Batch::Render3DMeshObject batchedRenderObjectVAO = Batch::Render3DMeshObject{
			transformMatrix, normaleMatrix,
			glm::vec4{ entityID, -10, -11, -12 }
		};
		m_BatchRenderObjectVAOPtr->AddRenderObject(batchedRenderObjectVAO);
	}

#ifdef RY_OPENGL_USE_ARRAY_BUFFER
	void ProxyDrawCallGenarter::UplodedeVertexBufferFromContainer(Ref<VertexBuffer>& vertexBuffer, const BufferLayout& layout, BufferDataUsage usage, const uint8_t* dataPtr, uint64_t bytesSize)
#else
	void ProxyDrawCallGenarter::UplodedeVertexBufferFromContainer(Shared<VertexBuffer>& vertexBuffer, const BufferLayout& layout, BufferFlagGPU flag, const uint8_t* dataPtr, uint64_t bytesSize)

#endif
	{
		RY_CORE_ASSERT(nullptr != m_CurentDrawCall.m_VAO);

		if (nullptr == vertexBuffer)
		{
#ifdef RY_OPENGL_USE_ARRAY_BUFFER
			vertexBuffer = VertexBuffer::Create(dataPtr, bytesSize, usage, layout);
#else
			vertexBuffer = VertexBuffer::Create(dataPtr, bytesSize, flag, layout);
#endif
			m_CurentDrawCall.m_VAO->AddVertexBuffer(vertexBuffer, layout);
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


	void ProxyDrawCallGenarter::UplodedeStorageBufferFromContainer(Shared<StorageBuffer>& storageBuffer, BufferFlagGPU flag, const uint8_t* dataPtr, uint64_t bytesSize)
	{
		if (nullptr == storageBuffer)
		{
			storageBuffer = StorageBuffer::Create(dataPtr, bytesSize, flag);
		}
		else
		{
			uint32_t bufferByteSize = storageBuffer->GetByteSize();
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
	void ProxyDrawCallGenarter::UplodedeUniformBufferFromContainer(Ref<UniformBuffer>& uniformBuffer, const BufferLayout& layout, BufferDataUsage usage, const uint8_t* dataPtr, uint64_t bytesSize)
#else
	void ProxyDrawCallGenarter::UplodedeUniformBufferFromContainer(Shared<UniformBuffer>& uniformBuffer, const BufferLayout& layout, BufferFlagGPU flag, const uint8_t* dataPtr, uint64_t bytesSize)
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

	void ProxyDrawCallGenarter::AddDrawListGlobleResources()
	{
		AddDrawListGlobleResourcesCameraData();
		AddDrawListGlobaleResourcesShadow();
	}

	void ProxyDrawCallGenarter::AddDrawListGlobleResourcesCameraData()
	{
		constexpr uint32_t bindSlotCameraUB = 1;
		Shared<UniformBuffer> buffer;
		if (m_RenderTragetLayoute.Empty())
		{
			buffer = Renderer::GetPackegeCameraUniformCurrent();
		}
		else
		{
			buffer = Renderer::GetPackegeCameraUniformMain();
		}
		m_CurentDrawCall.GetBindUniform().at(bindSlotCameraUB) = buffer;
	}

	void ProxyDrawCallGenarter::AddDrawListGlobaleResourcesShadow()
	{
		if (m_RenderTragetLayoute.Empty())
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

				m_CurentDrawCall.GetBindUniformAt(bindSlotShadowUB) = packegeCameraUniform;
				m_CurentDrawCall.GetBindTextureAt(bindSlotShadowUB) = depthTexture;
				foundCount++;
				
			}
		);

		if (maxCount <= foundCount)
			return;

		m_CurentDrawCall.GetBindUniformAt(bindSlotShadowUB) = Renderer::GetPackegeCameraUniformMain();
		m_CurentDrawCall.GetBindTextureAt(bindSlotDepthShadowTex) = Texture::White();

	}

	

	void ProxyDrawCallGenarter::PertepairNewDrawCall()
	{
		constexpr uint32_t bindSlotMaterielUB = 3;
		constexpr uint32_t bindTexAlbedo = 0;

		constexpr int levelLOD = 0;
		const Shared<Material>& materiel = m_ProxyPtr->GetMaterial();
		const Shared<MeshSingle>& meshSingle = m_ProxyPtr->GetMesh();

		Shared<VertexArray>& vertexArrayObject = m_BatchRenderObjectVAOPtr->vertexArray;
		const Shared<IndexBuffer>& iab = m_RenderTragetLayoute.Empty() ? meshSingle->GetDepthIndexBuffer() : meshSingle->GetShadeIndexBuffer();
		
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
			SetArrayDataBufferGPUContainerVertexTransformtion();
			m_BatchRenderObjectVAOPtr->needUpdate = true;
		}
		else if (s_UseDyamincDatatStruct && m_BatchRenderObjectVAOPtr->renderObjectDynamicElementStruct.Empty())
		{
		    SetArrayDataBufferGPUContainerVertexTransformtion();
		    m_BatchRenderObjectVAOPtr->needUpdate = true;
		}
		

		if (nullptr == m_BatchRenderObjectVAOPtr->materielUB)
		{
			m_BatchRenderObjectVAOPtr->materielUB = materiel->GetMaterielUniformBuffer();
		}
		m_CurentDrawCall.m_DrawElement.m_BaseInstance = 0;
		m_CurentDrawCall.m_DrawElement.m_BaseVertex = 0;
		m_CurentDrawCall.m_VAO = vertexArrayObject;
		m_CurentDrawCall.m_DrawElement.m_IndexCount = iab->GetCount();

		if(materiel->HasSpecForDraw(m_RenderTragetLayoute, levelLOD))
		{
			// Renderer::GetDrawContext().PushScope("Materiel", materiel->Handle);
			m_DrawSpecifcation = materiel->GetDrawSpecification(m_RenderTragetLayoute, levelLOD);
			m_CurentDrawCall.m_ShaderProgram = materiel->GetShaderForDraw(m_RenderTragetLayoute, levelLOD);

			if (!m_RenderTragetLayoute.Empty())
			{
				m_CurentDrawCall.GetBindTexture().at(bindTexAlbedo) = materiel->GetTextureForDraw(m_RenderTragetLayoute, levelLOD).front();
				m_CurentDrawCall.GetBindUniform().at(bindSlotMaterielUB) = m_BatchRenderObjectVAOPtr->materielUB;
			}
			m_CurentDrawCall.m_RenderMode = materiel->GetRenderMode(m_RenderTragetLayoute, levelLOD);

		}
		
		m_CurentDrawCall.m_DrawElement.m_InstancesCount = 0;

	}

	void ProxyDrawCallGenarter::SetProxyBufferData()
	{
		uint32_t index = 0;
		
	}

	void ProxyDrawCallGenarter::SetArrayDataFromProxy(const RenderProxyDynamicElenenttData& dynamicElementData, Memory::DynamicDataStruct& dynamicData, uint64_t elementIndex, uint32_t arrayIndex)
	{
		switch (dynamicElementData)
		{
		case RenderProxyDynamicElenenttData::None:
			break;

		case RenderProxyDynamicElenenttData::EntityID:
		{
			RY_CORE_ASSERT(nullptr != m_ProxyPtr, "not set ptr");
			const int& entityID = m_ProxyPtr->m_Entity;
			dynamicData.Set<int>(elementIndex, arrayIndex, entityID);
			break;
		}
		case RenderProxyDynamicElenenttData::TransformMatrix:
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
		case RenderProxyDynamicElenenttData::NormaleMatrix:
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
		case RenderProxyDynamicElenenttData::Empty_Int_1:
		case RenderProxyDynamicElenenttData::Empty_Uint_1:
		{
            constexpr int empty0 = -10;
			dynamicData.Set<int>(elementIndex, arrayIndex, empty0);
			break;
		}
		case RenderProxyDynamicElenenttData::Empty_Int_2:
		case RenderProxyDynamicElenenttData::Empty_Uint_2:
		{
			constexpr glm::ivec2 empty1 = { -10, -11 };
			dynamicData.Set<glm::ivec2>(elementIndex, arrayIndex, empty1);
			break;
		}
		case RenderProxyDynamicElenenttData::Empty_Int_3:
		case RenderProxyDynamicElenenttData::Empty_Uint_3:
		{
			constexpr glm::ivec3 empty2 = { -10, -11, -12 };
			dynamicData.Set<glm::ivec3>(elementIndex, arrayIndex, empty2);
			break;
		}

		case RenderProxyDynamicElenenttData::Empty_Int_4:
		case RenderProxyDynamicElenenttData::Empty_Uint_4:
		{
			constexpr glm::ivec4 empty3 = { -10, -11, -12, -13 };
			dynamicData.Set<glm::ivec4>(elementIndex, arrayIndex, empty3);
			break;
		}

		case RenderProxyDynamicElenenttData::Empty_Float_1:
		{
			constexpr float empty0 = -10.0f;
			dynamicData.Set<float>(elementIndex, arrayIndex, empty0);
			break;
		}
		case RenderProxyDynamicElenenttData::Empty_Float_2:
		{
			constexpr glm::vec2 empty1 = { -10.0f, -11.0f };
			dynamicData.Set<glm::vec2>(elementIndex, arrayIndex, empty1);
			break;
		}
		case RenderProxyDynamicElenenttData::Empty_Float_3:
		{
			constexpr glm::vec3 empty2 = { -10.0f, -11.0f, -12.0f };
			dynamicData.Set<glm::vec3>(elementIndex, arrayIndex, empty2);
			break;
		}
		case RenderProxyDynamicElenenttData::Empty_Float_4:
		{
			constexpr glm::vec4 empty3 = { -10.0f, -11.0f, -12.0f,- 13.0f };
			dynamicData.Set<glm::vec4>(elementIndex, arrayIndex, empty3);
			break;
		}

		case RenderProxyDynamicElenenttData::Texture_0_Index:
		case RenderProxyDynamicElenenttData::Texture_1_Index:
		case RenderProxyDynamicElenenttData::Texture_2_Index:
		case RenderProxyDynamicElenenttData::Texture_3_Index:
		case RenderProxyDynamicElenenttData::Texture_4_Index:
		case RenderProxyDynamicElenenttData::Texture_5_Index:
		case RenderProxyDynamicElenenttData::Texture_6_Index:
		case RenderProxyDynamicElenenttData::Texture_7_Index:
		case RenderProxyDynamicElenenttData::MaterielIndex:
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

	void ProxyDrawCallGenarter::AddDataArray(uint32_t indexVec, Memory::DynamicDataStruct& dynamicData, uint32_t curentIndex)
	{
		RY_CORE_ASSERT(nullptr != m_ProxyPtr);
		const uint64_t elementCount = dynamicData.LayoutElementCount();

		if (dynamicData.Size() <= curentIndex)
		{
			const uint64_t resizeSize = curentIndex + 1ull;
			dynamicData.Resize(resizeSize);
		}

		RY_CORE_ASSERT(curentIndex < dynamicData.Size());

		for(uint64_t i = 0ull; i < elementCount; i++)
		{
			const RenderProxyDynamicElenenttData& renderProxyDynamicTypeData = m_BatchRenderObjectVAOPtr->renderProxyDynamicDataTypeVec.at(i);
			SetArrayDataFromProxy(renderProxyDynamicTypeData, dynamicData, i, curentIndex);
		}
		
	}

	bool ProxyDrawCallGenarter::CheckMaterielConfigs(const RenderProxy& proxy)
	{
		return CheckMaterielConfigs(proxy.m_MeshBatch);
	}

	void ProxyDrawCallGenarter::BeforFirstProxy(RenderMeshBatch& meshBatch)
	{
	}

	void ProxyDrawCallGenarter::AddProxyData(RenderProxy& proxy)
	{
		SetProxyData(proxy);
		AddProxyData();
	}

	void ProxyDrawCallGenarter::AfterLastProxy()
	{
		SetubShaderDrawList();
	}

	bool ProxyDrawCallGenarter::CheckMaterielConfigs(const RenderMeshBatch& meshBatch)
	{
		constexpr int levelLOD = 0;
		const Shared<Material>& materiel = meshBatch.m_Materiel;
		const Shared<MeshSingle>& mesh = meshBatch.m_Mesh;
		DrawSpecification::BatchConfig darwSpec = materiel->GetDrawSpecification(m_RenderTragetLayoute, levelLOD);
		Batch3DKey batch3DKey = Batch3DKey(materiel, mesh, m_RenderTragetLayoute, levelLOD);
		bool result = batch3DKey == m_Batch3DKey;
		if (!result)
		{
			m_Batch3DKey = batch3DKey;
		}

		return result;
	}
}