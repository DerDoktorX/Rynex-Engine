#include <rypch.h>
#include "SceneImporter.h"

#include <Rynex/Serializers/SceneSerializer.h>
#include <Rynex/Asset/Base/AssetManager.h>

namespace Rynex {

	Shared<Scene> SceneImporter::ImportScene(AssetHandle handle, const AssetMetadata& metadata)
	{
		FileSystem::Path filePath = metadata.m_Path;
		return LoadScene(filePath);
	}

	Shared<Scene> SceneImporter::LoadScene(const FileSystem::Path& path)
	{
		Shared<Scene> scene = CreateShared<Scene>();
		SceneSerializer serializer(scene);
		serializer.Deserialize(path);
		return scene;
	}

	bool SceneImporter::ReloadScene(AssetHandle handle, const FileSystem::Path& path)
	{
		Shared<Scene> scene = AssetManager::GetAsset<Scene>(handle);
		SceneSerializer serializer(scene);
		
		return serializer.Deserialize(path);
		 
	}


}
