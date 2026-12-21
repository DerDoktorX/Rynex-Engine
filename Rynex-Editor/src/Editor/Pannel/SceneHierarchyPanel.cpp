#include <rypch.h>
#include "SceneHierarchyPanel.h"



#include <Rynex/Scene/Components.h>

#include <Rynex/Asset/Base/AssetManager.h>
#include <Rynex/Core/Input.h>
#ifdef RY_SCRIPT_ENGINE
	#include <Rynex/Scripting/Mono/ScriptingEngine.h>
#endif

#include <Rynex/Renderer/Rendering/Renderer.h>
#include <Rynex/Renderer/Materials/Material.h>
#include <Rynex/Renderer/RenderProxy/StaticeRenderProxys.h>
#include <Editor/ImGuiObj/ImGuiVector.h>

#include <imgui.h>
#include <imgui_internal.h>



#define RY_ENABLE_UTILS_REALTION_SHIP_COMP 0
#define RY_SCENE_HIERACHY_PANNEL_DRAG_AND_DROP 0

namespace Rynex {

	namespace Utils {

		static void ConvertNummberToChar(uint32_t number, char* charBuffer, uint32_t bufferSize)
		{
			uint32_t index = 0;
			do {
				*--charBuffer = static_cast<char>('0' + number % 10);
				number /= 10;
				index++;
			} while (number != 0 && index < bufferSize);
		}






		// This Funktion Add A Butte and You Can Drag and Drop Items From your AssetManger in there, and Add A Dealte For Removing The Asset
		// The Second Arge is the not Ref<...> only ...
		// This Funktion Works only Withe UUID Assets
#if RY_SCENE_HIERACHY_PANNEL_DRAG_AND_DROP
		template<typename T>
		static bool DragDropButtenForAsset(Ref<T> *compontenItem, const char* buttenName, AssetType assetType)
		{
			bool result = false;
			ImGui::Button(buttenName, ImVec2(100.0f, 0.0f));
			if (ImGui::BeginDragDropTarget())
			{
				if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(Asset::GetAssetTypeDragAndDropName(assetType).c_str() ))
				{


#if RY_EDITOR_ASSETMANGER_THREADE
					AssetManager::GetAssetAsync<T>(*(AssetHandle*)payload->Data, compontenItem);
					result = true;
#else
					*compontenItem = AssetManager::GetAsset<T>(*(AssetHandle*)payload->Data);
#endif
				}
				ImGui::EndDragDropTarget();

			}
			if (*compontenItem != nullptr)
			{
				ImGui::SameLine();
				if (ImGui::Button("Dealte", ImVec2(100.0f, 0.0f)))
				{
					*compontenItem = nullptr;
					result = true;
				}
			}
			return result;
		}
#else

		template<typename Comp>
		static bool DragDropButtenForAssetMeshStatic(Entity entity, Shared<MeshStatic>& componentItem, const char* buttenName, AssetType assetType)
		{
			bool result = false;
			ImGui::Button(buttenName, ImVec2(100.0f, 0.0f));
			if (ImGui::BeginDragDropTarget())
			{
				if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(Asset::GetAssetTypeDragAndDropName(assetType).c_str()))
				{
					const AssetHandle* handlePtr = static_cast<const AssetHandle*>(payload->Data);
					AssetHandle handle = *handlePtr;
#if 1
					const Scene* scenePtrConst = entity.GetScenePtr();
					Scene* scenePtr = const_cast<Scene*>(scenePtrConst);

					int entityID = entity.GetEntityHandle();
					Shared<Scene> sceneRef = Scene::GetRefInPlace(scenePtr);
					std::function<void(Shared<MeshStatic>, Shared<Scene>, int)> func = Entity::OnAssetLoded<Comp, MeshStatic>;

					const Shared<LodePromisType<MeshStatic, Scene, int>> promis = CreateShared<LodePromisType<MeshStatic, Scene, int>>(sceneRef, func, entityID);
					AssetManager::GetAssetAsyncPromis<MeshStatic, Scene, int>(handle, promis);
#else
					componentItem = AssetManager::GetAsset<MeshStatic>(handle);
#endif
				}
				ImGui::EndDragDropTarget();

			}
			if (componentItem != nullptr)
			{
				ImGui::SameLine();
				if (ImGui::Button("Delete", ImVec2(100.0f, 0.0f)))
				{
					componentItem = nullptr;
					result = true;
				}
			}
			return result;
		}

		template<typename T, typename N>
		static bool DragDropButtenForAsset(Entity entity, Weak<T>& compontenItem, const char* buttenName, AssetType assetType)
		{
			bool result = false;
			ImGui::Button(buttenName, ImVec2(100.0f, 0.0f));
			if (ImGui::BeginDragDropTarget())
			{
				if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(Asset::GetAssetTypeDragAndDropName(assetType).c_str()))
				{
					const AssetHandle* handlePtr = static_cast<const AssetHandle*>(payload->Data);
					AssetHandle handle = *handlePtr;

					{
						const Shared<Project> project = Project::GetActive();
						const Shared<EditorAssetManagerThread> assetManger = project->GetEditorAssetManger();
						if (!assetManger->IsAssetHandleValid(handle))
						{
							RY_CORE_ERROR("Handle {} is not in AssetManger", handle);
						}
					}
					const Scene* scenePtrConst = entity.GetScenePtr();
					Scene* scenePtr = const_cast<Scene*>(scenePtrConst);

					int entityID = entity.GetEntityHandle();
					Shared<Scene> sceneRef = Scene::GetRefInPlace(scenePtr);
					std::function<void(Shared<T>, Shared<Scene>, int)> func = Entity::OnAssetLoded<N, T>;

					Shared<LodePromisType<T, Scene, int>> promis = CreateShared<LodePromisType<T, Scene, int>>(sceneRef, func, entityID);
					AssetManager::GetAssetAsyncPromis<T, Scene, int>(handle, promis);
				}
				ImGui::EndDragDropTarget();

			}

			if (Shared<T> refComponentItem = compontenItem.lock())
			{
				ImGui::SameLine();
				if (ImGui::Button("Delete", ImVec2(100.0f, 0.0f)))
				{
					refComponentItem = nullptr;
					compontenItem.reset();
					result = true;
				}
			}
			return result;
		}

#endif
#if RY_SCENE_HIERACHY_PANNEL_DRAG_AND_DROP
		template<typename T>
		static bool DragDropButtenForAsset(Weak<T>* compontenItem, const char* buttenName, AssetType assetType)
		{
			bool result = false;
			ImGui::Button(buttenName, ImVec2(100.0f, 0.0f));
			if (ImGui::BeginDragDropTarget())
			{
				if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(Asset::GetAssetTypeDragAndDropName(assetType).c_str()))
				{
#if RY_EDITOR_ASSETMANGER_THREADE
					AssetManager::GetAssetAsync<T>(*(AssetHandle*)payload->Data, compontenItem);
#else
					* compontenItem = AssetManager::GetAsset<T>(*(AssetHandle*)payload->Data);
#endif
					result = true;
				}
				ImGui::EndDragDropTarget();

			}


			if (compontenItem != nullptr)
			{
				Ref<T> item = compontenItem->lock();
				if(item != nullptr)
				{
					ImGui::SameLine();
					if (ImGui::Button("Dealte", ImVec2(100.0f, 0.0f)))
					{
						item = nullptr;
						compontenItem->reset();
						result = true;
					}
				}
			}
			return result;

		}

		static bool DargDropTextureButten(Ref<Texture>* compontenItem)
		{
			DragDropButtenForAsset<Texture>(compontenItem, "Texture", AssetType::Texture2D);
		}


		static bool DargDropTextureButten(Weak<Texture>* compontenItem)
		{
			return DragDropButtenForAsset<Texture>(compontenItem, "Texture", AssetType::Texture2D);
		}

		static void DargDropShaderButten(Ref<Shader>* compontenItem)
		{
			DragDropButtenForAsset<Shader>(compontenItem, "Shader", AssetType::Shader);
		}


		static void DargDropShaderButten(Ref<MeshStatic>* compontenItem)
		{

			Ref<MeshSource>* meshSource = nullptr;
			DragDropButtenForAsset<MeshSource>(meshSource, "MeshStatic", AssetType::MeshSource);


			if (nullptr == compontenItem)
			{

			}
		}
#else
		template<typename Comp>
		static bool DargDropTextureButten(Entity e, Weak<Texture>& tex)
		{
			return DragDropButtenForAsset<Texture, Comp>(e, tex, "Texture", AssetType::Texture2D);
		}
#endif
		static void DargDropFontButten(TextComponent& text)
		{
			bool pressed = ImGui::Button("Font", ImVec2(100.0f, 0.0f));


			if (ImGui::BeginDragDropTarget())
			{

				if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(Asset::GetAssetTypeDragAndDropName(AssetType::TextFont).c_str()))
				{
					// TODO: make Import Class
					const Shared<Project> project = Project::GetActive();
#if RY_EDITOR_ASSETMANGER_THREADE
					const Shared<EditorAssetManagerThread> editorAssetManager = project->GetEditorAssetManger();
				    const AssetHandle* assetHandlePtr = static_cast<AssetHandle*>(payload->Data);
				    const AssetHandle assetHandle = *assetHandlePtr;
					const AssetMetadata metadata = editorAssetManager->GetMetadata(assetHandle);
#else
					Shared<EditorAssetManager> editorAssetManager = project->GetEditorAssetManger();
					const AssetMetadata& metadata = editorAssetManager->GetMetadataConst(*(AssetHandle*)payload->Data);
#endif

					text.m_FontAsset = CreateShared<Font>(metadata.m_FilePath);

				}
				ImGui::EndDragDropTarget();

			}
			else if(pressed)
			{
				text.m_FontAsset = Font::GetDefault();
			}

			if (text.m_FontAsset != nullptr)
			{
				ImGui::SameLine();
				if (ImGui::Button("Delete", ImVec2(100.0f, 0.0f)))
				{
					text.m_FontAsset = nullptr;
				}

			}
		}

		template<typename Comp>
		static bool DargDropMeshStaticButten(Entity e, Shared<MeshStatic>& meshStatic)
		{
			return DragDropButtenForAssetMeshStatic<Comp>(e, meshStatic, "Mesh-Static", AssetType::MeshStatic);
		}

		template<typename T, typename UIFunction>
		static void DrawComponent(const std::string& name, Entity entity, UIFunction uiFunction)
		{
            constexpr ImGuiTreeNodeFlags treeNodeFlags = ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_AllowItemOverlap;
			if (entity.HasComponent<T>())
			{

				T& component = entity.GetComponent<T>();
				ImVec2 contenRegionAvablie = ImGui::GetContentRegionAvail();

				ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2{ 4, 4 });
				float linHeight = GImGui->Font->FontSize + GImGui->Style.FramePadding.y * 2.0f;
				ImGui::Separator();
				const void* ptr = reinterpret_cast<void*>(typeid(T).hash_code());
				bool open = ImGui::TreeNodeEx(ptr, treeNodeFlags, name.c_str());
				ImGui::PopStyleVar();

				ImGui::SameLine(contenRegionAvablie.x - linHeight * 0.5f);

				if (ImGui::Button("+", ImVec2{ linHeight, linHeight }))
					ImGui::OpenPopup("ComponentSettings");

				bool removeComponent = false;
				if (ImGui::BeginPopup("ComponentSettings"))
				{
					if (ImGui::MenuItem("Remove component"))
						removeComponent = true;

					ImGui::EndPopup();
				}

				if (open)
				{

					ImGui::PushItemWidth((contenRegionAvablie.x / 3.0f) * 2.0f);
					const std::string_view typeNameStrView = typeid(T).name();
					const std::string idName = "##" + std::string(typeNameStrView.data(), typeNameStrView.size());
					ImGui::PushID(idName.c_str());
					uiFunction(entity, component);
					ImGui::PopID();

					ImGui::PushItemWidth(-1);
					ImGui::TreePop();
				}

				if (removeComponent)
					entity.RemoveComponent<T>();
			}
		}

	}

	SceneHierarchyPanel::SceneHierarchyPanel(const Shared<Scene>& context)
	{
		SetContext(context);
	}

	void SceneHierarchyPanel::OnDetache()
	{
		m_Context.reset();
		m_Context = nullptr;
	}

	void SceneHierarchyPanel::SetContext(const Shared<Scene>& context)
	{
		if(m_Context != nullptr)
		{
			TestSubmitStaticProxyLocal();

			m_Context->OnDisconnectToRenderer();
			m_SceneList.clear();
		}

		RY_CORE_ASSERT(nullptr != context, "nullptr was set!");
		m_Context = context;
		m_Context->OnConectToRenderer();
		TestSubmitStaticProxyLocal();
		m_SelectionContext = {};
		m_Context->m_Registry.each([this](entt::entity e) -> void {
			Entity entity = Entity(e, m_Context.get());
			m_SceneList.emplace_back(entity);
		});
	}

	uint32_t SceneHierarchyPanel::DrawEntityNode(Entity entity, uint32_t hirachIndex, bool normale)
	{
		std::string& tag = entity.GetComponent<TagComponent>().m_Tag;
		UUID& id = entity.GetComponent<IDComponent>().m_ID;

		ImGuiTreeNodeFlags flags = ((m_SelectionContext == entity) ? ImGuiTreeNodeFlags_Selected : 0);
		flags |= ImGuiTreeNodeFlags_OpenOnArrow;
		flags |= ImGuiTreeNodeFlags_SpanAvailWidth;

		// flags |= ImGuiTreeNodeFlags_Framed;
		RelationshipUUIDComponent& realtionship = entity.GetComponent<RelationshipUUIDComponent>();
		bool parent = !realtionship.m_Childrens.empty(),
			cildern = UUID::Zero() != realtionship.m_Parent;

		if (cildern && normale)
			return hirachIndex;

		if (!entity.IsVisbble())
			return hirachIndex;

		hirachIndex++;
		if (!parent)
			flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;


		const std::string idName = (tag + std::to_string(id.GetHash()));

		ImGui::PushID(idName.c_str());


		bool opende = ImGui::TreeNodeEx(&id, flags, tag.c_str());


		ImGuiDragDropFlags flagsDragDrop = ImGuiDragDropFlags_None;

		if (ImGui::BeginDragDropSource(flagsDragDrop))
		{
			uint32_t index = entity.GetEntityIndexHandle();
			ImGui::SetDragDropPayload(s_SceneHierachieDragAndDropRelationShipMoveChar, &index, sizeof(uint32_t));

			ImGui::Text("Drag/and drop Entity: %s", tag.c_str());


			ImGui::EndDragDropSource();
		}

		if (ImGui::BeginDragDropTarget())
		{
			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(s_SceneHierachieDragAndDropRelationShipMoveChar, flagsDragDrop))
			{
				RY_CORE_ASSERT(payload->DataSize == sizeof(uint32_t), "not Expected Size!");
				const uint32_t* moveEntityIndexHandleToRealtionShipPtr = reinterpret_cast<const uint32_t*>(payload->Data);
				uint32_t moveEntityIndexHandleToRealtionShip = *moveEntityIndexHandleToRealtionShipPtr;
				entt::id_type entityType = static_cast<entt::id_type>(moveEntityIndexHandleToRealtionShip);
				entt::entity entityEntt = static_cast<entt::entity>(entityType);
				Entity moveEntityToRealtionShip = Entity(entityEntt, m_Context.get());
				if(moveEntityToRealtionShip.GetEntityIndexHandle() != entity.GetEntityIndexHandle())
				{
					std::function<void()> func = nullptr;
					if (entity.IsVaild())
					{
						func = [entity, moveEntityToRealtionShip]() {
							Entity toParent = entity;
							if (moveEntityToRealtionShip.IsNotVaild())
								return;
							if (toParent.IsNotVaild())
								return;
							Entity parentMoveEntity = moveEntityToRealtionShip.GetParentEntity();
							if (parentMoveEntity.IsVaild())
								parentMoveEntity.RemoveFromChildrens(moveEntityToRealtionShip);

							toParent.AddToChildrens(moveEntityToRealtionShip);
							};
					}
					else
					{
						func = [moveEntityToRealtionShip]() {

							if (moveEntityToRealtionShip.IsNotVaild())
								return;
							Entity parentMoveEntity = moveEntityToRealtionShip.GetParentEntity();
							if (parentMoveEntity.IsVaild())
								parentMoveEntity.RemoveFromChildrens(moveEntityToRealtionShip);
							};

					}
					m_ExecuteFunc.emplace_back(func);
				}




			}
			ImGui::EndDragDropTarget();
		}


		if (ImGui::IsItemClicked() && Entity() != Input::IsKeyPressed(Key::LeftShift) && m_SelectionContext)
		{
			m_SelectionContextEndeMarker = entity;
		}
		else if (ImGui::IsItemClicked())
		{
			m_SelectionContext = entity;
			m_SelectionContextEndeMarker = Entity();
		}


		if (ImGui::BeginPopupContextItem(idName.c_str()))
		{
			if (ImGui::MenuItem("Create Empty Entity"))
			{
				m_ExecuteFunc.emplace_back([entity, this]()
					{
						CreateEntity("Empty Entity");
					});
			}

			if (ImGui::MenuItem("Add Child Entity"))
			{
				m_ExecuteFunc.emplace_back([entity, this]()
					{
						AddChildEntity(entity);
					});
			}

			if (ImGui::MenuItem("Create Copy"))
			{
				m_ExecuteFunc.emplace_back([entity, this]()
					{
						CopyEntity(entity);
					});
			}

			if (ImGui::MenuItem("Delete Entity"))
			{
				m_ExecuteFunc.emplace_back([entity, this]()
				{
					RemoveEntity(entity);
				});
			}

			if (ImGui::MenuItem("Delete Entity + Children"))
			{
				m_ExecuteFunc.emplace_back([entity, this]() -> void
				{
					RemoveChildEntity(entity);
				});
			}

			ImGui::EndPopup();
		}
		else if (m_SelectionContext == entity)
		{
			if (Input::IsKeyPressed(Key::LeftShift) && Input::IsKeyPressed(Key::Delete))
			{
				m_ExecuteFunc.emplace_back([this]() -> void
					{
						RemoveChildEntity(m_SelectionContext);
					});
			}
			else if (Input::IsKeyPressed(Key::Delete))
			{
				m_ExecuteFunc.emplace_back([this]() -> void
					{
						RemoveEntity(m_SelectionContext);
					});
			}
		}

		if (opende)
		{

			if (parent)
			{
				const std::vector<UUID>& childrens = entity.GetChildrens();
				const uint32_t size = childrens.size();
				RY_CORE_ASSERT(size != 0);
				for (const UUID childID : childrens)
				{
					RY_CORE_ASSERT(size == childrens.size());
					const Entity entityChild = m_Context->GetEntitiyByUUID(childID);
					hirachIndex = DrawEntityNode(entityChild, hirachIndex, false);
				}
				ImGui::TreePop();
			}

		}

		static bool lastTimeHelped = false;
		if (ImGui::IsDragDropActive() && (!ImGui::IsDragDropPayloadBeingAccepted() || lastTimeHelped))
		{
			lastTimeHelped = true;
			constexpr float offsetValue = 8.0f;
			const ImGuiWindow* window = ImGui::GetCurrentWindow();
			const float contentPosY = window->DC.CursorPos.y;
			const float mousePosY = ImGui::GetMousePos().y;
			if(contentPosY - offsetValue < mousePosY && contentPosY + offsetValue > mousePosY)
			{
				ImVec2 region = ImGui::GetContentRegionAvail();
				region.y = 3.0f;
				ImGui::InvisibleButton("global_drop_zone", region);

				if (ImGui::BeginDragDropTarget())
				{
					if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(s_SceneHierachieDragAndDropRelationShipMoveChar))
					{
						RY_CORE_ASSERT(payload->DataSize == sizeof(uint32_t), "not Expected Size!");
						const uint32_t* moveEntityIndexHandleToRealtionShipPtr = static_cast<const uint32_t*>(payload->Data);
						uint32_t moveEntityIndexHandleToRealtionShip = *moveEntityIndexHandleToRealtionShipPtr;
						entt::id_type entityType = static_cast<entt::id_type>(moveEntityIndexHandleToRealtionShip);
						entt::entity entityEntt = static_cast<entt::entity>(entityType);
						Entity moveEntityToRealtionShip = Entity(entityEntt, m_Context.get());
						std::function<void()> func = [moveEntityToRealtionShip]() {
							if (moveEntityToRealtionShip.IsNotVaild())
								return;
							Entity parentMoveEntity = moveEntityToRealtionShip.GetParentEntity();
							if (parentMoveEntity.IsVaild())
								parentMoveEntity.RemoveFromChildrens(moveEntityToRealtionShip);
							};
						m_ExecuteFunc.emplace_back(func);

					}

					ImGui::EndDragDropTarget();
				}
			}
		}
		else
		{
			lastTimeHelped = false;
		}

		ImGui::PopID();


		return hirachIndex;
	}

	void SceneHierarchyPanel::DrawComponents(Entity entity)
	{


		ImGui::Checkbox("Enable Materiel Mesh Config", &m_MeshConfig);
		// TagComponent
		if (entity.HasComponent<TagComponent>())
		{
			std::string& tag = entity.GetComponent<TagComponent>().m_Tag;

			char buffer[256];
			memset(buffer, 0, sizeof(buffer));
			strcpy_s(buffer, sizeof(buffer), tag.c_str());
			if (ImGui::InputText("##Tag", buffer, sizeof(buffer)))
			{
				tag = std::string(buffer);
			}
		}

		ImGui::SameLine();
		ImGui::PushItemWidth(-1);

		if (ImGui::Button("Add Component"))
			ImGui::OpenPopup("AddComponent");

		if (ImGui::BeginPopup("AddComponent"))
		{
			DisplayAddComponentEntry<ScriptComponent>("Script");
			DisplayAddComponentEntry<CameraComponent>("Camera");

			if(!m_SelectionContext.HasComponent<MaterialComponent>() && !m_SelectionContext.HasComponent<GeometryComponent>())
				DisplayAddComponentEntry<SpriteRendererComponent>("Sprite");

			if (!m_SelectionContext.HasComponent<SpriteRendererComponent>())
			{
				DisplayAddComponentEntry<MaterialComponent>("Material");

			}

			DisplayAddComponentEntry<FrameBufferComponent>("FrameBuffer");



			if (!m_SelectionContext.HasComponent<PointLightComponent>() &&
				!m_SelectionContext.HasComponent<SpotLightComponent>())
			{
				DisplayAddComponentEntry<DirectionLightComponent>("Directional-Light");
			}

			if (!m_SelectionContext.HasComponent<DirectionLightComponent>() &&
				!m_SelectionContext.HasComponent<SpotLightComponent>())
				DisplayAddComponentEntry<PointLightComponent>("Point-Light");

			if (!m_SelectionContext.HasComponent<PointLightComponent>() &&
				!m_SelectionContext.HasComponent<DirectionLightComponent>())
				DisplayAddComponentEntry<SpotLightComponent>("Spot-Light");

			DisplayAddComponentEntry<TextComponent>("Text");
			DisplayAddComponentEntry<ViewMatrixComponent>("View");

			DisplayAddComponentEntry<ModelMangerComponent>("Static-Mesh");
			DisplayAddComponentEntry<StaticMeshComponent>("Static-Single-Mesh");
			DisplayAddComponentEntry<RenderTargetComponent>("RenderTarget");

			ImGui::EndPopup();
		}

		Utils::DrawComponent<TransformComponent>("Transform", entity, &SceneHierarchyPanel::ComponentTransformGUI);
		Utils::DrawComponent<ModelMatrixComponent>("Matrix", entity, &SceneHierarchyPanel::ComponentModelMatrixGUI);
		Utils::DrawComponent<CameraComponent>("Camera", entity, &SceneHierarchyPanel::ComponentCameraGUI);
		Utils::DrawComponent<SpriteRendererComponent>("Sprite Renderer", entity, &SceneHierarchyPanel::ComponentSpriteRendererGUI);
		Utils::DrawComponent<ScriptComponent>("Script", entity, &SceneHierarchyPanel::ComponentScriptGUI);
		Utils::DrawComponent<FrameBufferComponent>("FrameBuffer", entity, &SceneHierarchyPanel::ComponentFrameBufferGUI);
		Utils::DrawComponent<DirectionLightComponent>("Directional-Light", entity, &SceneHierarchyPanel::ComponentDirectionLightGUI);
		Utils::DrawComponent<PointLightComponent>("Point-Light", entity, &SceneHierarchyPanel::ComponentPointLightGUI);
		Utils::DrawComponent<SpotLightComponent>("Spot-Light", entity, &SceneHierarchyPanel::ComponentSpotLightGUI);
		Utils::DrawComponent<TextComponent>("Text", entity, &SceneHierarchyPanel::ComponentTextGUI);
		Utils::DrawComponent<ViewMatrixComponent>("View Matrix", entity, &SceneHierarchyPanel::ComponentViewMatrixGUI);
		Utils::DrawComponent<ModelMangerComponent>("Static-Mesh", entity, &SceneHierarchyPanel::ComponentStaticMeshGUI);
		Utils::DrawComponent<StaticMeshComponent>("Static-Single-Mesh", entity, &SceneHierarchyPanel::ComponentStaticSingleMeshGUI);
		Utils::DrawComponent<DynamicMeshComponent>("Dynamic-Mesh", entity, &SceneHierarchyPanel::ComponentDynamicMeshGUI);
		Utils::DrawComponent<RenderTargetComponent>("RenderTarget", entity, &SceneHierarchyPanel::ComponentRenderTargetGUI);

	}

	void SceneHierarchyPanel::OpenSceneHierarchy()
	{
		m_WindowSceneHierachyOpen = true;
	}

	void SceneHierarchyPanel::OpenProperties()
	{
		m_WindowPropertiesOpen = true;
	}

	void SceneHierarchyPanel::OnImGuiRender()
	{
		if (m_SelectionContext.GetScenePtr() != m_Context.get())
			m_SelectionContext = {};


		if(m_WindowSceneHierachyOpen)
		{
			ImGui::Begin("Scene Hierarchy", &m_WindowSceneHierachyOpen);

			// loop thorw all Entity
			uint32_t hirachyIndex = 0;
#if 1



			m_Context->m_Registry.each([&](entt::entity entityID)
			{
				Entity entity{ entityID, m_Context.get() };
				hirachyIndex = DrawEntityNode(entity, hirachyIndex);
			});

#else
			for (Entity entity : m_SceneList)
			{
				hirachyIndex = DrawEntityNode(entity, hirachyIndex);
			}
#endif

			ExecuteDeleting();


			if (ImGui::IsMouseDown(0) && ImGui::IsWindowHovered())
				m_SelectionContext = Entity();

			if (ImGui::BeginPopupContextWindow(0, ImGuiPopupFlags_NoOpenOverItems | ImGuiPopupFlags_MouseButtonRight))
			{
				if (ImGui::MenuItem("Create Empty Entity"))
				{
					CreateEntity("Empty Entity");
				}
				ImGui::EndPopup();
			}



			ImGui::End();
		}

		if (m_WindowPropertiesOpen)
		{
			ImGui::Begin("Properties", &m_WindowPropertiesOpen);
			DrawProperties();
			ImGui::End();
		}
	}

	void SceneHierarchyPanel::CreateEntity(const std::string& name, uint32_t entityNumber)
	{

		m_Context->CreateEntity("Empty Entity");

	}

	void SceneHierarchyPanel::ExecuteDeleteEntity(Entity entity, bool childeren)
	{
		m_EntityDelete.emplace_back(entity, childeren);
	}

	void SceneHierarchyPanel::ExecuteDeleting()
	{
		for (EntityFunc& func : m_ExecuteFunc)
		{
			func();
		}
		m_ExecuteFunc.clear();


		m_EntityDelete.clear();
		if (!m_SelectionContext)
			m_SelectionContext = {};
	}

	void SceneHierarchyPanel::TestSubmitStaticProxyLocal()
	{
		return;

		EnttRender3DStaticModelView view3dStaticMesh = m_Context->m_Registry.view<ModelMatrixComponent, ModelMangerComponent>();
		StaticeRenderProxys staticRenderProxySystem;
		int countStoppAdd = 0;
		int* countStoppAddPtr = &countStoppAdd;
		view3dStaticMesh.each([&staticRenderProxySystem, countStoppAddPtr](entt::entity e, ModelMatrixComponent& transformC, ModelMangerComponent& meshCompC) -> void
			{

				if (nullptr == meshCompC.m_MeshStatic || 2 < (*countStoppAddPtr) )
					return;

				uint32_t uEnitityID = entt::to_integral(e);
				int32_t enitityID = static_cast<int32_t>(uEnitityID);
				const std::vector<MeshStatic::SingleObjectMeshData>& singleObjectMeshDataVec = meshCompC.m_MeshStatic->GetSingleObjectMesDataVec();
				uint32_t subMesh = 0;
				for (const MeshStatic::SingleObjectMeshData& singleMeshData : singleObjectMeshDataVec)
				{
					glm::mat4 model = transformC.m_Global * singleMeshData.m_LocaleCildrenMatrix;
					const Shared<MeshSingle>& meshSingle = singleMeshData.m_MeshSingle;
					const Shared<Material>& materiel = singleMeshData.m_Material;
					staticRenderProxySystem.Add(enitityID, subMesh, meshSingle, materiel, model);
					subMesh++;

				}
				(*countStoppAddPtr)++;

			});
		staticRenderProxySystem.RenderProxysMainGenarte();
		staticRenderProxySystem.RenderProxysMainSubmiteDrawList();
		countStoppAdd = 0;
		view3dStaticMesh.each([&staticRenderProxySystem, countStoppAddPtr](entt::entity e, ModelMatrixComponent& transformC, ModelMangerComponent& meshCompC) -> void
			{

				if (nullptr == meshCompC.m_MeshStatic || 2 >= (*countStoppAddPtr))
				{
					(*countStoppAddPtr)++;
					return;
				}

				uint32_t uEnitityID = entt::to_integral(e);
				int32_t enitityID = static_cast<int32_t>(uEnitityID);
				const std::vector<MeshStatic::SingleObjectMeshData>& singleObjectMeshDataVec = meshCompC.m_MeshStatic->GetSingleObjectMesDataVec();
				uint32_t subMesh = 0;
				for (const MeshStatic::SingleObjectMeshData& singleMeshData : singleObjectMeshDataVec)
				{
					glm::mat4 model = transformC.m_Global * singleMeshData.m_LocaleCildrenMatrix;
					const Shared<MeshSingle>& meshSingle = singleMeshData.m_MeshSingle;
					const Shared<Material>& materiel = singleMeshData.m_Material;
					staticRenderProxySystem.Add(enitityID, subMesh, meshSingle, materiel, model);
					subMesh++;

				}

			});
		staticRenderProxySystem.RenderProxysMainGenarte();
		staticRenderProxySystem.RenderProxysMainSubmiteDrawList();

		view3dStaticMesh.each([&staticRenderProxySystem](entt::entity e, ModelMatrixComponent& transformC, ModelMangerComponent& meshCompC) -> void
			{
				if (nullptr == meshCompC.m_MeshStatic)
					return;

				uint32_t uEnitityID = entt::to_integral(e);
				int32_t enitityID = static_cast<int32_t>(uEnitityID);
				const std::vector<MeshStatic::SingleObjectMeshData>& singleObjectMeshDataVec = meshCompC.m_MeshStatic->GetSingleObjectMesDataVec();
				uint32_t subMesh = 0;
				for (const MeshStatic::SingleObjectMeshData& singleMeshData : singleObjectMeshDataVec)
				{
					glm::mat4 model = transformC.m_Global * singleMeshData.m_LocaleCildrenMatrix;
					staticRenderProxySystem.UpdateTransform(enitityID, subMesh, model);
					subMesh++;
				}

			});
		staticRenderProxySystem.RenderProxysMainGenarte();
		staticRenderProxySystem.RenderProxysMainSubmiteDrawList();

		view3dStaticMesh.each([&staticRenderProxySystem](entt::entity e, ModelMatrixComponent& transformC, ModelMangerComponent& meshCompC) -> void
			{
				if (nullptr == meshCompC.m_MeshStatic)
					return;

				uint32_t uEnitityID = entt::to_integral(e);
				int32_t enitityID = static_cast<int32_t>(uEnitityID);
				staticRenderProxySystem.Remove(enitityID);
			});

		view3dStaticMesh.each([&staticRenderProxySystem](entt::entity e, ModelMatrixComponent& transformC, ModelMangerComponent& meshCompC) -> void
			{
				if (nullptr == meshCompC.m_MeshStatic)
					return;

				uint32_t uEnitityID = entt::to_integral(e);
				int32_t enitityID = static_cast<int32_t>(uEnitityID);
				const std::vector<MeshStatic::SingleObjectMeshData>& singleObjectMeshDataVec = meshCompC.m_MeshStatic->GetSingleObjectMesDataVec();
				uint32_t subMesh =0;
				for (const MeshStatic::SingleObjectMeshData& singleMeshData : singleObjectMeshDataVec)
				{
					glm::mat4 model = transformC.m_Global * singleMeshData.m_LocaleCildrenMatrix;
					const Shared<MeshSingle>& meshSingle = singleMeshData.m_MeshSingle;
					const Shared<Material>& materiel = singleMeshData.m_Material;
					staticRenderProxySystem.Add(enitityID, subMesh, meshSingle, materiel, model);
					subMesh++;

				}

			});
		staticRenderProxySystem.RenderProxysMainGenarte();
		staticRenderProxySystem.RenderProxysMainSubmiteDrawList();
		view3dStaticMesh.each([&staticRenderProxySystem](entt::entity e, ModelMatrixComponent& transformC, ModelMangerComponent& meshCompC) -> void
			{


				uint32_t uEnitityID = entt::to_integral(e);
				int32_t enitityID = static_cast<int32_t>(uEnitityID);

				staticRenderProxySystem.Remove(enitityID);

			}
		);
		staticRenderProxySystem.RenderProxysMainGenarte();
		staticRenderProxySystem.RenderProxysMainSubmiteDrawList();

		view3dStaticMesh.each([&staticRenderProxySystem](entt::entity e, ModelMatrixComponent& transformC, ModelMangerComponent& meshCompC) -> void
			{
				if (nullptr == meshCompC.m_MeshStatic)
					return;

				uint32_t uEnitityID = entt::to_integral(e);
				int32_t enitityID = static_cast<int32_t>(uEnitityID);
				const std::vector<MeshStatic::SingleObjectMeshData>& singleObjectMeshDataVec = meshCompC.m_MeshStatic->GetSingleObjectMesDataVec();
				uint32_t subMesh = 0;
				for (const MeshStatic::SingleObjectMeshData& singleMeshData : singleObjectMeshDataVec)
				{
					glm::mat4 model = transformC.m_Global * singleMeshData.m_LocaleCildrenMatrix;
					const Shared<MeshSingle>& meshSingle = singleMeshData.m_MeshSingle;
					const Shared<Material>& materiel = singleMeshData.m_Material;
					staticRenderProxySystem.Add(enitityID, subMesh, meshSingle, materiel, model);
					subMesh++;
				}

			});
		staticRenderProxySystem.Clear();

		view3dStaticMesh.each([&staticRenderProxySystem](entt::entity e, ModelMatrixComponent& transformC, ModelMangerComponent& meshCompC) -> void
			{
				if (nullptr == meshCompC.m_MeshStatic)
					return;

				uint32_t uEnitityID = entt::to_integral(e);
				int32_t enitityID = static_cast<int32_t>(uEnitityID);
				const std::vector<MeshStatic::SingleObjectMeshData>& singleObjectMeshDataVec = meshCompC.m_MeshStatic->GetSingleObjectMesDataVec();
				uint32_t subMesh = 0;
				for (const MeshStatic::SingleObjectMeshData& singleMeshData : singleObjectMeshDataVec)
				{
					glm::mat4 model = transformC.m_Global * singleMeshData.m_LocaleCildrenMatrix;
					uint32_t subMesh = singleMeshData.LocaleIndexMesh;
					const Shared<MeshSingle>& meshSingle = singleMeshData.m_MeshSingle;
					const Shared<Material>& materiel = singleMeshData.m_Material;
					staticRenderProxySystem.Add(enitityID, subMesh, meshSingle, materiel, model);
					subMesh++;
				}

			});


	}

	void SceneHierarchyPanel::SwapEntity(Entity a, Entity b)
	{
		bool aNotVaild = a.IsNotVaild();
		bool bNotVaild = b.IsNotVaild();
		bool aSceneNotEqual = a.GetScene() != m_Context;
		bool bSceneNotEqual = b.GetScene() != m_Context;

		if (aNotVaild || bNotVaild || aSceneNotEqual || bSceneNotEqual)
			return;

		uint32_t indexA = FindEntityIndex(a);
		uint32_t indexB = FindEntityIndex(b);

		if (m_SceneList.size() <= indexA || m_SceneList.size() <= indexB)
		{
			RY_CORE_ERROR("Swap is not Vaild");
			return;
		}

		m_SceneList.at(indexA) = b;
		m_SceneList.at(indexB) = a;
	}

	uint32_t SceneHierarchyPanel::FindEntityIndex(Entity e)
	{
		if (e.GetScene() != m_Context)
		{
			RY_CORE_FATAL("Enitity was never part of this Scene!");
			return std::numeric_limits<uint32_t>::max();
		}
		uint32_t index = e.GetEntityIndexHandle();
		if (index < m_SceneList.size() && e == m_SceneList.at(index))
			return index;

		index = 0u;
		for (Entity entity : m_SceneList)
		{
			if (entity == e)
				return index;
			index++;
		}
		RY_CORE_ERROR("Not Founded Entity In Locale Vec! search now Original Hierarchic if we find the the Entity the locale Vec will be overwritten!");

		uint32_t foundIndex = std::numeric_limits<uint32_t>::max();
		index = 0u;
		m_Context->m_Registry.each([searchEnitity = e, this, &foundIndex, &index](entt::entity e) {
			if (foundIndex != std::numeric_limits<uint32_t>::max())
				return;

			Entity entity = Entity(e, m_Context.get());
			if (searchEnitity == entity)
				foundIndex = index;
			index++;
		});
		if (foundIndex == std::numeric_limits<uint32_t>::max())
		{
			RY_CORE_FATAL("Entity Not Found Here!");
			return foundIndex;
		}
		else
		{
			RY_CORE_WARN("We found the entity Clear the locale List Create the locale list new! (Every change, inorder will get lost)");
			m_SceneList.clear();
			m_Context->m_Registry.each([this](entt::entity e) {
				Entity entity = Entity(e, m_Context.get());
				m_SceneList.emplace_back(entity);
			});
			if (foundIndex < m_SceneList.size() && e == m_SceneList.at(foundIndex))
			{
				RY_CORE_INFO("We Found Entity Now and return Index {}", foundIndex);
				return foundIndex;
			}
			else
			{
				RY_CORE_WARN("We need to Search again locale Vec!");
				return FindEntityIndex(e);
			}
		}

	}

	void SceneHierarchyPanel::DrawProperties()
	{
		if (m_SelectionContext)
			DrawComponents(m_SelectionContext);
	}

	void SceneHierarchyPanel::CheckEntityForError(Entity& entity)
	{
		if (entity.HasComponent<ScriptComponent>())
		{
			ScriptComponent component = entity.GetComponent<ScriptComponent>();
#if defined(RY_SCRIPT_ENGINE)
			if (ScriptingEngine::ClassExists(component.m_Name))
				entity.SetState(Entity::State::None);
			else
				entity.SetState(Entity::State::Error);
#endif

		}
	}


	void SceneHierarchyPanel::AddChildEntity(Entity e)
	{
		e.AddChildrenEntity("Empty Children Entity");
		e.UpdateMatrix();
	}

	void SceneHierarchyPanel::RemoveEntity(Entity e)
	{
		m_Context->DestroyEntity(e);
	}

	void SceneHierarchyPanel::RemoveChildEntity(Entity e)
	{
		e.DestroyEntityChildrens();
		m_Context->DestroyEntity(e);
	}

	void SceneHierarchyPanel::CopyEntity(Entity e)
	{
		Entity copy = e.CopyEntity();
		copy.CopyChildres(e);
	}


#pragma region CompontesGUI


	void SceneHierarchyPanel::ComponentStaticSingleMeshGUI(Entity e, StaticMeshComponent& component)
	{
		if (nullptr != component.m_MeshSingle)
		{
			uint32_t indexData = component.m_MeshSingle->GetModelLocalMeshIndex();
			ImGui::Text("StaticSingleComponentsMeshComponent: %u", indexData);
		}

	}

	void SceneHierarchyPanel::ComponentRenderTargetGUI(Entity e, RenderTargetComponent& component)
	{
		Shared<RenderTarget>& target = component.m_Target;
		static char bufferName[64];
		strcpy(bufferName, component.m_RenderPassName.c_str());
		bool selected = false;
		if(ImGui::InputText("RenderPassName", bufferName, 64))
		{
			component.m_RenderPassName = bufferName;
		}

		if (nullptr == target)
		{
			if(ImGui::Button("Create Target"))
			{
				target = CreateShared<RenderTarget>();
				e.UpdateComponent(component);
			}
			return;
		}
		else
		{
			if (ImGui::Button("Deleted Target"))
			{

				RY_DESTROY_REF(target);
				e.UpdateComponent(component);
				return;
			}
		}


		glm::ivec4 viewSsize = target->GetRenderViewSize();
		if (UI::DrawIVec4ControllerR("RenderSize", viewSsize, glm::ivec4{ 1, 1, 0, 0 }, 80.0f))
		{
			target->ResizeView(viewSsize);
		}
		const Shared<Framebuffer>& fb = target->GetFramebuffer();

		constexpr const char* addAttachmentPopUpStrCreate = "POP_UP_Add_Color/Depth-Attachment_Create";

		if (nullptr == fb)
		{
			if (ImGui::Button("Create Framebuffer"))
			{
#if 0
				FramebufferSpecification spec = {
					viewSsize.x, viewSsize.y,
					FramebufferAttachmentSpecification{},
					1, false
				};
				Shared<Framebuffer> fbCreate = Framebuffer::Create(spec);
				target->SetFramebuffer(fbCreate);
#else
				ImGui::OpenPopup(addAttachmentPopUpStrCreate);
#endif
			}
		}
		else
		{
			if (ImGui::Button("Deleted Framebuffer"))
			{
				target->SetFramebuffer(nullptr);
				e.UpdateComponent(component);
				return;
			}
		}
		if (ImGui::BeginPopup(addAttachmentPopUpStrCreate))
		{
			constexpr size_t count = magic_enum::enum_count<TextureFormat>();
			constexpr std::array<std::string_view, count> fromateStrViewArray = magic_enum::enum_names<TextureFormat>();
			size_t textureFormatCount = count;
			for (size_t i = 2; i < textureFormatCount; i++)
			{
				TextureFormat textureFormatIndex = static_cast<TextureFormat>(i);

				std::string_view fromatStrView = fromateStrViewArray[i];
				const char* fileStr = fromatStrView.data();
				if (ImGui::MenuItem(fileStr))
				{
					uint32_t sampleCount = 1u;
					FramebufferSpecification fbspecNew = FramebufferSpecification();
					fbspecNew.m_Width = viewSsize.x;
					fbspecNew.m_Height = viewSsize.y;

					FramebufferTextureSpecification texSpec = FramebufferTextureSpecification(
						textureFormatIndex, sampleCount,
						{ TextureWrappingMode::ClampEdge, TextureWrappingMode::ClampEdge, TextureWrappingMode::ClampEdge },
						TextureFilteringMode::Linear, TextureCompareModes::None
					);

					fbspecNew.m_Attachments.m_Attachments.emplace_back(texSpec);
					Shared<Framebuffer> fbCreate = Framebuffer::Create(fbspecNew);
					target->SetFramebuffer(fbCreate);
					ImGui::CloseCurrentPopup();
					selected = true;
				}
			}
			ImGui::EndPopup();




		}

		if (nullptr == fb)
			return;


		const FramebufferSpecification& fbspec = fb->GetFramebufferSpecification();


		int delateNumber = -1;
		int colorAtachments = 0;
		size_t i = 0;


		for (const FramebufferTextureSpecification& attachment : fbspec.m_Attachments)
		{
			TextureFormat texFormat = attachment.m_TextureFormat;
			std::string_view format_view = magic_enum::enum_name<TextureFormat>(texFormat);


			ImGui::PushID(format_view.data() + ('0' + i));


#if 0
			uint32_t textureID = 0;

			switch (texFormat)
			{
			case TextureFormat::Depth24Stencil8:
			{
				textureID = fb->GetColorAttachmentRendererID(colorAtachments);
				break;
			}
			case TextureFormat::None:
			{
				break;
			}
			default:
				textureID = fb->GetDeathAttachmentRendererID();
				break;
			}


			ImVec2 windowSize = ImGui::GetWindowSize();
			windowSize.x = windowSize.x * 0.92 - 110;
			ImGui::SetColumnWidth(0, windowSize.x + 5);


			ImGui::SetColumnWidth(1, 100);
			windowSize.y = windowSize.x / ((float)fbspec.m_Width / fbspec.m_Height);
			ImGui::Image((ImTextureID)textureID, windowSize, ImVec2(0, 1), ImVec2(1, 0));

			ImGui::NextColumn();

			if (ImGui::Button(format_view.data(), { 100.0f , 0.0f }))
			{
			}
#endif

			switch (texFormat)
			{
			case TextureFormat::Depth24Stencil8:
			case TextureFormat::Depth32FStencil8:
				ImGui::Text("On Depth Attachment: %s",format_view.data());
				break;
			case TextureFormat::None:
				break;
			default:
				ImGui::Text("On Color Attachment(%zu): %s", i, format_view.data());
			}

			ImGui::SameLine();
			if (ImGui::Button("Delete", ImVec2(100.0f, 0.0f)))
			{
				delateNumber = i;
				selected = true;
			}






			ImGui::PopID();
			colorAtachments++;
			i++;
		}

		if (delateNumber != -1)
		{
			FramebufferSpecification fbspecNew = fbspec;
			fbspecNew.m_Attachments.m_Attachments.erase(fbspecNew.m_Attachments.begin() + delateNumber);
			if(fbspecNew.m_Attachments.m_Attachments.empty())
			{
				target->SetFramebuffer(nullptr);
			}
			else
			{
				Shared<Framebuffer> fbCreate = Framebuffer::Create(fbspecNew);
				target->SetFramebuffer(fbCreate);
				selected = true;

			}

		}

		constexpr const char* addAttachmentPopUpStr = "POP_UP_Add_Color/Depth-Attachment";

		if (ImGui::Button("+", ImVec2{ 25, 25 }))
		{
			ImGui::OpenPopup(addAttachmentPopUpStr);
		}

		if (ImGui::BeginPopup(addAttachmentPopUpStr))
		{
			Shared<Texture> depthTex = fb->GetDepthTexture();

			constexpr size_t count = magic_enum::enum_count<TextureFormat>();
			constexpr std::array<std::string_view, count> fromatStrViewArray = magic_enum::enum_names<TextureFormat>();
			constexpr size_t dethTextureCount = 7ull;
			size_t textureFormatCount = nullptr == depthTex ? count : count - dethTextureCount;

			for (size_t i = 2; i < textureFormatCount; i++)
			{
				TextureFormat textureFormatIndex = static_cast<TextureFormat>(i);

				std::string_view fromatStrView = fromatStrViewArray[i];
				const char* fileStr = fromatStrView.data();
				if (ImGui::MenuItem(fileStr))
				{

					FramebufferSpecification fbspecNew = fbspec;
					uint32_t sampleCount = fbspecNew.m_Samples;

					FramebufferTextureSpecification texSpec = FramebufferTextureSpecification(
						textureFormatIndex, sampleCount,
						{ TextureWrappingMode::ClampEdge, TextureWrappingMode::ClampEdge, TextureWrappingMode::ClampEdge },
						TextureFilteringMode::Linear, TextureCompareModes::None
					);

					fbspecNew.m_Attachments.m_Attachments.emplace_back(texSpec);
					Shared<Framebuffer> fbCreate = Framebuffer::Create(fbspecNew);
					target->SetFramebuffer(fbCreate);

					ImGui::CloseCurrentPopup();
					selected = true;
					break;
				}
			}
			ImGui::EndPopup();
			if(selected)
			{
				e.UpdateComponent(component);
			}

		}

		// ImGui::End();
	}

	void SceneHierarchyPanel::ComponentTransformGUI(Entity e, TransformComponent& component)
	{
		bool use = false;
		use = UI::DrawVec3ControllerR("Translation", component.m_Transform, glm::vec3(0.0f)) || use;
		glm::vec3 rotation = glm::degrees(component.m_Rotation);
		use = UI::DrawVec3ControllerR("Rotation", rotation, glm::vec3(0.0f)) || use;
		use = UI::DrawVec3ControllerR("Scale", component.m_Scale, glm::vec3(1.0f)) || use;

		if (use)
		{
			component.m_Rotation = glm::radians(rotation);
			e.UpdateComponent(component);
			e.UpdateMatrix();
		}

	}

	void SceneHierarchyPanel::ComponentModelMatrixGUI(Entity e, ModelMatrixComponent& component)
	{
		bool use = false;
		use = UI::DrawVec4ControllerR("[0][...]", component.m_Locale[0], glm::vec4(1.0f, 0.0f, 0.0f, 0.0f)) || use;
		use = UI::DrawVec4ControllerR("[1][...]", component.m_Locale[1], glm::vec4(0.0f, 1.0f, 0.0f, 0.0f)) || use;
		use = UI::DrawVec4ControllerR("[2][...]", component.m_Locale[2], glm::vec4(0.0f, 0.0f, 1.0f, 0.0f)) || use;
		use = UI::DrawVec4ControllerR("[3][...]", component.m_Locale[3], glm::vec4(0.0f, 0.0f, 0.0f, 1.0f)) || use;

		if (use)
		{
			e.UpdateComponent(component);
			e.UpdateAutoMatrix();
		}
	}

	void SceneHierarchyPanel::ComponentCameraGUI(Entity e, CameraComponent& component)
	{
		SceneCamera& camera = component.m_Camera;
		constexpr size_t count = magic_enum::enum_count<SceneCamera::ProjectionType>();
		constexpr std::array<std::string_view, count> fromatStrViewArray = magic_enum::enum_names<SceneCamera::ProjectionType>();
		SceneCamera::ProjectionType projtionType = camera.GetProjectionType();
		size_t projtionIndexType = static_cast<size_t>(projtionType);
		std::string_view currentProjtionTypeView = fromatStrViewArray[projtionIndexType];

		const char* currentProjectioneTypeStrings = currentProjtionTypeView.data();

		if (ImGui::BeginCombo("Projektion", currentProjectioneTypeStrings))
		{
			for (int i = 0; i < 2; i++)
			{
				bool isSelelcted = currentProjtionTypeView == fromatStrViewArray[i];
				if (ImGui::Selectable(fromatStrViewArray[i].data(), isSelelcted))
				{
					camera.SetProjectionType((SceneCamera::ProjectionType)i);
				}

				if (isSelelcted)
				{
					ImGui::SetItemDefaultFocus();
				}
			}

			ImGui::EndCombo();
		}




		switch (camera.GetProjectionType())
		{
		case SceneCamera::ProjectionType::Orthographic:
		{
			float sizeOrth = camera.GetOrthographicSize();
			if (ImGui::DragFloat("Size", &sizeOrth))
				camera.SetOrthographicSize(sizeOrth);

			float nearOrth = camera.GetOrthographicNearClip();
			if (ImGui::DragFloat("Near", &nearOrth, 1.0f))
				camera.SetOrthographicNearClip(nearOrth);

			float farOrth = camera.GetOrthographicFarClip();
			if (ImGui::DragFloat("Far", &farOrth))
				camera.SetOrthographicFarClip(farOrth);
			ImGui::Checkbox("Fixxed Aspect Rotation", &component.m_FixedAspectRotation);

			break;
		}
		case SceneCamera::ProjectionType::Perspective:
		{
			float sizePers = glm::degrees(camera.GetPerspectiveVerticalFOV());
			if (ImGui::DragFloat("FOV", &sizePers))
				camera.SetPerspectiveVerticalFOV(glm::radians(sizePers));

			float nearPers = camera.GetPerspectiveNearClip();
			if (ImGui::DragFloat("Near", &nearPers))
				camera.SetPerspectiveNearClip(nearPers);

			float farPers = camera.GetPerspectiveFarClip();
			if (ImGui::DragFloat("Far", &farPers))
				camera.SetPerspectiveFarClip(farPers);
			ImGui::Checkbox("Fixxed Aspect Rotation", &component.m_FixedAspectRotation);
			break;
		}
		};
		ImGui::Checkbox("Primary Camer", &component.m_Primary);
		ImGui::Checkbox("ViewFustrum", &component.m_ViewFrustum);

		if (component.m_Primary)
		{
			ImGui::PushItemFlag(ImGuiItemFlags_Disabled, true);
			ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ImGui::GetStyle().Alpha * 0.5f);
		}
		glm::ivec2 aspectViewSize = camera.GetViewAspect();
		if (ImGui::InputInt2("Aspect Window Size", glm::value_ptr(aspectViewSize)))
		{

			camera.SetViewPortSize(
				0 < aspectViewSize.x ? aspectViewSize.x : 1u
				, 0 < aspectViewSize.y ? aspectViewSize.y : 1u
			);
		}
		float aspect = camera.GetAspectRotation();
		if(ImGui::InputFloat("Aspect Rotatio", &aspect, 0.001, 0.0F, "%.4f"))
		{
			RY_REMBER_FUNC_CHANGE("Rember to set actuell aspect");
			RY_CORE_NOT_IMPL();
		}
		if (component.m_Primary)
		{
			ImGui::PopItemFlag();
			ImGui::PopStyleVar();
		}
	}

	void SceneHierarchyPanel::ComponentSpriteRendererGUI(Entity e, SpriteRendererComponent& component)
	{
		ImGui::ColorEdit4("Color", glm::value_ptr(component.m_Color), 0.1f);
			// Texture
#if RY_SCENE_HIERACHY_PANNEL_DRAG_AND_DROP
			if (Utils::DargDropTextureButten(&component.m_Texture))
				component.Signel = RenderSignale::UpdateData;
#else
		Utils::DargDropTextureButten<SpriteRendererComponent>(e, component.m_Texture);
#endif
	}

	void SceneHierarchyPanel::ComponentScriptGUI(Entity e, ScriptComponent& component)
	{
#if defined(RY_SCRIPT_ENGINE)
		bool sricptClassExist = ScriptingEngine::ClassExists(component.m_Name);

		static char buffer[64];
		strcpy(buffer, component.m_Name.c_str());

		if (!sricptClassExist)
		{
			ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.9f, 0.2f, 0.3f, 1.0f));

		}


		ImGui::PushMultiItemsWidths(1, ImGui::CalcItemWidth());
		if (ImGui::BeginCombo("Script: Class", buffer, ImGuiComboFlags_None))
		{
			uint32_t length = ScriptingEngine::GetClassLength();
			for (uint32_t i = 0; i < length; i++)
			{
				std::string& temp = ScriptingEngine::GetListClassName(i);
				if (ImGui::MenuItem(temp.c_str()))
				{
					if (temp.c_str() != "None")
						component.m_Name = temp;
					else
						component.m_Name = std::string();
					ImGui::CloseCurrentPopup();
				}
			}
			ImGui::EndCombo();
		}
		ImGui::PopItemWidth();

		if (!sricptClassExist)
		{
			ImGui::PopStyleColor();
		}
#else
		ImGui::Text("Scripting is Currently offline");
#endif
	}

	void SceneHierarchyPanel::ComponentFrameBufferGUI(Entity e, FrameBufferComponent& component)
	{
		Shared<Framebuffer>& frameBuffer = component.m_FrameBuffer;

#if RY_SCENE_HIERACHY_PANNEL_DRAG_AND_DROP
		Utils::DragDropButtenForAsset<Framebuffer>(&component.m_FrameBuffer, "FrameBuffer", AssetType::Framebuffer);
#else

#endif

		if (nullptr == frameBuffer)
			return;

		const FramebufferSpecification& fbspec = component.m_FrameBuffer->GetFramebufferSpecification();



		int deleteNumber = -1;
		int colorAttachments = 0;
		size_t i = 0;
		for (const auto& attachment : fbspec.m_Attachments)
		{
			const TextureFormat texFormat = attachment.m_TextureFormat;
			std::string_view format_view = magic_enum::enum_name(texFormat);

			ImGui::PushID(format_view.data() + ('0' + i));
			ImGui::Columns(2, "##FrameBuffer Textures", false);


			uint32_t textureID = 0;

			switch (texFormat)
			{
			case TextureFormat::Depth24Stencil8:
			{
				textureID = component.m_FrameBuffer->GetColorAttachmentRendererID(colorAttachments);
				break;
			}
			case TextureFormat::None:
			{
				break;
			}
			default:
				textureID = component.m_FrameBuffer->GetDeathAttachmentRendererID();
				break;
			}


			ImVec2 windowSize = ImGui::GetWindowSize();
			windowSize.x = windowSize.x * 0.92 - 110;
			ImGui::SetColumnWidth(0, windowSize.x + 5);


			ImGui::SetColumnWidth(1, 100);
		    const float width = fbspec.m_Width;
		    const float height = fbspec.m_Height;
			windowSize.y = windowSize.x / (width / height);
			const ImTextureID imTextureID = textureID;
			ImVec2 uv0{ 0.f, 1.f };
			ImVec2 uv1{ 1.f, 0.f };
			ImGui::Image(imTextureID, windowSize, uv0, uv1);

			ImGui::NextColumn();

			if (ImGui::Button(format_view.data(), { 100.0f , 0.0f }))
			{
			}

			if (ImGui::Button("Delete", ImVec2(100.0f, 0.0f)))
				deleteNumber = i;
			ImGui::NextColumn();
			ImGui::SameLine();
			ImGui::Columns(1);
			switch (texFormat)
			{
			case TextureFormat::Depth24Stencil8:
			case TextureFormat::Depth32FStencil8:
				ImGui::Text("On Death Attachment");
				break;
			case TextureFormat::None:
				break;
			default:
				ImGui::Text("On Color Attachment: %i", colorAttachments++);
			}
			ImGui::PopID();
			i++;
		}

		if (deleteNumber != -1)
		{
			FramebufferSpecification fbSpecNew = fbspec;

			fbSpecNew.m_Attachments.m_Attachments.erase(fbSpecNew.m_Attachments.begin() + deleteNumber);
			component.m_FrameBuffer = Framebuffer::Create(fbSpecNew);
		}

	}



	void SceneHierarchyPanel::ComponentDirectionLightGUI(Entity e, DirectionLightComponent& component)
	{
		ImGui::ColorEdit3("Color: ", glm::value_ptr(component.m_Color));
		ImGui::DragFloat("Intensitie: ", &component.m_Intensity, 0.01f, -1.0f, 10.0f, "%.2f");

	}

	void SceneHierarchyPanel::ComponentPointLightGUI(Entity e, PointLightComponent& component)
	{
		ImGui::ColorEdit3("Color", glm::value_ptr(component.m_Color));
		ImGui::DragFloat("Intensitie", &component.m_Intensity, 0.01f, -1.0f, 10.0f, "%.2f");
		ImGui::DragFloat("Distence", &component.m_Distance, 0.5f, -1.0f, 3250.0f, "%.0f");

		ImGui::DragFloat("Constant", &component.m_Constant, 0.001f, -2.0f, 2.0f, "%.4f");
		ImGui::DragFloat("Linear", &component.m_Linear, 0.0001f, -0.001f, 1.0f, "%.5f");
		ImGui::DragFloat("Quadratic", &component.m_Quadratic, 0.000001f, -0.00001f, 3.0f, "%.7f");
	}

	void SceneHierarchyPanel::ComponentSpotLightGUI(Entity e, SpotLightComponent& component)
	{
		ImGui::ColorEdit3("Color", glm::value_ptr(component.m_Color));
		ImGui::DragFloat("Intensitie", &component.m_Intensity, 0.01f, -1.0f, 10.0f, "%.2f");
		ImGui::DragFloat("Distence", &component.m_Distance, 0.01f, -1.0f, 10.0f, "%.2f");
		ImGui::DragFloat("Inner", &component.m_Inner, 0.01f, -1.0f, 10.0f, "%.2f");
		ImGui::DragFloat("Outer", &component.m_Outer, 0.01f, -1.0f, 10.0f, "%.2f");
	}

	void SceneHierarchyPanel::ComponentTextGUI(Entity e, TextComponent& component)
	{
		constexpr size_t bufferCount = 2048;
		static char bufferText[bufferCount];
		strcpy(bufferText, component.m_TextString.c_str());
		if (ImGui::InputTextMultiline("Text String", bufferText, bufferCount))
			component.m_TextString = bufferText;
		ImGui::ColorEdit4("Color", glm::value_ptr(component.m_Color));

		ImGui::DragFloat("Kerning", &component.m_Kerning, 0.025f);
		ImGui::DragFloat("Line Spacing", &component.m_LineSpacing, 0.01f, -1.0f, 10.0f, "%.2f");

		Utils::DargDropFontButten(component);
	}

	void SceneHierarchyPanel::ComponentViewMatrixGUI(Entity e, ViewMatrixComponent& component)
	{
	}

	void SceneHierarchyPanel::ComponentStaticMeshGUI(Entity e, ModelMangerComponent& component)
	{
		const ImGuiTreeNodeFlags treeNodeFlags = ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_AllowItemOverlap;

		if (Utils::DargDropMeshStaticButten<ModelMangerComponent>(e, component.m_MeshStatic))
		{
			e.UpdateComponent(component);

			component.m_RenderStoreIndexVec2.clear();
#if RY_DISABLE_FLAT_2D_VEC
			component.m_ObjectRenderIndexPiplineVec2.clear();
#else
			component.m_ObjectRenderIndexPiplineVec2.Clear();
#endif
			component.m_SingleMeshes.clear();
		}

		if (nullptr == component.m_MeshStatic)
			return;
		Shared<MeshStatic>& meshStatic = component.m_MeshStatic;

		const std::vector<MeshStatic::SingleObjectMeshData>& singleObjectMeshDataVec = meshStatic->GetSingleObjectMesDataVec();

		uint32_t i = 0;

		ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
		flags |= ImGuiTreeNodeFlags_SpanAvailWidth;
		flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_SpanAvailWidth;
		static UUID s_Selectedhandle = UUID(0ull);
		for(const MeshStatic::SingleObjectMeshData& object : singleObjectMeshDataVec)
		{
			const std::string& node = object.NodeName;
			const UUID& id = object.GetHandle();
			std::string idName = "Mesh-Static-List-Node-" + std::to_string(i);

			ImGui::PushID(idName.c_str());
			bool opende = ImGui::TreeNodeEx(&id, flags, node.c_str());
			if (opende)
			{



			}
			ImGui::PopID();
			i++;
		}


	}

	void SceneHierarchyPanel::ComponentDynamicMeshGUI(Entity e, DynamicMeshComponent& component)
	{
	}

#pragma endregion


	template<typename T>
	bool SceneHierarchyPanel::DisplayAddComponentEntry(const std::string& name)
	{
		if (!m_SelectionContext.HasComponent<T>())
		{
			if (ImGui::MenuItem(name.c_str()))
			{
				m_SelectionContext.AddComponent<T>();
				ImGui::CloseCurrentPopup();
				return true;
			}
		}
		return false;
	}

}