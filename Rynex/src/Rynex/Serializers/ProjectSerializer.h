#pragma once


namespace Rynex {
	class Project;

	class RYNEX_API ProjectSerializer
	{
	public:
		ProjectSerializer(Shared<Project> project);

		bool Serlize(const std::filesystem::path& filepath);
		bool Deserlize(const std::filesystem::path& filepath);
	
	private:
		Shared<Project> m_Project;
	};

}


