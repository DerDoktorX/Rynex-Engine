#pragma once
#include <Rynex/Asset/Base/Asset.h>
#include <Rynex/Asset/Base/AssetMetadata.h>
#include <Rynex/Renderer/Mesh/MeshStatic.h>

namespace Rynex {
	class MeshImporter
	{
	public:
		static Shared<MeshStatic> ImportMesh(AssetHandle handle, const AssetMetadata& metadata);
		static Shared<MeshStatic> LoadMesh(const FileSystem::Path& path);
		static bool ReloadMesh(AssetHandle handle, const FileSystem::Path& path);
	};
}


