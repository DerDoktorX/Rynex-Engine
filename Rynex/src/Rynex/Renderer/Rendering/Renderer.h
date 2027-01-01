#pragma once
#include <Rynex/Renderer/RendererAPI.h>
#include <Rynex/Renderer/Camera/CamerRenderPack.h>
#include <Rynex/Renderer/Rendering/PiplineVec.h>
#include <Rynex/Renderer/Rendering/ShaderDrawList.h>
#include <Rynex/Renderer/RenderPassCollection/RenderPassCollection.h>

#define RY_SHADOW_COUNT 1
#define RY_PILINE_STAIC_COUNT RY_SHADOW_COUNT + 1
#define RY_VIEWPORT_PASS 0
#define RY_RENERER_DESIGN_CURENT_MAIN
// #define RY_RENDERPASS_DATA_ELEMENT_ARRAY

namespace Rynex {

	class Renderer3D;

	namespace RendererGlobalResourceValues
	{
		enum
		{
			None = 0
			, FromOtherRenderTarget = BIT(0)
			, FromOtherSpecifEntity = BIT(1)

			, CameraModelMatrix = BIT(2) // model don't mean from 3D-Model, it means camer tranfomrtion matrix befor its inversed to view matrix.
			, CameraViewMatrix = BIT(3)
			, CameraProjectionMatrix = BIT(4)

			, CameraViewProjectionMatrix = BIT(6)
			, CameraPosition = BIT(7)
			, CameraDirection = BIT(8) // normalized
			, CameraScaledTranslationMatrix = BIT(9) // is am matrix that, can be used for shadow Texture mapping, it tranfomrs all values in a texture st-Coord ( most pelpule woude say uv-coord, but its whrong 0-1 is st-Coord ) space.

			, DealtTimeMilliseconds = BIT(10)
			, AlphaTimeMilliseconds = BIT(11)

			, DealtTimeSeconds = BIT(12)
			, AlphaTimeSeconds = BIT(13)


			, RenderTexture = BIT(14)

			, DynamicDataStruct = BIT(15)
		};
	};

	enum class RenderGlobalResecure
	{
		None = 0,
	};

	struct RenderSettings
	{

		int   m_SceneRenderMode = 0;
		float m_GammaCorrection = 2.2f;

		bool useSceneRenderModeInMainPass = true;
		bool m_GammaBackgroundCorrection = true;

#if 0
		bool m_DrawPipelinesFromRenderTarget = false;
		bool m_SortBeforeDrawFromRenderTarget = false;// sortBeforeDrawFromRenderTarget
		bool m_DrawPipelinesFromRenderPass = true;
		bool m_DrawShaderDrawListFromRenderTarget = false;
		bool m_DrawShaderDrawListFromRenderPass = true;
#else

	    bool m_DrawFromRenderPass = true;

	    bool m_RenderFromRenderPiplineBase = true;
	    bool m_RenderFromShaderDrawResource = true;
#endif

		bool m_DrawRenderProxy = false;// true;
		bool m_SubmitSceneEntityTo3DRender = true; // false;

	};


#ifdef RY_RENDERPASS_DATA_ELEMENT_ARRAY
	struct RenderPassPtr;

	struct RenderPassVec
	{
		Memory::StoreSubmite<std::string>			NameVec;
		Memory::StoreSubmite<glm::mat4>				ModelMatrixVec;
		Memory::StoreSubmite<CameraPackege>			CameraDataPackegeVec;
		Memory::StoreSubmite<glm::ivec4>			ImageSizeVec;
		Memory::StoreSubmite<glm::mat4>				DebugeMatrixVec;
		Memory::StoreSubmite<std::array<Plane, 6>>	BoundingArrayVec;


		Memory::StoreSubmite<Ref<RenderTarget>>		TargetVec;
		Memory::StoreSubmite<Ref<UniformBuffer>>	ViewMatrixUBVec;
		Memory::StoreSubmite<Ref<UniformBuffer>>	ProjetionMatrixUBVec;
		Memory::StoreSubmite<Ref<UniformBuffer>>	ProjetionViewMatrixUBVec;
		Memory::StoreSubmite<Ref<UniformBuffer>>	PostionUBVec;
		Memory::StoreSubmite<Ref<UniformBuffer>>	CameraDataPackBufferUBVec;
		Memory::StoreSubmite<Ref<UniformBuffer>>	ImageSizeUBVec;
		Memory::StoreSubmite<Ref<UniformBuffer>>	DirectionUBVec;

		RenderPassVec() = default;
		RenderPassVec(const RenderPassVec&) = default;

		void Incroment()
		{
			NameVec.Incroment();
			ModelMatrixVec.Incroment();
			CameraDataPackegeVec.Incroment();
			ImageSizeVec.Incroment();
			DebugeMatrixVec.Incroment();
			BoundingArrayVec.Incroment();
			TargetVec.Incroment();
			ViewMatrixUBVec.Incroment();;
			ProjetionMatrixUBVec.Incroment();;
			ProjetionViewMatrixUBVec.Incroment();;
			PostionUBVec.Incroment();
			CameraDataPackBufferUBVec.Incroment();
			ImageSizeUBVec.Incroment();
			DirectionUBVec.Incroment();
		}
		void Deincroment()
		{
			NameVec.Deincroment();
			ModelMatrixVec.Deincroment();
			CameraDataPackegeVec.Deincroment();
			ImageSizeVec.Deincroment();
			DebugeMatrixVec.Deincroment();
			BoundingArrayVec.Deincroment();
			TargetVec.Deincroment();
			ViewMatrixUBVec.Deincroment();;
			ProjetionMatrixUBVec.Deincroment();;
			ProjetionViewMatrixUBVec.Deincroment();;
			PostionUBVec.Deincroment();
			CameraDataPackBufferUBVec.Deincroment();
			ImageSizeUBVec.Deincroment();
			DirectionUBVec.Deincroment();
		}

		void Reset()
		{
			NameVec.Reset();
			ModelMatrixVec.Reset();
			CameraDataPackegeVec.Reset();
			ImageSizeVec.Reset();
			DebugeMatrixVec.Reset();
			BoundingArrayVec.Reset();
			TargetVec.Reset();
			ViewMatrixUBVec.Reset();;
			ProjetionMatrixUBVec.Reset();;
			ProjetionViewMatrixUBVec.Reset();;
			PostionUBVec.Reset();
			CameraDataPackBufferUBVec.Reset();
			ImageSizeUBVec.Reset();
			DirectionUBVec.Reset();
		}

		void Check()
		{
			NameVec.Check();
			ModelMatrixVec.Check();
			CameraDataPackegeVec.Check();
			ImageSizeVec.Check();
			DebugeMatrixVec.Check();
			BoundingArrayVec.Check();
			TargetVec.Check();
			ViewMatrixUBVec.Check();;
			ProjetionMatrixUBVec.Check();;
			ProjetionViewMatrixUBVec.Check();;
			PostionUBVec.Check();
			CameraDataPackBufferUBVec.Check();
			ImageSizeUBVec.Check();
			DirectionUBVec.Check();
		}

		void Destroy()
		{
			NameVec.Destroy();
			ModelMatrixVec.Destroy();
			CameraDataPackegeVec.Destroy();
			ImageSizeVec.Destroy();
			DebugeMatrixVec.Destroy();
			BoundingArrayVec.Destroy();
			TargetVec.Destroy();
			ViewMatrixUBVec.Destroy();
			ProjetionMatrixUBVec.Destroy();
			ProjetionViewMatrixUBVec.Destroy();
			PostionUBVec.Destroy();
			CameraDataPackBufferUBVec.Destroy();
			ImageSizeUBVec.Destroy();
			DirectionUBVec.Destroy();
		}

		RenderPassPtr GetCurent();
	};

	struct RenderPassPtr
	{
		std::string* Name = nullptr;
		glm::mat4* ModelMatrix = nullptr;
		CameraPackege* CameraDataPackege = nullptr;
		glm::ivec4* ImageSize = nullptr;
		glm::mat4* DebugeMatrix = nullptr;
		std::array<Plane, 6>* BoundingArray = nullptr;

		Ref<RenderTarget>* Target = nullptr;
		Ref<UniformBuffer>* ViewMatrixUB = nullptr;
		Ref<UniformBuffer>* ProjetionMatrixUB = nullptr;
		Ref<UniformBuffer>* ProjetionViewMatrixUB = nullptr;
		Ref<UniformBuffer>* PostionUB = nullptr;
		Ref<UniformBuffer>* CameraDataPackBufferUB = nullptr;
		Ref<UniformBuffer>* ImageSizeUB = nullptr;
		Ref<UniformBuffer>* DirectionUB = nullptr;

		RenderPass() = default;
		RenderPass(const RenderPass&) = default;

		void SetPtrFromPos(RenderPassVec& passVec)
		{
			passVec.Check();

			Name = passVec.NameVec.GetDataEndPtr();
			ModelMatrix = passVec.ModelMatrixVec.GetDataEndPtr();
			CameraDataPackege = passVec.CameraDataPackegeVec.GetDataEndPtr();
			ImageSize = passVec.ImageSizeVec.GetDataEndPtr();
			DebugeMatrix = passVec.DebugeMatrixVec.GetDataEndPtr();
			BoundingArray = passVec.BoundingArrayVec.GetDataEndPtr();
			Target = passVec.TargetVec.GetDataEndPtr();
			ViewMatrixUB = passVec.ViewMatrixUBVec.GetDataEndPtr();
			ProjetionMatrixUB = passVec.ProjetionMatrixUBVec.GetDataEndPtr();
			ProjetionViewMatrixUB = passVec.ProjetionViewMatrixUBVec.GetDataEndPtr();
			PostionUB = passVec.PostionUBVec.GetDataEndPtr();
			CameraDataPackBufferUB = passVec.CameraDataPackBufferUBVec.GetDataEndPtr();
			ImageSizeUB = passVec.ImageSizeUBVec.GetDataEndPtr();
			DirectionUB = passVec.DirectionUBVec.GetDataEndPtr();
		}
	};

	RenderPassPtr RenderPassVec::GetCurent()
	{
		RenderPassPtr renderPassPtr;
		renderPassPtr.SetPtrFromPos(*this);
		return renderPassPtr;
	}
#else
	


#endif
	struct ViewPassData
	{
		glm::mat4 m_ProjectionMatrix;
		glm::mat4 m_ViewMatrix;
		glm::mat4 m_ProjectionViewMatrix;
		glm::mat4 m_InverseProjectionViewMatrix;
		glm::vec3 m_Position;
		glm::vec4 m_BackGroundColor;
		glm::ivec4 m_ViewSpace;	// w/z = withe/heigth | x/y = offset(x/y)
		int m_Modes;
		float m_GammeCorrection = 2.2f;
		bool m_RenderEcheFrame = true;
		bool m_RenderFrame = true;

		Shared<Framebuffer> m_FrameBuffer;

		ViewPassData(const glm::mat4& projectionMatrix, const glm::mat4& viewMatrix, const glm::vec3& postion,
			const glm::vec4& backGroundColor, const glm::ivec4& viewSpace,
			int modes, float gammeCorrection, const Shared<Framebuffer>& frameBuffer,
			bool renderEcheFrame = true, bool renderFrame = true)
			: m_ProjectionMatrix(projectionMatrix)
			, m_ViewMatrix(viewMatrix)
			, m_ProjectionViewMatrix(projectionMatrix * viewMatrix)
			, m_InverseProjectionViewMatrix(glm::mat4(0.0f))
			, m_Position(postion)
			, m_BackGroundColor(backGroundColor)
			, m_ViewSpace(viewSpace)
			, m_Modes(modes)
			, m_GammeCorrection(gammeCorrection)
			, m_RenderEcheFrame(renderEcheFrame)
			, m_RenderFrame(renderFrame)
			, m_FrameBuffer(frameBuffer)
		{
			m_InverseProjectionViewMatrix = glm::inverse(m_ProjectionViewMatrix);
		}
	};


	enum class ViewPassType
	{
		None = 0,
		DepthTest,
		Shadow,
		RenderTarget,
		SelectedView,
		Costumed,
		MainView
	};



	struct StatusRender
	{
		StatusRenderPasses m_MainPass;
		std::vector<StatusRenderPasses> m_SecondaryPasses;

	};

	struct ViewPassStorage
	{
		ViewPassType m_Type;
		uint32_t m_Slot;
		CameraRenderPackages m_CameraPackege;

		ViewPassStorage()
			: m_Type(ViewPassType())
			, m_Slot(0u)
			, m_CameraPackege(CameraRenderPackages())
		{
		}

		RenderTarget& GetRenderTaget()
		{
			RenderTarget& target = m_CameraPackege.GetRenderTarget();
			return target;
		}

		Shared<UniformBuffer> GetUniformCamera()
		{
			const CameraRenderPackages::CameraPackage& packed = m_CameraPackege.GetCameraPackage();
			Shared<UniformBuffer> uniformBuffer = packed.GetBuffer();
			return uniformBuffer;
		}

		Shared<UniformBuffer> GetUniformDisplay()
		{
			const CameraRenderPackages::DisplayPackage& packed = m_CameraPackege.GetDisplayPackage();
			Shared<UniformBuffer> uniformBuffer = packed.GetBuffer();
			return uniformBuffer;
		}

		Shared<UniformBuffer> GetUniformDebug()
		{
			const CameraRenderPackages::DebugCameraPackage& packed = m_CameraPackege.GetDebugPackage();
			Shared<UniformBuffer> uniformBuffer = packed.GetBuffer();
			return uniformBuffer;
		}
	};

	using VectorViewPassStorage = std::vector<ViewPassStorage>;
	using RefVectorViewPassStorage = Shared<VectorViewPassStorage>;

	struct ElementViewPassStorage
	{
		uint32_t m_PassSlot = 0;
		RefVectorViewPassStorage m_Vec;
	};

	using MapRefVectorViewPassStorage = std::map<std::string, ElementViewPassStorage>;

	struct ObjectRenderIndex {
		uint32_t m_BatchIndex = 0xFFFFFFFFu;
		uint32_t m_PiplineIndex = 0xFFFFFFFFu;

		void Reset()
		{
			m_BatchIndex = 0xFFFFFFFFu;
			m_PiplineIndex = 0xFFFFFFFFu;
		}
	};

	struct SingleMeshRender : MeshStatic::SingleObjectMeshData
	{
		glm::mat4 m_GlobalNodeMatrix;

		std::vector<ObjectRenderIndex> m_IndexVec;
		SingleMeshRender()
			: MeshStatic::SingleObjectMeshData(nullptr, nullptr, glm::mat4(0.0f), "Default-Name", 0xFFFFFFFFu, 0xFFFFFFFFu)
			, m_GlobalNodeMatrix(glm::mat4(1.0f))
			, m_IndexVec()

		{

		}


        explicit SingleMeshRender(const MeshStatic::SingleObjectMeshData& singleObjectMeshRender)
			: MeshStatic::SingleObjectMeshData(singleObjectMeshRender)
			, m_GlobalNodeMatrix(glm::mat4(1.0f))
			, m_IndexVec()
		{
		}

		SingleMeshRender(const Shared<MeshSingle>& meshSingle, const Shared<Material>& materiel, const glm::mat4& localeMatrix)
			: MeshStatic::SingleObjectMeshData(meshSingle, materiel, localeMatrix, "Set-No-Same", 0xFFFFFFFFu, 0xFFFFFFFFu)
			, m_GlobalNodeMatrix(glm::mat4(0.0f))
			, m_IndexVec()
		{
		}

		SingleMeshRender(const SingleMeshRender&) = default;

		void SetEntityMatrix(const glm::mat4& matrix)
		{
			m_GlobalNodeMatrix = matrix * m_LocaleCildrenMatrix;
		}


		void ResetIndex()
		{
			m_IndexVec.clear();
		}
	};


	using RenderModeType = uint16_t;

	namespace RenderMode {
		enum RenderMode : uint16_t
		{
			// Empty = BIT(31),
			None = 0,
			CallFace_None = BIT(0),
			CallFace_Front = BIT(1),
			CallFace_Back = BIT(2),
			CallFace_FrontBack = BIT(3),
			WireFrame = BIT(4),
			A_Buffer = BIT(5),
			Death_Buffer = BIT(6),
			Gamma = BIT(7),
			PrimitivReset = BIT(8)
		};
		static constexpr const size_t s_Count = 10;
	}


	class RYNEX_API Renderer
	{
	public:
	    using PassIndexUnit = uint32_t;
	    enum PassIndex : PassIndexUnit
	    {
	        Main = 0u,
	    };
		static void Init();
		static void InitEditor();
		static void Shutdown();
		static void ShutdownEditor();

		static void BeginFrame();
		static void EndFrame();

		static StatusRender& GetStatus();
		static void ClearState();

        /**
         * Copy Camera fata From RenderPass to current RenderPass in Use
         * @param index RenderPass src for Camera Data
         */
        static void CopyRenderPassCameraData(PassIndexUnit index);
	    /**
         * Copy Camera data from RenderPass Src to RenderPass Dst in Use
         * @param indexSrc RenderPass src for Camera Data
         * @param indexDst RenderPass dst for Camera Data
         */
	    static void CopyRenderPassCameraData(PassIndexUnit indexSrc, PassIndexUnit indexDst);
		static void SetRenderPassName(PassIndexUnit index, const std::string& name);
		static void SetRenderPassCamera(PassIndexUnit index, const glm::mat4& model, const Camera& camera);
		static void SetRenderPassRenderTarget(PassIndexUnit index, const Shared<RenderTarget>& target);
		// imageSize [ Size(x,y) / Offset(z,w) ]
		static void SetRenderPassViewSize(PassIndexUnit index, const glm::ivec4& imageSize);

		static Shared<UniformBuffer> GetPackegeCameraUniformBuffer(PassIndexUnit index);
		static Shared<UniformBuffer> GetProjectionUniformBuffer(PassIndexUnit index);
		static Shared<UniformBuffer> GetProjectionViewUniformBuffer(PassIndexUnit index);
		static Shared<UniformBuffer> GetPositionUniformBuffer(PassIndexUnit index);
		static Shared<UniformBuffer> GetImageSizeUniformBuffer(PassIndexUnit index);
		static Shared<UniformBuffer> GetViewUniformBuffer(PassIndexUnit index);
		static const PiplineSharedBaseVec& GetRenderPipline(PassIndexUnit index);
	    static PiplineSharedBaseVec& GetRenderPiplineRef(PassIndexUnit index);
	    static void SetShaderDrawResource(PassIndexUnit index, Span<const ShaderDrawResource> shaderDrawResourceSpan);
		static Span<const ShaderDrawResource> GetShaderDrawResource(PassIndexUnit index);
		static const std::array<Plane, 6>& GetCameraFrustum(PassIndexUnit index);
		static Shared<RenderTarget> GetRenderTarget(PassIndexUnit index);
		static Shared<Framebuffer> GetFramebuffer(PassIndexUnit index);
		static const CameraPackege& GetCameraPackege(PassIndexUnit index);

		static void RenderRenderPass(PassIndexUnit index);
		static void ClearRenderPiplineBase(PassIndexUnit index);
		static bool IsInsideViewFrustum(PassIndexUnit index, const AABB& aabb, const glm::mat4& modelMatrix);


		static Renderer::PassIndexUnit GetRenderPassIndex();
		static bool IsRenderPassEmpty();
		static void SetNextRenderPass();

		static void IncrementRenderPass();


        /**
         * Set internal RenderPass @Main Index on current RenderPass Index.
         * But only if @Main indices is not already set (Assert Check).
         */
        static void MarkRenderPassAsMain();

	    /**
        * Set internal @Main RenderPassIndex on passed RenderPassIndex.
        * But only if main indices is not already set or the passed RenderPassIndex is Currently in Use or in frame defined (Assert Check).
        * @param index index off render pass that should be in current frame @Main RenderPassIndex.
        */
	    static void MarkRenderPassAsMain(PassIndexUnit index);

	    /**
         * gives a RenderPassIndex back that is invalid. For Compare Action, mark a stored index as invalid
         * @return RenderPassIndex in valid
         */
	    static Renderer::PassIndexUnit GetInvalidRenderPassIndex();

        /**
         * gives blinde the internal RenderPassMain Index back. Could be maby not jet set!
         * if you try to use this index that is not jet set.
         * Every methode that has a index input is implemented, to safe check the input index by an assert.
         * @return RenderPassMain Index
         *      can be used @false GetMainRenderPassIndex() == GetInvalidRenderPassIndex()
         *      CAN NOT be used @true GetMainRenderPassIndex() == GetInvalidRenderPassIndex()
         */
        static Renderer::PassIndexUnit GetMainRenderPassIndex();

		static bool SetRenderPassOnIndex(PassIndexUnit index);
		static void SetRenderPassName(const std::string& name);
		static void SetRenderPassCamera(const glm::mat4& model, const Camera& camera);

		static void SetRenderPassRenderTarget(const Shared<RenderTarget>& target);

		// imageSize [ Size(x,y) / Offset(z,w) ]
		static void SetRenderPassViewSize(const glm::ivec4& imageSize);

        /**
         * Reset the RenderPass List prepare for the next frame.
         */

		static Shared<UniformBuffer> GetPackegeCameraUniformBuffer();
		static Shared<UniformBuffer> GetViewUniformBuffer();
		static Shared<UniformBuffer> GetProjectionUniformBuffer();
		static Shared<UniformBuffer> GetProjectionViewUniformBuffer();
		static Shared<UniformBuffer> GetPositionUniformBuffer();
		static Shared<UniformBuffer> GetImageSizeUniformBuffer();
		static Shared<RenderTarget> GetRenderTarget();
		static Shared<Framebuffer> GetFramebuffer();
		static const PiplineSharedBaseVec& GetRenderPipline();
	    static PiplineSharedBaseVec& GetRenderPiplineRef();
	    static void SetShaderDrawResource(Span<const ShaderDrawResource> shaderDrawResourceSpan);
		static Span<const ShaderDrawResource> GetShaderDrawResource();

		static const std::array<Plane, 6>& GetCameraFrustum();
		static const CameraPackege& GetCameraPackege();
		static void ResetCurrentRenderPassPipline();

		static void RenderRenderPass();
		static void ClearRenderPiplineBase();


		static void ForEchStoredPassedRenderPass(const std::function<void(RenderPassCollectionView renderPassCollectionView)>& forEchElementFunc);
		static void ForEchStoredPassedRenderPassIndex(const std::function<void(RenderPassCollectionView renderPassCollectionView, uint32_t index)>& forEchElementFunc);
		static void PassedRenderPassToStart();

		static void RenderSubmitScene(PassIndexUnit index);

		static void OnWindowsResize(uint32_t width, uint32_t height);
		static void SetBackgroundGamma(bool mode);
		static bool GetBackgroundGamma();


		static void SetGammaValue(float gamma);
		static float GetGammaValue();

		static void SetSceneMode(int mode);
		static int GetSceneMode();

		static void SetMode(int mode);
		static int GetMode();

		static RenderSettings& GetRenderSettings();
		static bool IsSceneSubmit3DActive();
		static bool IsInit() { return s_Init; }
	    static bool IsEditorInit() { return s_EditorInit; }

		inline static RendererAPI::API GetAPI()
		{
			if (s_Init)
				return RendererAPI::GetAPI();
			return RendererAPI::API::None;
		}

	private:



		inline static void RenderingPassFromRenderPass(RenderPassCollectionScope& renderPassCollectionViewScope, StatusRenderPasses& statePass);
		inline static void RenderingPassFromRenderPass(RenderPassCollectionScope& renderPassCollectionViewScope, StatusRenderPasses& statePass, int mode);

	    inline static void RenderPiplineRenderBaseSpan(RenderPassCollectionScope& renderPassCollectionViewScope, Span<Shared<PiplineRenderBase>> piplineRenderBaseSpan);
	    inline static void RenderPiplineRenderBaseSpan(RenderPassCollectionScope& renderPassCollectionViewScope, Span<Shared<PiplineRenderBase>> piplineRenderBaseSpan, int mode);

		static void ClearRenderTargetFromRenderPass(Shared<RenderTarget>& target);

	    static void RenderShaderDrawResourceSpan(Span<ShaderDrawResource> shaderDrawResourceSpan);
	    static void RenderShaderDrawResourceSpan(Span<ShaderDrawResource> shaderDrawResourceSpan, int mode);

	    static void RenderShaderDrawResource(ShaderDrawResource& shaderDrawResourceVec);
	    static void RenderShaderDrawResource(ShaderDrawResource& shaderDrawResourceVec,  int mode);
	    static void BindShaderDrawResource(ShaderDrawResource& shaderDrawResourceVec);
		inline static bool s_Init = false;
	    inline static bool s_EditorInit = false;
	// friend -----------------------------------------------------------------------------------------------------------------
		friend Renderer3D;
	};
}
