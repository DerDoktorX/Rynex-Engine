#pragma once

#include <Rynex/Core/TimeStep.h>
#include <Rynex/Asset/Base/Asset.h>
#include <Rynex/Renderer/Camera/EditorCamera.h>
#include <Rynex/Renderer/API/Framebuffer.h>
#include <Rynex/Scene/ScenePrototyps.h>
#include <Rynex/Core/LodePromis.h>


#include <Rynex/Renderer/Rendering/Renderer.h>
#include <entt/entt.hpp>
namespace Rynex {
	
#pragma region PrototypenComponents
	template<typename ...Args>
	using EnttViewComponents = entt::basic_view< enum entt::entity, entt::exclude_t<>, Args...>;

	using EnttRender2DView				= EnttViewComponents<ModelMatrixComponent, SpriteRendererComponent>;
	using EnttRenderTextView			= EnttViewComponents<ModelMatrixComponent, TextComponent>;
	using EnttRender3DDynamicModelView	= EnttViewComponents<ModelMatrixComponent, DynamicMeshComponent>;
	using EnttRender3DStaticModelView	= EnttViewComponents<ModelMatrixComponent, ModelMangerComponent>;
	using EnttRender3DSingleStaticModelView	= EnttViewComponents<ModelMatrixComponent, StaticMeshComponent>;

	using EnttFrameBufferView	= EnttViewComponents<ModelMatrixComponent, CameraComponent, FrameBufferComponent>;
	using EnttCameraView		= EnttViewComponents<ModelMatrixComponent, CameraComponent>;
	using EnttPartikelView		= EnttViewComponents<ModelMatrixComponent, ParticleComponent>;
	
	// Ligthts
	using EnttDrirektionLigthView	= EnttViewComponents<ModelMatrixComponent, DirectionLightComponent>;
	using EnttPointLigthView		= EnttViewComponents<ModelMatrixComponent, PointLightComponent>;
	using EnttSpotLigthView			= EnttViewComponents<ModelMatrixComponent, SpotLightComponent>;
	using EnttScriptView			= EnttViewComponents<ScriptComponent>;
	using EnttRenderTargetView		= EnttViewComponents<RenderTargetComponent, CameraComponent, ModelMatrixComponent>;

#pragma endregion

	struct EnttViewLights
	{
		EnttDrirektionLigthView drirektionLCV;
		EnttPointLigthView pointLCV;
		EnttSpotLigthView spotLCV;
	};

	struct EnttView3D
	{
		EnttRender3DDynamicModelView dynamicModelCV;
		EnttRender3DStaticModelView staticCV;
		EnttRender3DSingleStaticModelView singleStaticCV;
	};

	struct EnttView2D
	{
		EnttRender2DView renderer2DCV;
		EnttRenderTextView rendererTextCV;
	};
	
	class SceneRenderer;

	class RYNEX_API Scene : public Asset
	{
		
	public:
		Scene();
		~Scene();

		static Shared<Scene> Copy(Shared<Scene> other);
		static void CopyComponentToEntity(Entity dst, Entity src);
		static void SwapComponentFromEntitys(Entity a, Entity b);
		virtual AssetType GetType() const override { return AssetType::Scene; }

		Entity CreateEntity(const std::string& name = std::string(""));
		Entity CreateEntityWitheUUID(UUID uuid, const std::string& name = std::string(""), int index = -1);
		int64_t Get3DSubmitTime() const { return m_TimeElpassed3DSubmit; }
		void OnRuntimeStart();
		void OnRuntimeStop();

		void DestroyEntity(Entity entity);

		void OnUpdateEditor(TimeStep ts);
		void OnRenderEditor(const Shared<Framebuffer>& framebuffer, const Shared<EditorCamera>& editorCamera);

		void OnUpdateRuntime(TimeStep ts);
		void OnRenderRuntime(const Shared<Framebuffer>& framebuffer, int camera = 0);

		void OnUpdateSimulation(TimeStep ts);
		void OnRenderSimulation(const Shared<Framebuffer>& framebuffer, const Shared<EditorCamera>& editorCamera);

		void OnViewportResize(uint32_t withe, uint32_t heigth);
		
		void SetBackgroundColor(const glm::vec4& backGound) { m_BackGround = backGound; }
		glm::uvec2 GetViewPortSize() { return { m_ViewPortWithe , m_ViewPortHeigth }; }
		const glm::vec2& GetMousPixelPos() { return m_MausPixlePos; }

		void SetSelectedEntity(Entity entity);

		Entity GetSelectedEntity();
		Entity GetEntitiyByUUID(UUID uuid);
		Entity GetEntityByName(const std::string& tag);
		Entity GetEntityPrimaryCamera();
		

		bool IsTagInScene(const std::string& tag);
		void SetMousPixelPos(const glm::vec2& pos) { m_MausPixlePos = pos; }
		void SetHoverViewPort(bool isHovered) { m_Hovered = isHovered; }
		void SetWindowResize(bool isResized) { m_Resized = isResized; }
		bool IsViewPortHovered() const { return m_Hovered; }

		bool IsWindowResize() const { return m_Resized; }
		bool IsCameraEntityViewFustrum();

		uint32_t GetEntityCount() const { return static_cast<uint32_t>(m_Registry.size()); }

		template<typename... Components>
		auto GetAllEntitiesWith()
		{
			return this->m_Registry.view<Components...>();
		}
		
		void SetFuncSubmit3DSceneDrawListToFrame(const std::function<void()>& func);


		void OnConectToRenderer();
		void OnDisconnectToRenderer();

		static Shared<Scene> GetSharedInPlace(Scene* scenePtr);
	private:
		template<typename T>
		void OnComponentAdded(Entity entity, T& component);
		
		static void Submit2DCamerIcons(EnttCameraView& cameraView);
		static void Submit2DDrirectionLigthIcons(EnttDrirektionLigthView& drirektionLigthView);
		static void Submit2DPointLigthIcons(EnttPointLigthView& pointLigthView);
		static void Submit2DSpotLigthIcons(EnttSpotLigthView& spotLigthView);

		static void Submit2DEntitys(EnttRender2DView& view2dQuads);
		static void Submit2DTextEntitys(EnttRenderTextView& view2dText);

		static void Submit3DPointLigth(EnttPointLigthView& pointLigthView);
		static void Submit3DSpotLigth(EnttSpotLigthView& spotLigthView);
		static void Submit3DDrirectionLigth(EnttDrirektionLigthView& drirektionLigthView);

		static void SubmitLigtheViews(EnttViewLights& ligths);
		static void RenderRenderTargetView(EnttRenderTargetView& renderTargetView, EnttRender3DStaticModelView& view3dStaticMesh);
		static void SubmitRenderTargetCurrent(Camera& camera, const glm::mat4& model, RenderTargetComponent& targetC);
		static void SubmitRenderTargetMain(Camera& camera, const glm::mat4& model, RenderTargetComponent& targetC);

		void RenderNowMain();
		static void RenderNowCurrent();
		void ResetRenderTaregtMain();
		static void ResetRenderTaregtCurrent();


		static void Submit3DStaticeEntitysRenderProxy(EnttRender3DStaticModelView& view3dStaticMesh);


		static void Submit3DStaticeEntitys(EnttRender3DStaticModelView& view3dStaticMesh, int64_t* timerPtr);
		static void Submit3DStaticeEntitysMain(EnttRender3DStaticModelView& view3dStaticMesh, int64_t* timerPtr);
		static void Submit3DStaticeEntitysCurent(EnttRender3DStaticModelView& view3dStaticMesh);

		static void Submit3DSingleStaticeEntitys(EnttRender3DSingleStaticModelView& view3dSingleStaticMesh, int64_t* timerPtr);

		static void Submit3DDataStaticeEntitys(EnttRender3DStaticModelView& view3dStaticMesh, int64_t* timerPtr);
		static void Submit3DDataSingleStaticeEntitys(EnttRender3DSingleStaticModelView& view3dSingleStaticMesh, int64_t* timerPtr);

		static void Submit3DDynamicEntitys(EnttRender3DDynamicModelView& view3dDynamicMesh);


		void ClearAll();
		

		static void OnEntityModelMatrixCreate(entt::registry& registry, entt::entity entity);
		static void OnEntityModelMatrixChanged(entt::registry& registry, entt::entity entity);
		static void OnEntityModelMatrixDestroy(entt::registry& registry, entt::entity entity);

		static void OnEntityStaticMeshCreate(entt::registry& registry, entt::entity entity);
		static void OnEntityStaticMeshChanged(entt::registry& registry, entt::entity entity);
		static void OnEntityStaticMeshDestroy(entt::registry& registry, entt::entity entity);

		static void OnEntityStaticSingleMeshCreate(entt::registry& registry, entt::entity entity);
		static void OnEntityStaticSingleMeshChanged(entt::registry& registry, entt::entity entity);
		static void OnEntityStaticSingleMeshDestroy(entt::registry& registry, entt::entity entity);

	private:
		entt::registry m_Registry;

		std::vector<Shared<LodePromis<Scene>>> m_LoadingPromisVec;
		Shared<RenderTarget> m_MainTartget;

		
		glm::vec2 m_MausPixlePos = { -1.0, -1.0 };
		glm::vec4 m_BackGround = { 0.45,0.45f, 0.45f,1.0f };

		int64_t m_TimeElpassed3DSubmit;
		uint32_t m_ViewPortWithe;
		uint32_t m_ViewPortHeigth;

		int m_StepFrames;
		int m_EntityLeangth;
		int m_RedererDefaultModeFlags;

		entt::entity m_ViewPortSelected;
		



		bool m_Hovered;
		bool m_Resized;


		bool m_Running;
		bool m_Paused;
	// friend class

		friend class Entity;
		friend class SceneSerializer;
		friend class SceneHierarchyPanel;
		friend class SceneRenderer;
	    friend class SceneTierSystem;
	};


    // Default
    // template<typename T>
    // inline void Scene::OnComponentAdded(Entity entity, T& component)
    // {
    //     static_assert(false, "OnComponentAdded Default Calld. No Defntion for this T present!");
    // }

}


