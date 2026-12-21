#pragma once

#include "AssetMetadata.h"

namespace Rynex {

	class AssetImporter
	{
	public: 
		static Shared<Asset> ImportAsset(AssetHandle handle, const AssetMetadata& metadata);
		static bool ReloadAsset(AssetHandle handle, const AssetMetadata& metadata);

		static Shared<Asset> ImportFromAssetPack();
	};

}

