#pragma once

#include <Rynex/Core/Layer.h>

namespace Rynex{

	class RYNEX_API LayerStack
	{
	public:
		LayerStack();
		~LayerStack();

		void PushLayer(Shared<Layer>& layer);
		void PushOverlay(Shared<Layer>& overlay);
		void PopLayer(Layer* layer);
		void PopOverlay(Layer* overlay);

		std::vector<Shared<Layer>>::iterator begin() { return m_Layers.begin(); }
		std::vector<Shared<Layer>>::iterator end() { return m_Layers.end(); }

		
	private:
		std::vector<Shared<Layer>> m_Layers;
		uint32_t m_LayerIntersertIndex = 0;
	};

}

