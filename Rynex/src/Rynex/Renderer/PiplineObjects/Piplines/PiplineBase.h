#pragma once
#include <rypch.h>

#include <Rynex/Renderer/API/Buffer.h>
#include <Rynex/Renderer/API/VertexArray.h>
#include <Rynex/Renderer/Mesh/MeshSingle.h>

#define RY_ENABLE_ENUM_NAMESPACE_PIPLINE_RENDER 0

#define RY_INTERNEL_CHECK_IF_BIT_IS_SET_PRINT(bit)	RY_CORE_WARN("Flage Set: " bit)
#define RY_CHECK_IF_BIT_IS_SET_PRINT(value, bit)	if( (value & bit) != 0 ) RY_INTERNEL_CHECK_IF_BIT_IS_SET_PRINT(#bit)



namespace Rynex {

	struct ViewPassStorage;
	class Material;
	class RenderTarget;
    class RenderPassCollectionScope;


	class ElementPiplineEntityPtr
	{
	public:
		virtual ~ElementPiplineEntityPtr() {};

		virtual void SetTransform(const glm::mat4& matrix) = 0;
		virtual void SetMateriel(Shared<Material> material) = 0;

		virtual bool IsValid() const = 0;
		virtual void Clear() = 0;

	};

	using PiplineResultState = enum PiplineResultState
	{
		// Result_None is should never happen
		Result_None							= 0,
		Result_Success						= BIT(0),


		// state is set if we have not enough space for more RenderShape / Textures / Shading definition / RenderObject
		Result_NoRenderShapeSpaceLeft		= BIT(1),

		Result_NoTextureSpaceLeft			= BIT(2),
		Result_NoShadeDefinitionSpaceLeft	= BIT(3),
		Result_NoRenderObjectSpaceLeft		= BIT(4),
		Result_NoShaderSpaceLeft			= BIT(5),

		// state we dont allow Resource  RenderShape / Texture / Shade definition / RenderObject / Shader
		Result_NotAllowedRenderShape		= BIT(6),
		Result_NotAllowedTexture			= BIT(7),
		Result_NotAllowedShadeDefinition	= BIT(8),
		Result_NotAllowedRenderObject		= BIT(9),
		Result_NotAllowedShader				= BIT(10),

		Result_Error						= BIT(11),

		Result_AllNoSpaceLeft				= Result_NoTextureSpaceLeft
		    | Result_NoShadeDefinitionSpaceLeft
		    | Result_NoRenderObjectSpaceLeft
		    | Result_NoRenderShapeSpaceLeft,

		Result_AllNotAllowed				= Result_NotAllowedTexture
		    | Result_NotAllowedShadeDefinition
		    | Result_NotAllowedRenderObject
		    | Result_NotAllowedShader


	};

	using PiplineManagingState = enum PiplineManagingState
	{
		// Managing_None is disable all Manager option
		Managing_None						= 0,

		// Managing_SortRenderObjEnable enable 1 of ... set how to Sort RenderObjects bevor in draw func draw to Target, disable option to
		Managing_SortRenderObjEnable		= BIT(0),


		// sort withe the position what is in eth for- and background and sort by distance front to back / back to front
		Managing_SortRenderObjFrontToBack	= BIT(1),
		Managing_SortRenderObjBackToFront	= BIT(2),

		// sort the RenderObj that all, withe the same shadeDefinition index render in order.
		// Can used simultaneously, withe Managing_SortRenderObjTexture
		// Prioritization is based on Managing_SortRenderObjTexture
		Managing_SortRenderObjShade			= BIT(3),

		// sort the RenderObj that all, withe the same Texture render in order.
		// Can used simultaneously, withe Managing_SortRenderObjShade
		// Prioritization is based on Managing_SortRenderObjTexture
		Managing_SortRenderObjTexture		= BIT(4),

		// sort the RenderObj after the Entity Integer
		Managing_SortRenderObjEntity		= BIT(5)
	};



	class PiplineRenderBase
	{
	public:
		enum {
			// Hash_BindingPointMultiplyNumberBitMove defines the bit shift per element when combining
			// multiple pointers into a 64-bit hash. Each pointer is shifted by (index * 16) bits,
			// allowing up to 4 pointers (16*4 = 64 bits) to be uniquely combined without overlap.
			// This creates distinct hash values for different pointer combinations in the vector.
			// Note: Limited to 4 elements due to 64-bit width, but sufficient for current use case.
			Hash_BindingPointMultiplyNumberBitMove = 16

		};

	// public member methode --------------------------------------------------------------------------------------------------

		virtual ~PiplineRenderBase() {}
		virtual BufferLayout GetExpectedOutput() const = 0;
		virtual void SetExpectedOutput(const BufferLayout& input) = 0;

		// withe This Function you submit Some Resource From the RenderTarget to the Pipline,
		// like some camera: position, view direction, matrix and / or Render-Textures from the Target (depth-texture(shadow), rgb-texture(miro))
		virtual void SubmitRenderTargetResource(ViewPassStorage& viewPass) = 0;
		virtual void SubmitRenderTargetResourceReadImg(const Shared<Texture>& renderTarget) = 0;
		virtual void SubmitRenderTargetResourceReadUB(const Shared<UniformBuffer>& buffer) = 0;

		virtual void SetCameraUniformBuffer(Shared<UniformBuffer> cameraBuffer) = 0;
		virtual void SetDisplayUniformBuffer(Shared<UniformBuffer> cameraBuffer) = 0;


		virtual PiplineResultState SubmitEntityMeshObject(const SingleMeshObject& singleMesh, const Shared<Shader>& shader, const glm::mat4& model, uint32_t& storeIndex, int entityID) = 0;
		virtual void SubmitRenderObject(const glm::mat4& model, uint32_t& storeIndex, int entityID) = 0;


		// Set flags like: sorting_enable, sorting_front_to_back, sorting_back_to_front, calling_in_view for data manging
		// calling: for check before Submit in render List if it is view Space of the Camera
		// sorting: is for manuel sorting before rendering, that the closet is render first or last and the furthest the opposite, (this managing has the isue that we need to uplode alle the data)
		// notice: if you want only to change some flags get the Flags state changing it and set the new flags
		virtual void SetDataMangingFlags(PiplineManagingState flags) = 0;

		// set the draw flags
		virtual void SetRenderFlags(int flags) = 0;

		virtual PiplineManagingState GetDataMangingFlags() const = 0;
		virtual int GetRenderFlags() const = 0;

		// execute the current stored RenderObjects, withe the stored RenderFlags, withe a draw call auto clearing is a optione
		virtual void DrawNow(RenderPassCollectionScope& renderPassCollectionScope) = 0;

		// execute the current stored RenderObjects, use the passed renderFlags, withe a draw call auto clearing is a optione
		virtual void DrawNow(RenderPassCollectionScope& renderPassCollectionScope, int flags) = 0;

		// how many Render Object has this Object At this timepoint.
		virtual uint32_t GetCurrentEntityRender() const = 0;

		// how many Render Object this Object ever managed in his life time.
		virtual uint32_t GetMaxEntityRender() const = 0;

		// how many frames in one ro we didn't need to update One Entity, if there are 0 RenderObjects its Expexted to get a Higher number.
		virtual uint32_t GetFrameCountNotUpdate() const = 0;

		// how many often we tolerate that not update.
		virtual uint32_t GetMaxFrameCountNotUpdate() const = 0;

		// if we have currently no game objects Stored to render
		virtual bool Empty() const = 0;

		// this function returns: if there is Max RenderObjects Cunt and ths can't take more it returns true to store in a antoher pipline
		virtual bool IsFull()const = 0;

		// clear the list of render objects, for the next Frame, this methode is called maybe automatically
		virtual void Clear() = 0;
		virtual void ClearRenderObjects() = 0;


		virtual bool IsToLongNotUpdated() const
		{
			const uint32_t maxFrameCountNotUpdated = this->GetMaxFrameCountNotUpdate();
			const uint32_t currentFrameCountNotUpdated = this->GetFrameCountNotUpdate();
			const bool result = maxFrameCountNotUpdated < currentFrameCountNotUpdated;
			return result;
		}

		// for sorting resources for draw call execution order, 0 is not Valid value
		// if we, use no index one resource we get a combined number of the first 2, 3 binding points back
		virtual uint64_t GetShaderNumber() const = 0;
		virtual uint64_t GetVertexBufferNumber() const = 0;
		virtual uint64_t GetIndexBufferNumber() const = 0;
		virtual uint64_t GetIndirectBufferNumber() const = 0;
		virtual uint64_t GetTextureNumber() const = 0;
		virtual uint64_t GetUniformBufferNumber() const = 0;
		virtual uint64_t GetStorageBufferNumber() const = 0;

		virtual Shared<PiplineRenderBase> Copy() const = 0;

		static bool SortPiplineRenderBase(const Shared<PiplineRenderBase>& piplineRenderBaseA, const Shared<PiplineRenderBase>& piplineRenderBaseB)
		{
			RY_CORE_ASSERT(nullptr != piplineRenderBaseA && nullptr != piplineRenderBaseB);
			using SortTuple = std::tuple<uint64_t, uint64_t, uint64_t>;
			const SortTuple aTuple = std::make_tuple(
				piplineRenderBaseA->GetShaderNumber()
				, piplineRenderBaseA->GetIndexBufferNumber()
				, piplineRenderBaseA->GetTextureNumber()
			);
			const SortTuple bTuple = std::make_tuple(
				piplineRenderBaseB->GetShaderNumber()
				, piplineRenderBaseB->GetIndexBufferNumber()
				, piplineRenderBaseB->GetTextureNumber()

			);
			const bool result = aTuple < bTuple;
			return result;
		}

		// Check if vertex and index buffer are set or not and submit if necessary
		// return shows if we had updated the buffer or not
		static bool CheckVAOFromMeshSingleShade(Shared<VertexArray>& vertexObjectArray, Shared<MeshSingle>& meshSingle)
		{
			if (HasVAOFromMeshSingleSomeShadeBuffer(vertexObjectArray, meshSingle))
				return false;

			RY_DESTROY_REF(vertexObjectArray);

			const Shared<VertexBuffer>& vertexAttributeBufferPosition = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributePosition);
		    const Shared<VertexBuffer>& vertexAttributeBufferTextureCoord = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributeTextureCoord);
		    const Shared<VertexBuffer>& vertexAttributeBufferNormale = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributeNormale);
			const Shared<IndexBuffer>& iabShade = meshSingle->GetShadeIndexBuffer();

			vertexObjectArray = VertexArray::Create();
			vertexObjectArray->AddVertexBuffer(vertexAttributeBufferPosition);
		    vertexObjectArray->AddVertexBuffer(vertexAttributeBufferTextureCoord);
		    vertexObjectArray->AddVertexBuffer(vertexAttributeBufferNormale);
			vertexObjectArray->SetIndexBuffer(iabShade);
			vertexObjectArray->SetPrimitive(VertexArray::Primitive::Triangle);
			return true;
		}

		// Check if vertex and index buffer are set or not and submit if necessary
		// return shows if we had updated the buffer or not
		static bool CheckVAOFromMeshSingleDepth(Shared<VertexArray>& vertexObjectArray, Shared<MeshSingle>& meshSingle)
		{
			if (HasVAOFromMeshSingleSomeDepthBuffer(vertexObjectArray, meshSingle))
				return false;

			RY_DESTROY_REF(vertexObjectArray);
		    const Shared<VertexBuffer>& vertexAttributeBufferPosition = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributePosition);
		    const Shared<VertexBuffer>& vertexAttributeBufferTextureCoord = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributeTextureCoord);
		    const Shared<VertexBuffer>& vertexAttributeBufferNormale = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributeNormale);
			const Shared<IndexBuffer>& iabDepth = meshSingle->GetDepthIndexBuffer();



			vertexObjectArray = VertexArray::Create();
			vertexObjectArray->AddVertexBuffer(vertexAttributeBufferPosition);
		    vertexObjectArray->AddVertexBuffer(vertexAttributeBufferTextureCoord);
		    vertexObjectArray->AddVertexBuffer(vertexAttributeBufferNormale);
			vertexObjectArray->SetIndexBuffer(iabDepth);

			return true;

		}

		// Check if vertex and index buffer are set or not and submit if necessary
		// return shows if we had updated the buffer or not
		static bool CheckVAOFromMeshSingleShape(Shared<VertexArray>& vertexObjectArray, Shared<MeshSingle>& meshSingle)
		{
			return CheckVAOFromMeshSingleShade(vertexObjectArray, meshSingle);
		}


		static bool HasVAOFromMeshSingleSomeBuffer(const Shared<VertexArray>& vertexObjectArray, const Shared<MeshSingle>& meshSingle)
		{
			RY_CORE_ASSERT(nullptr != meshSingle);

			if (nullptr == vertexObjectArray)
				return false;

			const bool result = HasVAOFromMeshSingleShadeIndexBuffer(vertexObjectArray, meshSingle)
				|| HasVAOFromMeshSingleDepthIndexBuffer(vertexObjectArray, meshSingle)
				|| HasVAOFromMeshSingleVertexBuffer(vertexObjectArray, meshSingle);

			return result;
		}

		static bool HasVAOFromMeshSingleSomeShadeBuffer(const Shared<VertexArray>& vertexObjectArray, const Shared<MeshSingle>& meshSingle)
		{
			RY_CORE_ASSERT(nullptr != meshSingle);

			if (nullptr == vertexObjectArray)
				return false;

			const bool result = HasVAOFromMeshSingleShadeIndexBuffer(vertexObjectArray, meshSingle)
				|| HasVAOFromMeshSingleVertexBuffer(vertexObjectArray, meshSingle);
			return result;
		}

		static bool HasVAOFromMeshSingleSomeDepthBuffer(const Shared<VertexArray>& vertexObjectArray, const Shared<MeshSingle>& meshSingle)
		{
			RY_CORE_ASSERT(nullptr != meshSingle);

			if (nullptr == vertexObjectArray)
				return false;

			const bool result = HasVAOFromMeshSingleDepthIndexBuffer(vertexObjectArray, meshSingle)
				|| HasVAOFromMeshSingleVertexBuffer(vertexObjectArray, meshSingle);
			return result;
		}

		static bool HasVAOFromMeshSingleVertexBuffer(const Shared<VertexArray>& vertexObjectArray, const Shared<MeshSingle>& meshSingle)
		{
			RY_CORE_ASSERT(nullptr != meshSingle);
			RY_CORE_ASSERT(nullptr != vertexObjectArray);
		    const Shared<VertexBuffer>& vertexAttributeBufferPosition = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributePosition);
		    const Shared<VertexBuffer>& vertexAttributeBufferTextureCoord = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributeTextureCoord);
		    const Shared<VertexBuffer>& vertexAttributeBufferNormale = meshSingle->GetVertexAttributeBuffer(MeshSource::VertexBufferAttributeNormale);

			const std::vector<VertexArray::VertexElements>& vabVec = vertexObjectArray->GetVertexBuffers();
			for (const VertexArray::VertexElements& e : vabVec)
			{
				const Shared<VertexBuffer>& buffer = e.m_Buffer;
				if (vertexAttributeBufferPosition == buffer)
					return true;
			    if (vertexAttributeBufferTextureCoord == buffer)
			        return true;
			    if (vertexAttributeBufferNormale == buffer)
			        return true;
			}
			return false;
		}

		static bool HasVAOFromMeshSingleShadeIndexBuffer(const Shared<VertexArray>& vertexObjectArray, const Shared<MeshSingle>& meshSingle)
		{
			RY_CORE_ASSERT(nullptr != meshSingle);
			RY_CORE_ASSERT(nullptr != vertexObjectArray);

			const Shared<IndexBuffer>& iabShade = meshSingle->GetShadeIndexBuffer();
			const Shared<IndexBuffer>& iab = vertexObjectArray->GetIndexBuffer();
			return iabShade == iab;
		}

		static bool HasVAOFromMeshSingleDepthIndexBuffer(const Shared<VertexArray>& vertexObjectArray, const Shared<MeshSingle>& meshSingle)
		{
			RY_CORE_ASSERT(nullptr != meshSingle);
			RY_CORE_ASSERT(nullptr != vertexObjectArray);

			const Shared<IndexBuffer>& iabDepth = meshSingle->GetDepthIndexBuffer();
			const Shared<IndexBuffer>& iab = vertexObjectArray->GetIndexBuffer();
			return iabDepth == iab;
		}

		static void PrintPlineResult(const PiplineResultState result)
		{
		    RY_CORE_INFO("Pipline State");
			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_None);

			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_Success);

			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_NoRenderObjectSpaceLeft);
			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_NoRenderShapeSpaceLeft);
			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_NoShadeDefinitionSpaceLeft);
			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_NoShaderSpaceLeft);
			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_NoTextureSpaceLeft);

			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_NotAllowedRenderObject);
			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_NotAllowedShadeDefinition);
			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_NotAllowedShader);
			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_NotAllowedTexture);
			RY_CHECK_IF_BIT_IS_SET_PRINT(result, Result_NotAllowedRenderShape);
		}


	};


}