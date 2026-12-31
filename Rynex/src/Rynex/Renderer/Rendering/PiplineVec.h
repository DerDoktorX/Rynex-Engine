#pragma once
#include <Rynex/Renderer/API/Buffer.h>
#include <Rynex/Renderer/Rendering/RenderTarget.h>


namespace Rynex {
	
	class RenderTarget;
	class PiplineRenderBase;

	class PiplineSharedBaseVec
	{
	public:
		using Iterator = std::vector<Shared<PiplineRenderBase>>::iterator;
		using ConstIterator = std::vector<Shared<PiplineRenderBase>>::const_iterator;
    // public member methode --------------------------------------------------------------------------------------------------
#if 0
		virtual ~PiplineRefBaseVec() {};
		virtual void Destroy() = 0;
		virtual void ResetFramePipline() = 0;

		virtual Shared<PiplineRenderBase> GetNextPipline() = 0;
		virtual Shared<PiplineRenderBase> GetPipline(uint32_t i, RenderTarget& target) = 0;
		virtual Shared<PiplineRenderBase> GetPipline(uint32_t i, Shared<RenderTarget>& target) = 0;


		virtual uint32_t GetIndexSize() const = 0;
		virtual uint32_t GetPiplineCount() const = 0;


		template<typename N>
		static Shared<PiplineRenderBase> GetPiplineAtType(uint32_t index, std::vector<Shared<PiplineRenderBase>>& vec)
		{
			static_assert(std::is_base_of_v<PiplineRenderBase, N>, "This Func can only be used by types they are Direitif from PiplineRenderBase!");
			Shared<T> pipline = nullptr;
			uint32_t count = vec.size();
			if (index < count)
			{
				pipline = vec.at(index);
			}
			else
			{
				RY_CORE_ASSERT(index == count, "Recusted Index is not next higer Index");
				pipline = CreateShared<N>();
				vec.emplace_back(pipline);
			}
			return pipline;
		}
#else
		PiplineSharedBaseVec();

		virtual ~PiplineSharedBaseVec()
		{
            PiplineSharedBaseVec::Destroy();
		};


		virtual void Destroy()
		{
			m_PiplineIndex = 0u;
			m_PiplineVec.clear();
		}

		virtual void ResetFramePipline();

		virtual void ResetExpectedIndex();

		virtual uint32_t GetIndexSize() const { return m_PiplineIndex; }
		virtual uint32_t GetPiplineCount() const { return m_PiplineVec.size(); }

		virtual Shared<PiplineRenderBase> GetNextPipline() { RY_CORE_NOT_IMPL(); return Shared<PiplineRenderBase>(nullptr); }

		virtual Shared<PiplineRenderBase> GetPipline(uint32_t i, RenderTarget& target) { RY_CORE_NOT_IMPL(); return Shared<PiplineRenderBase>(nullptr);}
		virtual Shared<PiplineRenderBase> GetPipline(uint32_t i, Shared<RenderTarget>& target) { RY_CORE_NOT_IMPL(); return Shared<PiplineRenderBase>(nullptr);}
		void SetValidOutPut(const BufferLayout& layout);
		const BufferLayout& GetValidOutPut() const;

		template<typename T>
		Shared<PiplineRenderBase> GetPiplineType(uint32_t i, RenderTarget& target)
		{
			uint32_t index;

			Shared<PiplineRenderBase> pipline = nullptr;
			if (i < m_PiplineIndex)
			{
				index = i;
				pipline = GetPiplineAtType<T>(index);
			}
			else
			{
				RY_CORE_ASSERT(i == m_PiplineIndex, "Recused Index is not next higher Index");
				index = m_PiplineIndex;
				m_PiplineIndex++;

				pipline = GetPiplineAtType<T>(index);
				target.AddPipline(pipline);
			}



			return pipline;
		}

		template<typename T>
		Shared<PiplineRenderBase> GetPiplineType(uint32_t i)
		{
			uint32_t index;
			Shared<PiplineRenderBase> pipline = nullptr;
			if (i < m_PiplineIndex)
			{
				index = i;
				pipline = GetPiplineAtType<T>(index);
			}
			else
			{
				RY_CORE_ASSERT(i == m_PiplineIndex, "Recused Index is not next higher Index");
				index = m_PiplineIndex;
				m_PiplineIndex++;

				pipline = GetPiplineAtType<T>(index);
			}



			return pipline;
		}

		template<typename T>
		Shared<PiplineRenderBase> GetPiplineType(uint32_t i, Shared<RenderTarget>& target)
		{
			uint32_t index;
			Shared<PiplineRenderBase> pipline = nullptr;
			if (i < m_PiplineIndex)
			{
				index = i;
				pipline = PiplineSharedBaseVec::GetPiplineAtType<T>(index);
			}
			else
			{
				RY_CORE_ASSERT(i == m_PiplineIndex, "Recused Index is not next higher Index");
				index = m_PiplineIndex;
				m_PiplineIndex++;

				pipline = PiplineSharedBaseVec::GetPiplineAtType<T>(index);
				target->AddPipline(pipline);
			}



			return pipline;
		}
#if 1
		template<typename T>
		Shared<PiplineRenderBase>& GetPiplineTypeRef(uint32_t& i)
		{
			Shared<PiplineRenderBase>& pipline = PiplineSharedBaseVec::GetPiplineAtRef(i);
			if(pipline == nullptr)
				pipline = CreateShared<T>();
			return pipline;

		}

		Shared<PiplineRenderBase>& GetPiplineBaseRef(uint32_t& i)
		{
			if (m_PiplineIndex <= i)
			{
				i = m_PiplineIndex;
				m_PiplineIndex++;
			}
			RY_CORE_ASSERT(i < m_PiplineIndex, "expect Index to by smaller then index");
			Shared<PiplineRenderBase>& pipline = PiplineSharedBaseVec::GetPiplineAtRef(i);
			return pipline;
		}
#endif

		template<typename T>
		Shared<PiplineRenderBase> GetNextPiplineType()
		{
			uint32_t index = m_PiplineIndex;
			Shared<PiplineRenderBase> pipline = PiplineSharedBaseVec::GetPiplineAtType<T>(index);
			m_PiplineIndex++;

			return pipline;
		}

		Iterator begin() noexcept
		{
			return m_PiplineVec.begin();
		}

		Iterator end() noexcept
		{
			const Iterator itBegin = m_PiplineVec.begin();
			return itBegin + m_PiplineIndex;
		}


		ConstIterator begin() const noexcept
		{
			return m_PiplineVec.begin();
		}

		ConstIterator end() const noexcept
		{
			const ConstIterator itBegin = m_PiplineVec.begin();
			return itBegin + m_PiplineIndex;
		}

	    Shared<PiplineRenderBase>* GetData()
		{
		    return m_PiplineVec.data();
		}

	    const Shared<PiplineRenderBase>* GetData() const
		{
		    return m_PiplineVec.data();
		}
	private:
		template<typename T>
		Shared<PiplineRenderBase> GetPiplineAtType(const uint32_t index)
		{
			Shared<PiplineRenderBase> pipline = nullptr;
			const uint32_t count = m_PiplineVec.size();
			if (index < count)
			{
				pipline = m_PiplineVec.at(index);
			}
			else
			{
				RY_CORE_ASSERT(index == count, "Requested Index is not next higher Index");
				pipline = CreateShared<T>();
				m_PiplineVec.emplace_back(pipline);
			}
			return pipline;
		}

		Shared<PiplineRenderBase>& GetPiplineAtRef(uint32_t index)
		{
			const uint32_t count = m_PiplineVec.size();
			if (count <= index)
			{
				RY_CORE_ASSERT(index == count, "Requested Index is not next higher Index");
				m_PiplineVec.emplace_back(nullptr);
			}
			Shared<PiplineRenderBase>& pipline = m_PiplineVec.at(index);
			return pipline;
		}

		virtual Shared<PiplineRenderBase> GetPiplineRef(uint32_t i) { RY_CORE_NOT_IMPL(); return Shared<PiplineRenderBase>(nullptr); }
		virtual Shared<PiplineRenderBase> GetPipline(uint32_t i) { RY_CORE_NOT_IMPL(); return Shared<PiplineRenderBase>(nullptr); }


	protected:
		BufferLayout m_OutPutLayout;
	protected:
		uint32_t m_PiplineIndex;
		std::vector<Shared<PiplineRenderBase>> m_PiplineVec;
#endif
	};

	template<typename T>
	class PiplineRefVec : public PiplineSharedBaseVec
	{
	public:
		PiplineRefVec()
			: PiplineSharedBaseVec()
		{
		}

		~PiplineRefVec()
		{
		}




		virtual Shared<PiplineRenderBase> GetPipline(uint32_t i, RenderTarget& target) override
		{
			uint32_t index;
			Shared<PiplineRenderBase> pipline = nullptr;
			if (i < m_PiplineIndex)
			{
				index = i;
				pipline = GetPiplineAt(index);
			}
			else
			{
				RY_CORE_ASSERT(i == m_PiplineIndex, "Requested Index is not next higher Index");
				index = m_PiplineIndex;
				m_PiplineIndex++;

				pipline = GetPiplineAt(index);
				target.AddPipline(pipline);
			}


			return pipline;
		}

		virtual Shared<PiplineRenderBase> GetPipline(uint32_t i, Shared<RenderTarget>& target) override
		{
			uint32_t index;
			Shared<PiplineRenderBase> pipline = nullptr;
			if (i < m_PiplineIndex)
			{
				index = i;
				pipline = GetPiplineAt(index);
			}
			else
			{
				RY_CORE_ASSERT(i == m_PiplineIndex, "Requested Index is not next higher Index");
				index = m_PiplineIndex;
				m_PiplineIndex++;

				pipline = GetPiplineAt(index);
				target->AddPipline(pipline);
			}



			return pipline;
		}



		virtual Shared<PiplineRenderBase> GetNextPipline() override
		{
			Shared<PiplineRenderBase> pipline = GetPiplineAt(m_PiplineIndex);
			m_PiplineIndex++;

			return pipline;
		}
	private:
		Shared<PiplineRenderBase> GetPiplineAt(uint32_t index)
		{
			Shared<PiplineRenderBase> pipline = nullptr;
			uint32_t count = m_PiplineVec.size();
			if (index < count)
			{
				pipline = m_PiplineVec.at(index);
			}
			else
			{
				RY_CORE_ASSERT(index == count, "Requested Index is not next higher Index");
				pipline = CreateShared<T>();
				m_PiplineVec.emplace_back(pipline);
			}
			return pipline;
		}
	};

#if 0
	template<typename ...Args>
	class PiplineDataPackedBaseVec 
	{
	public:
		using Piplines = typename std::variant<typename ...Args>;
		using Iterator = typename std::vector<typename Piplines>::iterator;
		using ConstIterator = typename std::vector<typename Piplines>::const_iterator;
	public:
#if 0
		virtual ~PiplineRefBaseVec() {};
		virtual void Destroy() = 0;
		virtual void ResetFramePipline() = 0;

		virtual Ref<PiplineRenderBase> GetNextPipline() = 0;
		virtual Ref<PiplineRenderBase> GetPipline(uint32_t i, RenderTarget& target) = 0;
		virtual Ref<PiplineRenderBase> GetPipline(uint32_t i, Ref<RenderTarget>& target) = 0;


		virtual uint32_t GetIndexSize() const = 0;
		virtual uint32_t GetPiplineCount() const = 0;


		template<typename N>
		static Ref<PiplineRenderBase> GetPiplineAtType(uint32_t index, std::vector<Ref<PiplineRenderBase>>& vec)
		{
			static_assert(std::is_base_of_v<PiplineRenderBase, N>, "This Func can only be used by types they are Direitif from PiplineRenderBase!");
			Ref<T> pipline = nullptr;
			uint32_t count = vec.size();
			if (index < count)
			{
				pipline = vec.at(index);
			}
			else
			{
				RY_CORE_ASSERT(index == count, "Requested Index is not next higher Index");
				pipline = CreateShared<N>();
				vec.emplace_back(pipline);
			}
			return pipline;
		}
#else
		PiplineDataPackedBaseVec()
			: m_PiplineIndex(0u)
			, m_PiplineVec()
			, m_OutPutLayout()
		{
		}

		~PiplineDataPackedBaseVec()
		{
			Destroy();
		};


		void Destroy()
		{
			m_PiplineIndex = 0u;
			m_PiplineVec.clear();
		}

		void ResetFramePipline()
		{
			uint32_t count = m_PiplineVec.size();
			RY_CORE_ASSERT(m_PiplineIndex <= count, "PiplineIndex should be not be greater then the stack at max only equal!");

			for (uint32_t i = 0; i < m_PiplineIndex; i++)
			{
				auto& piplineBase = m_PiplineVec.at(i);
				piplineBase->Clear();
			}
			m_PiplineIndex = 0u;
		}

		void ResetExpextedIndex()
		{
			uint32_t count = m_PiplineVec.size();
			RY_CORE_ASSERT(m_PiplineIndex <= count, "PiplineIndex should be not be greater then the stack at max only equal but equal is also not expected!");

			m_PiplineIndex = 0u;
		}

		uint32_t GetIndexSize() const { return m_PiplineIndex; }
		uint32_t GetPiplineCount() const { return m_PiplineVec.size(); }


		void SetVaildOutPut(const BufferLayout& layout);
		const BufferLayout& GetVaildOutPut() const;

		
		Piplines& GetPipline(uint32_t index)
		{
			if (index < m_PiplineVec.size())
			{
				m_PiplineIndex = m_PiplineVec.size();
				return m_PiplineVec.emplace_back<T>(T());
			}
			else
			{
				return m_PiplineVec.at(index);
			}
			
		}

		Iterator begin() noexcept
		{
			return m_PiplineVec.begin();
		}

		Iterator end() noexcept
		{
			Iterator itBegin = m_PiplineVec.begin();
			itBegin = itBegin + m_PiplineIndex;
			return itBegin;
		}


		ConstIterator begin() const noexcept
		{
			return m_PiplineVec.begin();
		}

		ConstIterator end() const noexcept
		{
			ConstIterator itBegin = m_PiplineVec.begin();
			itBegin = itBegin + m_PiplineIndex;
			return itBegin;
		}
	
	protected:
		BufferLayout m_OutPutLayout;
	protected:
		uint32_t m_PiplineIndex;
		std::vector<Piplines> m_PiplineVec;
#endif
	};

	
#endif
}