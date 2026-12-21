#include <rypch.h>
#include "MeshImporter.h"

#include <Rynex/Serializers/StaticMeshSerializer.h>
#include <Rynex/Asset/Base/AssetManager.h>

namespace Rynex {

	Shared<MeshStatic> MeshImporter::ImportMesh(AssetHandle handle, const AssetMetadata& metadata)
	{
		return LoadMesh(metadata.m_Path);
	}

	Shared<MeshStatic> MeshImporter::LoadMesh(const FileSystem::Path& path)
	{
		Shared<MeshStatic> meshStatic = CreateShared<MeshStatic>();
		StaticMeshSerializer serializer(meshStatic);
		serializer.Deserialize(path);
		return meshStatic;
	}

	bool MeshImporter::ReloadMesh(AssetHandle handle, const FileSystem::Path& path)
	{
		Shared<MeshStatic> meshStatic = AssetManager::GetAsset<MeshStatic>(handle);
		StaticMeshSerializer serializer(meshStatic);
		return serializer.Deserialize(path);
	}
}