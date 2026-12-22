#pragma once
#include <Rynex/Asset/Base/Asset.h>



namespace Rynex {

	enum class DataType : uint8_t
	{

		None = 0,
		Default = 1,
		Btye,							// Single signed 8-bit integer per component. (For GL_RED: [R0, R1, R2, ...])
		Short,							// Single signed 16-bit integer per component. (For GL_RED: [R0(16b), R1(16b), ...])
		
		Int,							// Single signed 32-bit integer per component. (For GL_RED: [R0(32b), R1(32b), ...])
		HalfFloat,						// Single 16-bit half-precision float per component. (For GL_RGB: [R0(16f), G0(16f), B0(16f), R1(16f), ...])
		Float,							// Single 32-bit single-precision float per component. (For GL_RGBA: [R0(32f), G0(32f), B0(32f), A0(32f), ...])
		UnsignedByte,					// Single unsigned 8-bit integer per component. (For GL_RGBA: [R0, G0, B0, A0, R1, G1, ...])
		UnsignedByte_3_3_2,			    // 8 bits total: 3 bits Red, 3 bits Green, 2 bits Blue.  (For GL_RGB: [Byte: 0bRRRGGGBB, ...])
		UnsignedByte_2_3_3_Rev,		    // 8 bits total: Reversed order of 3_3_2.  (For GL_RGB: [Byte: 0bBBGGGRRR, ...])

		UnsignedShort,					// Single unsigned 16-bit integer per component. (For GL_RGB: [R0(16b), G0(16b), R1(16b), ...])
		UnsignedShort_5_6_5,			// 16 bits total: 5 bits Red, 6 bits Green, 5 bits Blue. (For GL_RG: [Short: 0bRRRRRGGGGGGBBBBB, ...] or [{ Byte: 0bRRRRRGGG, Byte: 0bGGGBBBBB }, ... ])
		UnsignedShort_5_6_5_Rev,		// 16 bits total: Reversed order of 5_6_5. (For GL_RGB: [Short: 0bBBBBBGGGGGGRRRRR, ...] or [{ Byte: 0bBBBBBGGG, Byte: 0bGGGRRRRR }, ... ])
		UnsignedShort_4_4_4_4,			// 16 bits total: 4 bits each for Red, Green, Blue, Alpha. (For GL_RGBA: Short: 0bRRRRGGGGBBBBAAAA or [{ Byte: 0bRRRRGGGG, Byte: 0bBBBBAAAA}, ... ])
		UnsignedShort_4_4_4_4_Rev,		// 16 bits total: Reversed order of 4_4_4_4. (For GL_RGBA: Short: 0bAAAABBBBGGGGRRRR or [{ Byte: 0bAAAABBBB, Byte: 0bGGGGRRRR }, ... ])
		UnsignedShort_5_5_5_1,			// 16 bits total: 5 bits each for R,G,B, 1 bit for Alpha.  (For GL_RGBA: Short: 0bRRRRRGGGGGBBBBBA or [{ Byte: 0bRRRRRGGGG, Byte: 0bGBBBBBA }, ... ])
		UnsignedShort_1_5_5_5_Rev,		// 16 bits total: Reversed order of 5_5_5_1 (1 bit Alpha first).. (For GL_RGBA: Short: 0bARRRRRGGGGGBBBBB or [{ Byte: 0bARRRRRGGG, Byte: 0bGGBBBBBA }, ... ])

		UnsignedInt,					// Single signed 32-bit integer per component.. (For GL_RED: [R0(32b), R1(32b), ...])
		UnsignedInt_8_8_8_8,			// 32 bits total: 8 bits each for Red, Green, Blue, Alpha. (Int: 0xRRGGBBAA (in memory: [RR, GG, BB, AA, ... ]))
		UnsignedInt_8_8_8_8_Rev,		// 32 bits total: Reversed component order (often BGRA). (Int: 0xRRGGBBAA (in memory: [AA, BB, GG, RR, ... ]))
		UnsignedInt_10_10_10_2,		    // 32 bits total: 10 bits each for R,G,B, 2 bits for Alpha. (For GL_RGBA: [Int: 0bRRRRRRRRRRGGGGGGGGGGBBBBBBBBBBAA, ...] or [{Byte: 0bRRRRRRRR, Byte: 0bRRGGGGGG, Byte: GGGGBBBB, Byte: BBBBBBAA}, ... ])
		UnsignedInt_2_10_10_10_Rev,	    // 32 bits total: Reversed order (2 bit Alpha, then 10-bit B,G,R). (For GL_RGBA:[Int: 0bAABBBBBBBBBBGGGGGGGGGGRRRRRRRRRR] or [{Byte: 0b AABBBBBB, Byte: 0bBBBBGGGG, Byte: 0bGGGGGGRR, Byte: 0bRRRRRRRR}, ... ])
		
	};

	enum class ShaderDataType : uint8_t
	{
		None = 0, 
		Float, Float2, Float3, Float4, Float3x3, Float4x4,
		Int, Int2, Int3, Int4, Int3x3, Int4x4,
		Uint, Uint2, Uint3, Uint4, Uint3x3, Uint4x4,
		Texture,
		Texture2D,
		TextureCube,
		TextureArray,

	};
	

	enum class BufferDataUsage : uint8_t
	{
		None = 0,
		DynamicDraw,
		StaticDraw,
	};

	using SDT = ShaderDataType;
	using BDU = BufferDataUsage;

	enum class ShaderResourceType;


	enum class BufferType : uint8_t
	{
		None = 0,

		Uniform, Vertex, Index,
		ShaderStorage,
		DrawIndirect
	};
    using BufferFlagGPU = uint8_t;
	namespace BufferFlag {

	    /**
         * [OpenGL Definition]:
         * @GL_DYNAMIC_STORAGE_BIT == @Dynamic
         * The contents of the data store may be updated after creation through calls to @SetData [glBufferSubData].
         * If this bit is not set, the buffer content may not be directly updated by the client.
         * The data argument may be used to specify the initial content of the buffer's data store regardless of the presence of the @Dynamic [GL_DYNAMIC_STORAGE_BIT].
         * Regardless of the presence of this bit, buffers may always be updated with server-side calls such as @AddCopyData [glCopyBufferSubData] and [glClearBufferSubData].
	     *
	     * @GL_MAP_READ_BIT == @Read
         * The data store may be mapped by the client for read access and a pointer in the client's address space obtained that may be read from.
         *
	     * @GL_MAP_WRITE_BIT == @Write
         * The data store may be mapped by the client for write access and a pointer in the client's address space obtained that may be written through.
         *
	     * @GL_MAP_PERSISTENT_BIT == @Persistence
         * The client may request that the server read from or write to the buffer while it is mapped.
         * The client's pointer to the data store remains valid so long as the data store is mapped, even during execution of drawing or dispatch commands.
         *
	     * @GL_MAP_COHERENT_BIT == @Coherent
         * Shared access to buffers that are simultaneously mapped for client access and are used by the server will be coherent, so long as that mapping is
         * performed using [glMapBufferRange]. That is, data written to the store by either the client or server will be immediately visible to the other
         * with no further action taken by the application. In particular,
         *    - If @Coherent [GL_MAP_COHERENT_BIT] is not set and the client performs a write followed by a call to the [glMemoryBarrier] command with the
         *      [GL_CLIENT_MAPPED_BUFFER_BARRIER_BIT] set, then in subsequent commands the server will see the writes.
         *    - If @Coherent [GL_MAP_COHERENT_BIT] is set and the client performs a write, then in subsequent commands the server will see the writes.
         *    - If @Coherent [GL_MAP_COHERENT_BIT] is not set and the server performs a write, the application must call [glMemoryBarrier] with the
         *      [GL_CLIENT_MAPPED_BUFFER_BARRIER_BIT] set and then call @IsTransferd [glFenceSync with GL_SYNC_GPU_COMMANDS_COMPLETE] (or glFinish)].
         *      Then the CPU will see the writes after the sync is complete.
         *    - If @Coherent [GL_MAP_COHERENT_BIT] is set and the server does a write, the app must call @IsTransferd [glFenceSync with GL_SYNC_GPU_COMMANDS_COMPLETE]
         *      (or glFinish)]. Then the CPU will see the writes after the sync is complete.
	     *
	     * @GL_CLIENT_STORAGE_BIT  == @Client
         * When all other criteria for the buffer storage allocation are met, this bit may be used by an implementation to determine whether to use storage
         * that is local to the server or to the client to serve as the backing store for the buffer.
         *
	     * The allowed combinations of flags are subject to certain restrictions. They are as follows:
	     * - If flags contains @Persistence [GL_MAP_PERSISTENT_BIT], it must also contain at least one of @Read [GL_MAP_READ_BIT] or @Write [GL_MAP_WRITE_BIT].
	     * - If flags contains @Coherent [GL_MAP_COHERENT_BIT], it must also contain @Persistence [GL_MAP_PERSISTENT_BIT].
	    */
		enum BufferFlagBit : Rynex::BufferFlagGPU
		{
			None = 0, // None is like Static, like no changes Optimize flag
            Dynamic = BIT(0),
            Read = BIT(1),
			Write = BIT(2),
            Persistence = BIT(3),
            Coherent = BIT(4),
            Client = BIT(5)
		};
		inline static constexpr const size_t COUNT = 7;
	}


	static uint32_t ShaderDataTypeSize(ShaderDataType type)
	{
		uint32_t ellements = 1;
		switch (type)
		{
			case ShaderDataType::Float:			return sizeof(float);
			case ShaderDataType::Float2:		return sizeof(float) * 2u;
			case ShaderDataType::Float3:		return sizeof(float) * 3u;
			case ShaderDataType::Float4:		return sizeof(float) * 4u;
			case ShaderDataType::Float3x3:		return sizeof(float) * 3u * 3u;
			case ShaderDataType::Float4x4:		return sizeof(float) * 4u * 4u;
			case ShaderDataType::Int:			return sizeof(int);
			case ShaderDataType::Int2:			return sizeof(int) * 2u;
			case ShaderDataType::Int3:			return sizeof(int) * 3u;
			case ShaderDataType::Int4:			return sizeof(int) * 4u;
			case ShaderDataType::Int3x3:		return sizeof(int) * 3u * 3u;
			case ShaderDataType::Int4x4:		return sizeof(int) * 4u * 4u;
			case ShaderDataType::Uint:			return sizeof(uint32_t);
			case ShaderDataType::Uint2:			return sizeof(uint32_t) * 2u;
			case ShaderDataType::Uint3:			return sizeof(uint32_t) * 3u;
			case ShaderDataType::Uint4:			return sizeof(uint32_t) * 4u;
			case ShaderDataType::Uint3x3:		return sizeof(uint32_t) * 3u * 3u;
			case ShaderDataType::Uint4x4:		return sizeof(uint32_t) * 4u * 4u;
			default:
				const std::string_view nameType = magic_enum::enum_name(type);
				RY_CORE_ERROR("ShaderDataType {} not defined", nameType.data());
		}
		RY_CORE_ASSERT(false, "Unknown ShaderDataType!");
		return std::numeric_limits<uint32_t>::max();
	};



	struct BufferElement
	{
		std::string m_Name;
		ShaderDataType m_Type;
		bool m_Active;

		uint32_t offset;
		uint32_t m_Size;
		bool m_Normalized;
		uint32_t m_Count;
		
		BufferElement()
			: m_Name("Unknown now"), m_Type(SDT::None), m_Active(false)
			, offset(0u), m_Size(0u), m_Normalized(false), m_Count(0u)
		{
		}

		BufferElement(const BufferElement&) = default;

		BufferElement(const BufferElement& buffer, uint32_t count)
			: m_Name(buffer.m_Name), m_Type(buffer.m_Type), m_Active(buffer.m_Active), m_Size(buffer.m_Size), offset(0u), m_Normalized(buffer.m_Normalized), m_Count(count)
		{
		}

		BufferElement(ShaderDataType type, const std::string& name, bool active = true, uint32_t count = 1u, bool normilized = false)
			: m_Name(name), m_Type(type), m_Active(active), m_Size(ShaderDataTypeSize(type)), offset(0u), m_Normalized(normilized), m_Count(count)
		{
		}

		uint64_t GetHash() const
		{
			const uint64_t hashType = static_cast<uint64_t>(this->m_Type);
			const uint64_t hashActive = this->m_Active ? 1ull : 0ull;

			const uint64_t hashOffset = this->offset;

			const uint64_t hashSize = this->m_Size;
			const uint64_t hashNormalized = this->m_Normalized ? 1ull : 0ull;
			const uint64_t hashCount = this->m_Count;

			uint64_t hash = 0;
			hash += 1 * hashType;
			hash += 2 * hashActive;
			hash += 3 * hashOffset;

			hash += 4 * hashSize;
			hash += 5 * hashNormalized;
			hash += 6 * hashCount;

			return hash;
		}
		
		
		uint32_t GetCompontsCount() const
		{
			switch (m_Type)
			{
			case ShaderDataType::Float:			return 1;
			case ShaderDataType::Float2:		return 2;
			case ShaderDataType::Float3:		return 3;
			case ShaderDataType::Float4:		return 4;
			case ShaderDataType::Float3x3:		return 3 * 3;
			case ShaderDataType::Float4x4:		return 4 * 4;
			case ShaderDataType::Int:			return 1;
			case ShaderDataType::Int2:			return 2;
			case ShaderDataType::Int3:			return 3;
			case ShaderDataType::Int4:			return 4;
			case ShaderDataType::Int3x3:		return 3 * 3;
			case ShaderDataType::Int4x4:		return 4 * 4;
			case ShaderDataType::Uint:			return 4;
			case ShaderDataType::Uint2:			return 4;
			case ShaderDataType::Uint3:			return 4;
			case ShaderDataType::Uint4:			return 4;
			case ShaderDataType::Uint3x3:		return 4 * 3;
			case ShaderDataType::Uint4x4:		return 4 * 4;
			default:
			    break;
			}
			return 0;
		}

		bool operator==(const BufferElement& elemnet) const
		{
			RY_CORE_ASSERT(this->m_Count == elemnet.m_Count, "Decied If we can left that!");
			bool result =(this->m_Name ==  elemnet.m_Name)
				&& ( this->m_Type == elemnet.m_Type)
				&& ( this->m_Size == elemnet.m_Size)
				&& ( this->m_Count == elemnet.m_Count)
				&& ( this->m_Active ==  elemnet.m_Active);
			RY_CORE_ASSERT(!result || this->GetHash() == elemnet.GetHash());

			return result;
		}
	};

	class BufferLayout
	{
	public:
		BufferLayout()
			: m_Elements()
			, m_HashNumber(0ull)
			, m_Length(0ull)
			, m_BufferCount(0ull)
			, m_Stride(0ull)
			, m_InstanceIncreas(0u)
			, m_EnabelAutoCompress(false)
		{

		}
		
		BufferLayout(const BufferLayout&) = default;

		BufferLayout(const std::initializer_list<BufferElement>& element, uint32_t instanceIncrease = 0u)
			: m_Elements(element)
			, m_HashNumber(0ull)
			, m_Length(0ull)
			, m_BufferCount(0ull)
			, m_Stride(0ull)
			, m_InstanceIncreas(instanceIncrease)
			, m_EnabelAutoCompress(false)
		{
			CaculateOffsetAndStride();
		}

		BufferLayout(const std::vector<BufferElement>& element, uint32_t instanceIncreas = 0u)
			: m_Elements(element)
			, m_HashNumber(0ull)
			, m_Length(0ull)
			, m_BufferCount(0ull)
			, m_Stride(0ull)
			, m_InstanceIncreas(instanceIncreas)
			, m_EnabelAutoCompress(false)
		{
			CaculateOffsetAndStride();
		}

		inline size_t GetStride() const { return m_Stride; }
		inline const std::vector<BufferElement>& GetElements() const { return m_Elements; }

		std::vector<BufferElement>::iterator begin() { return m_Elements.begin(); }
		std::vector<BufferElement>::iterator end() { return m_Elements.end(); }

		std::vector<BufferElement>::const_iterator begin() const { return m_Elements.begin(); }
		std::vector<BufferElement>::const_iterator end() const { return m_Elements.end(); }

		size_t GetLength() const { return m_Length; };
		size_t GetBufferCount() const { return m_BufferCount; };
		bool Empty() const { return m_Elements.empty(); }
		bool AutoCompress() const { return m_EnabelAutoCompress; }
		void SetAutoCompress(bool autoCompres) { m_EnabelAutoCompress = autoCompres;}
		uint32_t GetInstastancIncreas() const { return m_InstanceIncreas; }

	    bool operator==(const BufferElement& element) const
		{
			for(const BufferElement& thisElement : m_Elements)
			{
				if (thisElement == element)
					return true;
			}
			return false;
		}

		bool operator==(const BufferLayout& layoutRight) const
		{
			bool result = true;

			result = m_HashNumber == layoutRight.GetHash();
			return result;
		}

		
		bool operator!=(const BufferLayout& layoutRight) const
		{
			bool result = m_HashNumber != layoutRight.GetHash();
			return result;
		}

		void AddBufferElement(BufferElement& element)
		{
			m_Elements.emplace_back(element);
			CaculateOffsetAndStride();
		}


		BufferElement& operator[](size_t elementIndex)
		{
			return m_Elements[elementIndex];
		}

		const BufferElement& operator[](size_t elementIndex) const
		{
			return m_Elements[elementIndex];
		}
		void Clear()
		{
			m_Elements.clear();
			m_Stride = 0ull;
			m_Length = 0ull;
			m_BufferCount = 0ull;
		}

		Hash64 GetHash() const
		{
			return m_HashNumber;
		}
	private:
		void CaculateOffsetAndStride()
		{
			uint32_t offset = 0u;
			m_Stride = 0ull;
			m_Length = 0ull;
			m_BufferCount = 0ull;
			m_HashNumber = 0ull;
			uint64_t i = 1u;

			for (BufferElement& elements : m_Elements)
			{
				elements.offset = offset;
				m_HashNumber += i * elements.GetHash();
				offset += elements.m_Size;
				m_Stride += elements.m_Size;
				m_Length++;
				m_BufferCount += elements.GetCompontsCount();
				i++;
			}
		}
		
	private:
		std::vector<BufferElement> m_Elements;
		Hash64 m_HashNumber = 0ull;
		size_t m_Length = 0ull;
		size_t m_BufferCount = 0ull;
		size_t m_Stride = 0ull;
		uint32_t m_InstanceIncreas = 0u;
		bool m_EnabelAutoCompress = false;
	};


	class RYNEX_API VertexBuffer : public Asset
	{
	public:
		virtual ~VertexBuffer() {}

	    virtual void SetBufferFlag(BufferFlagGPU flag) = 0;
		virtual bool IsTransferred() = 0;
		virtual void Bind() const = 0;
		virtual void UnBind() const = 0;

		virtual const BufferLayout& GetLayout() const = 0;
		virtual void SetLayout(const BufferLayout & layout) = 0;

		virtual void SetData(const void* data, uint32_t byteSize) = 0;
		virtual void ResizeBuffer(const void* data, uint32_t byteSize) = 0;

		virtual void CopyData(uint32_t fromPoint, uint32_t toPoint, uint32_t byteSize, Shared<VertexBuffer> vb) = 0;
		virtual void AddCopyData(Shared<VertexBuffer> vb) = 0;
		virtual uint32_t GetByteSize() const = 0;
		virtual uint32_t GetRenderID() const = 0;

		static Shared<VertexBuffer> Create(const uint32_t size);
		static Shared<VertexBuffer> Create(const void* vertices, uint32_t size);

		static Shared<VertexBuffer> Create(const void* vertices, uint32_t size, BufferFlagGPU flag);
		static Shared<VertexBuffer> Create(const void* vertices, uint32_t size, BufferFlagGPU flag, const BufferLayout& layout);
	    static Shared<VertexBuffer> Create(Span<const Byte> data, BufferFlagGPU flag, const BufferLayout& layout);
		static Shared<VertexBuffer> CreateAsync(std::vector<uint8_t>&& data, uint32_t size, BufferFlagGPU flag, const BufferLayout& layout);

        static Shared<VertexBuffer> Default();

	    virtual void LoadDataFromGpuToCpu() = 0;
		virtual const std::vector<uint8_t>& GetBufferData() const = 0;
		virtual void FreeCpuBufferData() = 0;
		virtual uint32_t GetVertexCount() const = 0;

		static AssetType GetStaticType() { return AssetType::VertexBuffer; }
		AssetType GetType() const override { return GetStaticType(); }
	};

	class RYNEX_API IndexBuffer : public Asset
	{
	public:
		virtual ~IndexBuffer() {}

		virtual uint32_t GetCount() const = 0;

	    virtual void SetBufferFlag(BufferFlagGPU flag) = 0;
		virtual bool IsTransferred() = 0;
		virtual void Bind() const = 0;
		virtual void UnBind() const = 0;
		
		virtual void SetData(const uint32_t* indices, uint32_t count) = 0;
		virtual void SetData(const uint16_t* indices, uint32_t count) = 0;

		virtual void CopyData(uint32_t fromPoint, uint32_t toPoint, uint32_t byteSize, Shared<IndexBuffer> ib) = 0;
		virtual void AddCopyData(Shared<IndexBuffer> ib) = 0;

	    virtual void LoadDataFromGpuToCpu() = 0;
		virtual const std::vector<uint8_t>& GetBufferData() const = 0;
		virtual void FreeCpuBufferData() = 0;
		virtual uint32_t GetElementByte() const = 0;
		virtual uint32_t GetByteSize() const = 0;
		virtual uint32_t GetRenderID() const = 0;

		static Shared<IndexBuffer> Create(const uint32_t* indices, uint32_t count, BufferFlagGPU flag = BufferFlag::None);
		static Shared<IndexBuffer> Create(const uint16_t* indices, uint32_t count, BufferFlagGPU flag = BufferFlag::None);
		static Shared<IndexBuffer> CreateAsync(std::vector<uint32_t>&& data, uint32_t size, BufferFlagGPU flag = BufferFlag::None);

		static AssetType GetStaticType() { return AssetType::IndexBuffer; }
		AssetType GetType() const override { return GetStaticType(); }

	
		
	};

	class RYNEX_API StorageBuffer : public Asset
	{		
	public:
		static Shared<StorageBuffer> Create(const void* data, uint32_t byteSize, BufferType bufferType, BufferFlagGPU flag);
		static Shared<StorageBuffer> Create(uint32_t byteSize, BufferFlagGPU flag);
		static Shared<StorageBuffer> Create(const void* data, uint32_t byteSize, BufferFlagGPU flag);


		virtual ~StorageBuffer() {}

	    virtual void SetBufferFlag(BufferFlagGPU flag) = 0;
	    virtual void SetBufferFlag(BufferType bufferType, BufferFlagGPU flag) = 0;
		virtual bool IsTransferred() = 0;
		virtual void Bind(uint32_t slot = 0) = 0;
		virtual void UnBind(uint32_t slot) = 0;


		virtual void SetData(const void* data, uint32_t byteSize) = 0;
		virtual void SetData(const void* data, uint32_t offset, uint32_t byteSize) = 0;


		virtual void ResizeBuffer(uint32_t byteSize) = 0;
		virtual void ResizeBuffer(const void* data, uint32_t byteSize) = 0;
		
		virtual uint32_t GetByteSize() const = 0;
		static AssetType GetStaticType() { return AssetType::StorageBuffer; }


		AssetType GetType() const override { return GetStaticType(); }
	};

	struct DrawElementsIndirectCommand
	{
		uint32_t m_IndexCount;
		uint32_t m_InstancesCount;
		uint32_t m_FirstIndex;
		int m_BaseVertex;
		uint32_t m_BaseInstance;

	    DrawElementsIndirectCommand()
	    {
	        Default();
	    }

	    DrawElementsIndirectCommand(const uint32_t indexCount, const uint32_t instancesCount, const uint32_t firstIndex, const int baseVertex, const uint32_t baseInstance)
	        : m_IndexCount(indexCount)
	        , m_InstancesCount(instancesCount)
	        , m_FirstIndex(firstIndex)
	        , m_BaseVertex(baseVertex)
	        , m_BaseInstance(baseInstance)
	    {
	    }

	    DrawElementsIndirectCommand(const DrawElementsIndirectCommand&) = default;

		void Default()
		{
			m_IndexCount = 0u;
			m_InstancesCount = 0u;
			m_FirstIndex = 0u;
			m_BaseVertex = -1;
			m_BaseInstance = 0u;
		}

	    bool IsEmpty() const
		{
		    const DrawElementsIndirectCommand temp;
		    return temp.m_BaseInstance == m_IndexCount
		    && temp.m_InstancesCount == m_InstancesCount
		    && temp.m_FirstIndex == m_FirstIndex
		    && temp.m_BaseVertex == m_BaseVertex
		    && temp.m_BaseInstance == m_BaseInstance;
		}

	    static BufferLayout GetBufferLayout()
	    {
	        BufferLayout layout({
                {SDT::Uint, "IndexCount"},
                {SDT::Uint, "InstancesCount"},
                {SDT::Uint, "FirstIndex"},
                {SDT::Int, "BaseVertex"},
	            {SDT::Uint, "BaseInstance"}
            });
            return layout;
        }
	};

	class RYNEX_API IndirectBuffer : public Asset
	{
	public:
		static Shared<IndirectBuffer> Create(const void* data, uint32_t byteSize);
		static Shared<IndirectBuffer> Create(const DrawElementsIndirectCommand* data, uint32_t count);
		static Shared<IndirectBuffer> Create(uint32_t byteSize);
		static Shared<IndirectBuffer> Create(const void* data, uint32_t byteSize, const BufferLayout& layout);
		static Shared<IndirectBuffer> Create(uint32_t byteSize, const BufferLayout& layout);

		virtual ~IndirectBuffer() {}

        virtual void SetBufferFlag(BufferFlagGPU flag) = 0;
		virtual bool IsTransferred() = 0;
		virtual void Bind() const = 0;
		virtual void UnBind() const = 0;


		virtual void SetData(const void* data, uint32_t byteSize) = 0;

		virtual void ResizeBuffer(uint32_t byteSize) = 0;
		virtual void ResizeBuffer(const void* data, uint32_t byteSize) = 0;
		virtual uint32_t GetStrideSize() = 0;
		virtual uint32_t GetCount() = 0;
		virtual uint32_t GetByteSize() = 0;
		virtual const BufferLayout& GetLayout() const = 0;
		virtual void SetLayout(const BufferLayout& layout) = 0;


		virtual const void* GetDataPtr() const = 0;

		static AssetType GetStaticType() { return AssetType::IndirectBuffer; }
		AssetType GetType() const override { return GetStaticType(); }
	};

	class RYNEX_API UniformBuffer : public Asset
	{
	public:
		virtual ~UniformBuffer() {}


		virtual const BufferLayout& GetLayout() const = 0;
		virtual void SetLayout(const BufferLayout& layout) = 0;
	    virtual void SetBufferFlag(BufferFlagGPU flag) = 0;
		virtual bool IsTransferred() = 0;
		virtual void Bind(uint32_t slot = 15) = 0;
		virtual void UnBind(uint32_t slot) = 0;

		virtual void SetData(const void* data, uint32_t byteSize) = 0;
		virtual void SetData(const void* data, uint32_t offset, uint32_t byteSize) = 0;

	    virtual void SetData(const Span<const Byte> dataBlock) = 0;
	    virtual void SetData(const Span<const Byte> dataBlock, uint32_t offset) = 0;

		virtual uint32_t GetByteSize() const = 0;
		virtual uint32_t GetRenderID() const = 0;


		static Shared<UniformBuffer> Create(uint32_t byteSize);
		static Shared<UniformBuffer> Create(const void* data, uint32_t byteSize);
		static Shared<UniformBuffer> Create(const void* data, uint32_t byteSize, const BufferLayout& layout);
		static Shared<UniformBuffer> Create(const void* data, uint32_t byteSize, const BufferLayout& layout, BufferFlagGPU flag);
		static Shared<UniformBuffer> CreateAsync(std::vector<uint8_t>&& data, const BufferLayout& layout, BufferFlagGPU flag);
		static Shared<UniformBuffer> CreateCopy(const Shared<UniformBuffer>& uniformBuffer);

	    virtual void LoadDataFromGpuToCpu() = 0;
		virtual const std::vector<uint8_t>& GetBufferData() const = 0;
		virtual void FreeCpuBufferData() = 0;

		static AssetType GetStaticType() { return AssetType::UniformBuffer; }
		AssetType GetType() const override { return GetStaticType(); }
	};

	
}

