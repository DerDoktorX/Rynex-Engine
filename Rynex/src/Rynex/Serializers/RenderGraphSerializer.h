#pragma once

namespace Rynex {
	class RenderGraph;

	class RenderGraphSerializer
	{
	public:
		RenderGraphSerializer();

		bool Serialize(const std::filesystem::path& filepath);
		bool Deserialize(const std::filesystem::path& filepath);

	private:
		Shared<RenderGraph> m_RenderGraph;
	};

}

