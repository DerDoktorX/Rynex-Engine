#pragma once

namespace Rynex {
	class RenderPipline;

	class RenderPiplineSerializer
	{
	public:
		RenderPiplineSerializer(const Shared<RenderPipline>& renderPipline);

		bool Serlize(const std::filesystem::path& path);
		bool Deserlize(const std::filesystem::path& path);

	private:
		Shared<RenderPipline> m_RenderPipline;

	};

}