#pragma once
#include <Rynex/Renderer/API/Texture.h>

namespace Rynex {

	struct MSDFData;

	class Font
	{
	public:
		Font(const std::filesystem::path& path);
		~Font();

		const MSDFData* GetMSDFData() const { return m_Data; }
		Shared<Texture> GetAtlasTexture() { return m_AtlasTexture; }
		static void ResetDefault();
		static Shared<Font> GetDefault();

	private:
		MSDFData* m_Data;
		Shared<Texture> m_AtlasTexture;
		inline static Shared<Font> m_Default;
	};

}


