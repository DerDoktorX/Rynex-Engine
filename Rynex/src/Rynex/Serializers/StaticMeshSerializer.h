#pragma once
namespace YAML {
	class Node;
}

namespace Rynex {
	class MeshStatic;
	class MeshSource;

	class StaticMeshSerializer
	{
	public:
		StaticMeshSerializer(const Shared<MeshStatic>& meshSource);

		bool Serialize(const FileSystem::Path& filepath);
		bool Deserialize(const FileSystem::Path& filepath);
	private:
		bool DeserializeMeshNodes(const YAML::Node& meshNodes, Shared<MeshSource>& sourceMesh);
	private:
		Shared<MeshStatic> m_MeshStatic;
		
	};

}