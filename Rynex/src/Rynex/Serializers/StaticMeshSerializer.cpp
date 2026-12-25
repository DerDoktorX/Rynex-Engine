#include "rypch.h"
#include "StaticMeshSerializer.h"

#include <Rynex/Renderer/Mesh/MeshStatic.h>
#include <Rynex/Asset/Base/AssetManager.h>

#define YAML_CPP_STATIC_DEFINE
#include <yaml-cpp/yaml.h>
#include <fstream>

#include <Rynex/Serializers/YAML.h>


namespace Rynex {

	namespace Utils {

		static bool SerializerAssetFormate(YAML::Emitter& out, const std::string& name, AssetHandle handle)
		{
			const Shared<Project> project = Project::GetActive();
			const Shared<EditorAssetManagerThread> editorAssetManger = project->GetEditorAssetManger();
			if (!editorAssetManger->IsAssetHandleValid(handle))
			{

				RY_CORE_ERROR("We could not Serialize! Because we didn't find AssetHandle: ({})  in AssetManager!", handle);
				return false;
			}
			const AssetMetadata metaData = editorAssetManger->GetMetadata(handle);
			const FileSystem::Path& filePath = metaData.m_Path;
			const std::filesystem::path& pathMarked = metaData.m_PathMarker;

			if (!editorAssetManger->IsAssetHandleValid(filePath))
			{
				RY_CORE_ERROR("We could not Serialize! Because we didn't find Filepath: ({}) in AssetManager!", filePath);
				return false;
			}
			

			out << YAML::Key << name.c_str();
			out << YAML::BeginMap;
			out << YAML::Key << "Path-ProjectMarker" << pathMarked;
			out << YAML::Key << "Handle" << handle;
			out << YAML::EndMap;
			return true;
		}

		static bool SerializeMeshNode(YAML::Emitter& out, const uint32_t index, const Shared<MeshStatic>& mesh)
		{			
			out << YAML::BeginMap;
			out << YAML::Key << "MeshSingle" << YAML::Value;
			{
				out << YAML::BeginMap;
				const Shared<MeshSingle>& meshSingle = mesh->GetMeshFromObject(index);
				const std::string& meshName = meshSingle->GetName();
				const uint32_t localeMeshIndex = meshSingle->GetModelLocalMeshIndex();
				out << YAML::Key << "Name" << YAML::Value << meshName;
				out << YAML::Key << "LocaleIndex" << YAML::Value << localeMeshIndex;
				out << YAML::EndMap;
			}

			{
				const Shared<Project> project = Project::GetActive();
				const Shared<EditorAssetManagerThread> editorAssetManger = project->GetEditorAssetManger();

				const Shared<Material>& material = mesh->GetMaterialFromObject(index);
				const AssetHandle materielHandle = material->m_Handle;

				const std::string key = "Material";
				if(editorAssetManger->IsAssetHandleValid(materielHandle) && !editorAssetManger->IsAssetInteral(materielHandle))
				{
				    SerializerAssetFormate(out, key, materielHandle);
				}
				else
				{
				    out << YAML::Key << key << YAML::Value;
				    out << YAML::BeginMap;
				    const std::string& name = mesh->GetNodeName(index);
				    const uint32_t indexMateriel = mesh->GetMaterialIndexFromObject(index);
					out << YAML::Key << "Name" << YAML::Value << name;
					out << YAML::Key << "LocaleIndex" << indexMateriel;
				    out << YAML::EndMap;
				}

			}

			{
				out << YAML::BeginMap;
			    const std::string& name = mesh->GetNodeName(index);
			    const glm::mat4& childrenMatrice = mesh->GetChildrenMatriceFromObject(index);
				out << YAML::Key << "NodeName" << YAML::Value << name;
				out << YAML::Key << "LocaleCildrenMatrix" << YAML::Value << childrenMatrice;
				out << YAML::EndMap;
			}
			out << YAML::EndMap;
			return true;
		}

		static bool SerializeNodes(YAML::Emitter& out, const Shared<MeshStatic>& meshStatic)
		{
			out << YAML::BeginSeq;
			const uint32_t count = meshStatic->GetSingleMeshObjectCount();
			for (uint32_t i = 0; i < count; ++i)
			{
				SerializeMeshNode(out, i, meshStatic);
			}
			out << YAML::EndSeq;
			return true;
		}

		template<typename T>
		static bool DeserializeAssetFormate(YAML::Node& nodeE, Shared<T>& storeAsset)
		{
			if (!nodeE)
			{
				const std::string& tag = nodeE.Scalar();
				RY_CORE_ERROR("Not Found Node: {}", tag);
				return false;
			}

            FileSystem::Path path;
		    FileSystem::Path markedPath;
			if(YAML::Node nodeAtribut = nodeE["Path-ProjectMarker"])
				markedPath = nodeAtribut.as<std::string>();
			if (YAML::Node nodeAtribut = nodeE["Path"])
				path =  nodeAtribut.as<std::string>();
			const AssetHandle handle{ nodeE["Handle"].as<uint64_t>(AssetHandle::Zero().GetHash()) };


			const AssetFindInfo info(handle, path, markedPath);
			storeAsset = AssetManager::FindAsset<T>(info);

			return nullptr != storeAsset;
		}


		static bool DeserializeSingleMesh(const std::string& name, uint32_t localeIndex, MeshStatic::SingleObjectMeshData& singleObjectMeshData, Shared<MeshSource>& sourceMesh)
		{
			const std::vector<Shared<MeshSingle>>& meshSingleVec = sourceMesh->GetMeshSingleVecConst();
			uint32_t index = 0u;
			Shared<MeshSingle> meshSingleLocaleIndexPast = nullptr;
		    const uint32_t count = meshSingleVec.size();
			if (count <= localeIndex)
			{
				RY_CORE_WARN("We can't identify the Mesh not withe the stroed locale Index {}, we need to recreate the file probly!", localeIndex);
			}

			for (const Shared<MeshSingle>& meshSingle : meshSingleVec)
			{
				const std::string& meshSingleName = meshSingle->GetName();
				if (meshSingleName == name)
				{
					singleObjectMeshData.m_MeshSingle = meshSingle;
					singleObjectMeshData.m_LocaleIndexMesh = index;
					return true;
				}

				if (index == localeIndex)
				{
					meshSingleLocaleIndexPast = meshSingle;
				}

				index++;
			}
			if(localeIndex < index)
			{
				singleObjectMeshData.m_MeshSingle = meshSingleLocaleIndexPast;
				singleObjectMeshData.m_LocaleIndexMesh = index;

				RY_CORE_WARN("We dont found name we use the locale Mesh Index to identify MeshSingle");
				return true;
			}
			RY_CORE_ERROR("We cude not identify by name ({}) or localeMesh Index ({}) the Mesh  ", name, localeIndex);
			return false;

		}

		static bool DeserializeMateriel(const std::string& name, uint32_t localeIndex, MeshStatic::SingleObjectMeshData& singleObjectMeshData, Shared<MeshSource>& sourceMesh)
		{
			const std::vector<MeshSource::MaterialMesh>& materielSourceVec = sourceMesh->GetMaterialsSourcesConst();
			const std::vector<Shared<Material>>& materielVec = sourceMesh->GetMaterialsVecConst();

			uint32_t index = 0u;
			MeshSource::MaterialMesh materielLocaleIndexPast;
		    uint32_t count = materielSourceVec.size();
			if (count <= localeIndex)
			{
				RY_CORE_WARN("We can't identify the Mesh not withe the stroed locale Index {}, we need to recreate the file probly!", localeIndex);
			}

			for (const MeshSource::MaterialMesh& mateiel : materielSourceVec)
			{
				const std::string& meshSingleName = mateiel.m_NameMateriel;
				if (meshSingleName == name)
				{
					uint32_t materilLocaleIndex = mateiel.MaterielIndex;
					RY_CORE_ASSERT(materilLocaleIndex < materielVec.size(), "out side of range!");
					singleObjectMeshData.m_Material = materielVec.at(materilLocaleIndex);
					singleObjectMeshData.m_LocaleIndexMateriel = materilLocaleIndex;
					return true;
				}
				else if (index == localeIndex)
				{
					materielLocaleIndexPast = mateiel;
				}

				index++;
			}
			if (localeIndex < index)
			{
				uint32_t materilLocaleIndex = materielLocaleIndexPast.MaterielIndex;
				RY_CORE_ASSERT(materilLocaleIndex < materielVec.size(), "out side of range!");
				singleObjectMeshData.m_Material = materielVec.at(materilLocaleIndex);
				singleObjectMeshData.m_LocaleIndexMateriel = materilLocaleIndex;

				RY_CORE_WARN("We dont found name we use the locale Mesh Index to identify MeshSingle");
				return true;
			}
			RY_CORE_ERROR("We cude not identify by name ({}) or localeMesh Index ({}) the Mesh  ", name, localeIndex);
			return false;

		}

	    // TODO: Replace function in the long run.
		static bool DeserializeMateriel(AssetHandle materialHandle, const FileSystem::Path& path, MeshStatic::SingleObjectMeshData& singleObjectMeshData)
		{
		    RY_REMBER_FUNC_CHANGE("Remove function replace withe DeserializeAssetFormate!");
			const Shared<Project> project = Project::GetActive();
			const Shared<EditorAssetManagerThread> assetManager = project->GetEditorAssetManger();
			const AssetHandle handleP = assetManager->GetAssetHandle(path);
			RY_CORE_ASSERT(handleP == materialHandle, "Not Simulate Asset Handle!");

			singleObjectMeshData.m_LocaleIndexMateriel = static_cast<uint32_t>(-1);
			Shared<Material>& materiel = singleObjectMeshData.m_Material;
			if(assetManager->IsAssetHandleValid(materialHandle))
			{
				materiel = AssetManager::GetAsset<Material>(materialHandle);
				return true;
			}
			else
			{
				materiel = AssetManager::GetAsset<Material>(handleP);
				return true;
			}

			return false;

		}


		static bool DeserializeMeshObject(const YAML::Node& meshNodes, MeshStatic::SingleObjectMeshData& singleObjectMeshData, Shared<MeshSource>& sourceMesh)
		{
			if (const YAML::Node meshSingleNode = meshNodes["MeshSingle"])
			{
				const std::string name = meshSingleNode["Name"].as<std::string>();
				uint32_t localeIndex = meshSingleNode["LocaleIndex"].as<uint32_t>();

				bool resultSingleMesh = Utils::DeserializeSingleMesh(name, localeIndex, singleObjectMeshData, sourceMesh);
			}	
            RY_REMBER_FUNC_CHANGE("Remove function DeserializeMateriel and replace complett withe DeserializeAssetFormate!");
			if (YAML::Node materielNode = meshNodes["Materiel"])
			{
			    bool resultMateriel;
				if(const YAML::Node materielNameNode = materielNode["Name"])
				{
					const std::string name = materielNameNode.as<std::string>();
					uint32_t localeIndex = materielNode["LocaleIndex"].as<uint32_t>();
					
					resultMateriel = Utils::DeserializeMateriel(name, localeIndex, singleObjectMeshData, sourceMesh);
				}
				else if(const YAML::Node materielHandleNode = materielNode["Handle"])
				{

				    if (const YAML::Node materielFilePathNode = materielNode["FilePath"])
				    {
				        AssetHandle materielHandle {materielHandleNode.as<uint64_t>(AssetHandle::Zero().GetHash())};
                        std::string pathStr = materielNode["FilePath"].as<std::string>();
					    FileSystem::Path materielFilPath(pathStr);
					    resultMateriel = DeserializeMateriel(materielHandle, FileSystem::Path(pathStr), singleObjectMeshData);
				    }
					else
					{
					   resultMateriel = DeserializeAssetFormate<Material>(materielNode, singleObjectMeshData.m_Material);
					}
				}
				else
				{
					return false;
				}
                RY_CORE_WARN_IF(!resultMateriel, "Material Failed some How!");
			}
			if (const YAML::Node& objectNode = meshNodes["Node"])
			{
				std::string objectName = objectNode["MeshName"].as<std::string>();
				glm::mat4 matrix = objectNode["LocaleCildrenMatrix"].as<glm::mat4>();
				singleObjectMeshData.m_LocaleCildrenMatrix = matrix;
				singleObjectMeshData.m_NodeName = objectName;
			}

			return true;
		}

	}
	StaticMeshSerializer::StaticMeshSerializer(const Shared<MeshStatic>& meshStatic)
		: m_MeshStatic(meshStatic)
	{
	}

	bool StaticMeshSerializer::Serialize(const FileSystem::Path& filepath)
	{
		RY_CORE_WARN("Begin Serialize a MeshSource in '{}'", filepath);

		YAML::Emitter out;

		out << YAML::BeginMap;
		{
			Shared<MeshSource> meshSource = m_MeshStatic->GetMeshSource();
			AssetHandle sourceHandle = meshSource->m_Handle;
			if (!Utils::SerializerAssetFormate(out, "Source-Mesh", sourceHandle))
				return false;

			out << YAML::Key << "MeshNodes";
			if (!meshSource->IsOneToOne(m_MeshStatic))
			{
				RY_CORE_INFO("MeshStatic is one to one");
				out << YAML::BeginSeq;
				out << YAML::EndSeq;
			} 
			else if (!Utils::SerializeNodes(out, m_MeshStatic))
			{
				return false;
			}
		}
		out << YAML::EndMap;

		std::ofstream fout(filepath.GetPath());
		RY_CORE_ASSERT(fout);
		fout << out.c_str();

		return true;
	}

	bool StaticMeshSerializer::Deserialize(const FileSystem::Path& filepath)
	{
		YAML::Node data;
		try
		{
			data = YAML::LoadFile(filepath.GetPathString());
		}
		catch (YAML::ParserException e)
		{
			RY_CORE_ERROR("Failed to load project file '{0}'\n     {1}", filepath, e.what());
			return false;
		}
		

		Shared<MeshSource> meshSource = nullptr;
		YAML::Node sourceMesh = data["Source-Mesh"];
		if (!Utils::DeserializeAssetFormate(sourceMesh, meshSource))
		{
			return false;
		}
		if (nullptr == meshSource)
		{
			RY_CORE_ERROR("Not sucess by loding MeshSource Asset");
			return false;
		}
		if (!DeserializeMeshNodes(data["MeshNodes"], meshSource))
		{
			return false;
		}

		return true;
	}

	bool StaticMeshSerializer::DeserializeMeshNodes(const YAML::Node& meshNodes, Shared<MeshSource>& sourceMesh)
	{
		m_MeshStatic->Cear();
		if (!meshNodes)
		{
			const std::string& tag = meshNodes.Tag();
			RY_CORE_ERROR("Not Found Node: {}", tag);
			return false;
		}

		Shared<MeshStatic> meshStaticSource = Mesh::CreateStaticMesh(sourceMesh);
		std::vector<MeshStatic::SingleObjectMeshData> singleObjectMeshDataVec;
		if (meshNodes.size() != 0)
		{
			for (const YAML::detail::iterator_value& node : meshNodes)
			{
				MeshStatic::SingleObjectMeshData data;
				if (Utils::DeserializeMeshObject(node, data, sourceMesh))
				{
					singleObjectMeshDataVec.emplace_back(data);
				}
			}
			RY_CORE_TRACE("Load Some Node MeshStatic!");
		}
		else
		{
			singleObjectMeshDataVec = meshStaticSource->GetSingleObjectMesDataVec();
			RY_CORE_TRACE("Load all MeshStatic objects! {}", singleObjectMeshDataVec.size());
		}
		
		if (singleObjectMeshDataVec.empty())
		{
			RY_CORE_ERROR("Empty Mesh Object list");
			return false;
		}
		m_MeshStatic->Create(sourceMesh, singleObjectMeshDataVec);
		return true;
	}

	

	
}