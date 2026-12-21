#pragma once

namespace Rynex {
	class Material;
	class MaterialSerializer
	{
	public:
		MaterialSerializer(Shared<Material>& materiel);

		bool Serlize(const std::filesystem::path& path);
		bool Deserlize(const std::filesystem::path& path);

	private:
		Shared<Material> m_Materiel;
	};
}
