#pragma once
#include <Rynex/Renderer/Mesh/MeshSingle.h>
#include <Rynex/Renderer/PiplineObjects/Piplines/PiplineBase.h>

namespace Rynex{


	class RenderPiplineManger
	{
	public:
		RenderPiplineManger();
		~RenderPiplineManger();
		void Destroy();
		void Clear();
		void ResetPipline();

		Shared<PiplineRenderBase> GetRenderPipline(const Shared<MeshSingle>& meshSingle, const Shared<Material>& materiel);
		Shared<PiplineRenderBase> CreateRenderPipline(const Shared<MeshSingle>& meshSingle, const Shared<Material>& materiel);
		Shared<PiplineRenderBase> DestroyRenderPipline(const Shared<MeshSingle>& meshSingle, const Shared<Material>& materiel);


	private:
		std::vector<Weak<PiplineRenderBase>> m_PiplineRender;
		bool m_Sorted;
	};


}


