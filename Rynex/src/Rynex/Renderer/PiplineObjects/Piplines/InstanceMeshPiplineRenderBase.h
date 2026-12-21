#pragma once
#include <Rynex/Renderer/PiplineObjects/Piplines/PiplineBase.h>


#ifndef RY_RENDER_PIPLINES_CHACH_2
    #define RY_RENDER_PIPLINES_CHACH_1
#endif // RY_RENDER_PIPLINES_CHACH_2

#define RY_RENDER_PIPLINES_CHACH RY_RENDER_PIPLINES_CHACH_1 || RY_RENDER_PIPLINES_CHACH_2

#define RY_INSTANCE_MESH_PIPLINE_RENDERER_BASE

#define RY_INSTANCE_MESH_PIPLINE_RENDER_SHADE_TEMPLATE
#define RY_INSTANCE_MESH_PIPLINE_RENDER_DEPTH_TEMPLATE
#define RY_INSTANCE_MESH_PIPLINE_RENDER_SHAPE_TEMPLATE
namespace Rynex {

    class InstanceMeshPiplineRenderBase : public PiplineRenderBase
	{
	public:
		enum
		{
			State_MaxEntityRender = 100000,
			State_MaxNotUpdateDraws = 100,


			UniformBinding_MainCamera = 1,
		};

	// public member methode --------------------------------------------------------------------------------------------------
		InstanceMeshPiplineRenderBase();
		InstanceMeshPiplineRenderBase(const InstanceMeshPiplineRenderBase&) = default;
		virtual ~InstanceMeshPiplineRenderBase();

		virtual void SubmitRenderTargetResource(ViewPassStorage & viewPass) override = 0;
		virtual void SubmitRenderTargetResourceReadImg(const Shared<Texture>&texture) override = 0;
		virtual void SubmitRenderTargetResourceReadUB(const Shared<UniformBuffer>&buffer) override = 0;

		virtual BufferLayout GetExpectedOutput() const override;
		virtual void SetExpectedOutput(const BufferLayout& output) override;

		virtual void SetCameraUniformBuffer(Shared<UniformBuffer> cameraBuffer) override;
		virtual void SetDisplayUniformBuffer(Shared<UniformBuffer> displayBuffer) override;

		virtual void SubmitRenderObject(const glm::mat4 & model, uint32_t & storeIndex, int entityID) = 0;
		virtual PiplineResultState SubmitEntityMeshObject(const SingleMeshObject& singleMesh, const Shared<Shader>& shader
			, const glm::mat4& model, uint32_t& storeIndex, int entityID) = 0;



		virtual void SetDataMangingFlags(PiplineManagingState flags) override;
		virtual PiplineManagingState GetDataMangingFlags() const override { return m_ManagingMode; }

		virtual void SetRenderFlags(int flags) override { m_RenderMode = flags; }
		virtual int GetRenderFlags() const override { return m_RenderMode; };

		virtual void DrawNow() override;
		virtual void DrawNow(int flags) override = 0;

		virtual uint32_t GetCurrentEntityRender() const override { return m_InstanceCount; }
		virtual uint32_t GetMaxEntityRender() const override { return State_MaxEntityRender; }

		virtual uint32_t GetFrameCountNotUpdate() const override { return m_DrawsAfterLastUpdate; }
		virtual uint32_t GetMaxFrameCountNotUpdate() const override { return State_MaxNotUpdateDraws; }

		virtual bool Empty() const = 0;
		virtual bool IsFull()const override = 0;

		virtual void Clear() override;
		virtual void ClearRenderObjects() override;

		virtual uint64_t GetShaderNumber() const override { return reinterpret_cast<uint64_t>(m_Shader.get()); }
		virtual uint64_t GetVertexBufferNumber() const = 0;
		virtual uint64_t GetIndexBufferNumber() const = 0;
		virtual uint64_t GetIndirectBufferNumber() const = 0;
		virtual uint64_t GetTextureNumber() const = 0;
		virtual uint64_t GetUniformBufferNumber() const = 0;

		virtual uint64_t GetStorageBufferNumber() const = 0;
		virtual Shared<PiplineRenderBase> Copy() const = 0;

        template<typename T>
		static void CheckObject(Shared<T>& a, const Shared<T>& b, int& result, int notValidState, int noSpaceLeft = 0)
		{
			if (a != b && nullptr != a)
				result = result | noSpaceLeft;

			if (nullptr == b)
				result = result | notValidState;
		}
        // template<typename ...Args>
        // constexpr static uint64_t GetResourceNumber(const Args&... resourcePair)
        // {
        //     va_list ap;
        //     va_start(ap, resourcePair);
        //     int max = va_arg(ap, int);
        //     return 0ull;
        // }
//
        // template<typename T>
        // constexpr static uint64_t GetResourceNumber(const std::pair<const Ref<T>&, const uint64_t>& resourcePair)
        // {
        //     uint64_t number = 0ull;
        //     const Ref<T>& resource = resourcePair.first;
        //     const uint64_t bindingSlot = resourcePair.second;
        //     const uint64_t numberAlbedo = reinterpret_cast<uint64_t>(resource.get());
        //     constexpr uint64_t bitsPerBinding = PiplineRenderBase::Hash_BindingPointMultiplyNumberBitMove;
        //     number |= numberAlbedo << (bindingSlot * bitsPerBinding);
        //     return number;
        // }
	protected:


		virtual bool IsExpectedOutPut(const Shared<Shader>& shader) const;

		virtual void BeforeDrawCall() = 0;
		virtual void BindResources();
		virtual void UnbindResources();
	// protected member variables
		BufferLayout		m_OutPut;
		SingleMeshObject	m_SingleMeshObject;
		uint32_t			m_InstanceCount;
		uint32_t			m_DrawsAfterLastUpdate;


		PiplineManagingState m_ManagingMode;

		Shared<Shader>			m_Shader;
		Shared<UniformBuffer>	m_CameraBuffer;

		Shared<VertexBuffer>	m_ModelBufferVAO;
		Shared<VertexArray>	m_VertexArray;
		int					m_RenderMode;
	};

} // Rynex


