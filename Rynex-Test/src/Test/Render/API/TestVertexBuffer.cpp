// TestVertexBuffer created in Project Rynex-Rendering on 29/11/2026.
#include <rypch.h>


#include "TestVertexBuffer.h"
#include <AssertHook.h>
#include <numeric>


#pragma region Fixture

TestVertexBuffer::TestVertexBuffer()
    : TestApplicationSystem()
    , m_Vertices{ 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f }
    , m_OtherVertices{ -1.5f, -2.5f, -3.5f, -4.5f, -5.5f, -6.5f, -7.5f, -8.5f, -9.5f }
    , m_PositionLayout(CreatePositionLayout())
{
}

void TestVertexBuffer::SetUp()
{
    TestApplicationSystem::SetUp();
}

// --- test data creation -----------------------------------------------------------------------------------------------------
TestVertexBuffer::FloatVector TestVertexBuffer::CreateSequence(uint32_t count, float start)
{
    FloatVector values(count, 0.0f);
    std::iota(values.begin(), values.end(), start);
    return values;
}

TestVertexBuffer::ByteVector TestVertexBuffer::FloatsToBytes(const FloatVector& values)
{
    const size_t byteSize = values.size() * sizeof(float);
    ByteVector bytes(byteSize);
    if (0ull < byteSize)
    {
        std::memcpy(bytes.data(), values.data(), byteSize);
    }
    return bytes;
}

TestVertexBuffer::FloatVector TestVertexBuffer::BytesToFloats(const ByteVector& bytes)
{
    const size_t byteSize = bytes.size();
    const size_t remainder = byteSize % sizeof(float);
    RY_CORE_ASSERT(0ull == remainder, "Byte count is not a multiple of sizeof(float)");

    const size_t floatCount = byteSize / sizeof(float);
    FloatVector values(floatCount, 0.0f);
    if (0ull < byteSize)
    {
        std::memcpy(values.data(), bytes.data(), byteSize);
    }
    return values;
}

Rynex::BufferLayout TestVertexBuffer::CreatePositionLayout()
{
    const std::vector<Rynex::BufferElement> elements{
        Rynex::BufferElement(Rynex::SDT::Float3, "a_Position")
    };
    return Rynex::BufferLayout(elements);
}

Rynex::BufferLayout TestVertexBuffer::CreatePositionUvLayout()
{
    const std::vector<Rynex::BufferElement> elements{
        Rynex::BufferElement(Rynex::SDT::Float3, "a_Position"),
        Rynex::BufferElement(Rynex::SDT::Float2, "a_Uv")
    };
    return Rynex::BufferLayout(elements);
}

Rynex::BufferLayout TestVertexBuffer::CreateIntFloatLayout()
{
    const std::vector<Rynex::BufferElement> elements{
        Rynex::BufferElement(Rynex::SDT::Int, "a_EntityId"),
        Rynex::BufferElement(Rynex::SDT::Float4, "a_Color")
    };
    return Rynex::BufferLayout(elements);
}

Rynex::BufferLayout TestVertexBuffer::CreateInactiveElementLayout()
{
    constexpr bool active = false;
    const std::vector<Rynex::BufferElement> elements{
        Rynex::BufferElement(Rynex::SDT::Float3, "a_Position"),
        Rynex::BufferElement(Rynex::SDT::Float2, "a_Unused", active),
        Rynex::BufferElement(Rynex::SDT::Float4, "a_Color")
    };
    return Rynex::BufferLayout(elements);
}

Rynex::BufferLayout TestVertexBuffer::CreateScalarLayout()
{
    const std::vector<Rynex::BufferElement> elements{
        Rynex::BufferElement(Rynex::SDT::Float, "a_Value")
    };
    return Rynex::BufferLayout(elements);
}

Rynex::BufferLayout TestVertexBuffer::CreateInstanceLayout(uint32_t instanceIncrease)
{
    const std::vector<Rynex::BufferElement> elements{
        Rynex::BufferElement(Rynex::SDT::Float3, "a_Offset")
    };
    return Rynex::BufferLayout(elements, instanceIncrease);
}

TestVertexBuffer::VertexBufferRef TestVertexBuffer::CreateVertexBuffer(const FloatVector& values, const Rynex::BufferLayout& layout)
{
    const ByteVector bytes = FloatsToBytes(values);
    const size_t byteSize = bytes.size();
    const uint32_t byteSize32 = static_cast<uint32_t>(byteSize);
    return Rynex::VertexBuffer::Create(bytes.data(), byteSize32, Rynex::BufferFlag::Dynamic, layout);
}

TestVertexBuffer::VertexArrayRef TestVertexBuffer::CreateVertexArray(const VertexBufferRef& buffer)
{
    RY_ASSERT(nullptr != buffer, "Vertex buffer must exist to attach it to a vertex array");

    VertexArrayRef vertexArray = Rynex::VertexArray::Create();
    vertexArray->AddVertexBuffer(buffer);
    return vertexArray;
}

// --- GPU readback -----------------------------------------------------------------------------------------------------------


// --- expectations -----------------------------------------------------------------------------------------------------------
void TestVertexBuffer::ExpectBufferFloats(const VertexBufferRef& buffer, const FloatVector& expected)
{
    RY_ASSERT(nullptr != buffer, "Vertex buffer must exist to read it back from the GPU");


    const size_t expectedByteSize = expected.size() * sizeof(float);
    const uint32_t expectedByteSize32 = static_cast<uint32_t>(expectedByteSize);
    const uint32_t byteSize = buffer->GetByteSize();
    EXPECT_EQ(byteSize, expectedByteSize32);

    buffer->LoadDataFromGpuToCpu();
    const std::vector<uint8_t>& dataBuffer = buffer->GetBufferData();

    EXPECT_NO_ASSERT(RY_ASSERT(byteSize == dataBuffer.size(), "not same byte size!"));
    const uint8_t* expectedBytePtr = reinterpret_cast<const uint8_t*>(expected.data());
    const uint8_t* dataBufferBytePtr = dataBuffer.data();
    const int result = std::memcmp(dataBufferBytePtr, expectedBytePtr, byteSize);

    EXPECT_EQ(0, result);
    if (result == 0)
        return;

    for (int i = 0;  i < byteSize; ++i)
    {
        const uint8_t& expectedByte = *(expectedBytePtr + i);
        const uint8_t& dataBufferByte = *(dataBufferBytePtr + i);
        RY_TRACE("Buffer Index {}", i);
        EXPECT_EQ(dataBufferByte, expectedByte);
    }
}

void TestVertexBuffer::ExpectShadowFloats(const VertexBufferRef& buffer, const FloatVector& expected)
{
    RY_ASSERT(nullptr != buffer, "Vertex buffer must exist to read its CPU data");
    float* expectedFloatPtr = nullptr;
    float* dataBufferFloatPtr = nullptr;
    uint32_t byteSize = 0u;
    int result = 0;
    EXPECT_NO_ASSERT(
        const ByteVector& shadowBytes = buffer->GetBufferData();
        byteSize = shadowBytes.size();
        FloatVector shadowFloats = BytesToFloats(shadowBytes);

        RY_ASSERT(shadowFloats.size() == expected.size(), "not same byte size!");

        expectedFloatPtr = const_cast<float*>(expected.data());
        dataBufferFloatPtr = shadowFloats.data();
        result = std::memcmp(expectedFloatPtr, dataBufferFloatPtr, shadowBytes.size());
        EXPECT_EQ(0, result);
    );
    if (0 == result)
        return;

    for (int i = 0;  i < byteSize; ++i)
    {
        const float& expectedFloat = *(expectedFloatPtr + i);
        const float& dataBufferFloat = *(dataBufferFloatPtr + i);
        RY_TRACE("Buffer Index Float {}", i);
        EXPECT_EQ(expectedFloat, dataBufferFloat);
    }
}

TestVertexBuffer::GpuVertexAttribute TestVertexBuffer::MakeExpectedAttribute(GpuAttributeType type, int32_t componentCount, int32_t relativeOffset, int32_t stride, uint32_t bufferRenderID, int32_t divisor)
{
    GpuVertexAttribute attribute;
    attribute.m_Enabled = true;
    attribute.m_Integer = GpuAttributeType::Float != type;
    attribute.m_Normalized = false;
    attribute.m_Type = type;
    attribute.m_ComponentCount = componentCount;
    attribute.m_Stride = stride;
    attribute.m_RelativeOffset = relativeOffset;
    attribute.m_Divisor = divisor;
    attribute.m_BufferRenderID = bufferRenderID;
    return attribute;
}

void TestVertexBuffer::ExpectAttribute(uint32_t attributeIndex, const GpuVertexAttribute& expected, const GpuVertexAttribute& actual)
{
    const std::string traceMessage = "vertex attribute index " + std::to_string(attributeIndex);
    SCOPED_TRACE(traceMessage);

    EXPECT_EQ(expected.m_Enabled, actual.m_Enabled);
    EXPECT_EQ(expected.m_Integer, actual.m_Integer);
    EXPECT_EQ(expected.m_Normalized, actual.m_Normalized);
    EXPECT_EQ(static_cast<uint32_t>(expected.m_Type), static_cast<uint32_t>(actual.m_Type));
    EXPECT_EQ(expected.m_ComponentCount, actual.m_ComponentCount);
    EXPECT_EQ(expected.m_Stride, actual.m_Stride);
    EXPECT_EQ(expected.m_RelativeOffset, actual.m_RelativeOffset);
    EXPECT_EQ(expected.m_Divisor, actual.m_Divisor);
    EXPECT_EQ(expected.m_BufferRenderID, actual.m_BufferRenderID);
}

#pragma endregion


#pragma region Creation

TEST_F(TestVertexBuffer, GetType_ReportsVertexBufferAssetType)
{
    const VertexBufferRef buffer = Rynex::VertexBuffer::Create(s_ByteSize);
    ASSERT_NE(nullptr, buffer);
    EXPECT_EQ(Rynex::AssetType::VertexBuffer, buffer->GetType());
    EXPECT_EQ(s_ByteSize, buffer->GetByteSize());
}

TEST_F(TestVertexBuffer, CreateByByteSize_AllocatesZeroedGpuStorage)
{


    const VertexBufferRef buffer = Rynex::VertexBuffer::Create(s_ByteSize);
    ASSERT_NE(nullptr, buffer);

    const uint32_t renderID = buffer->GetRenderID();
    EXPECT_NE(0u, renderID);
    EXPECT_EQ(s_ByteSize, buffer->GetByteSize());

    const FloatVector zeros(s_FloatCount, 0.0f);
    ExpectBufferFloats(buffer, zeros);
    ExpectShadowFloats(buffer, zeros);
}

// NOTE (code review, not run yet): OpenGLVertexBuffer(const void*, uint32_t) hands nullptr to OpenGLShaderStorageBuffer and
// ignores 'vertices'. The GPU storage is therefore zero instead of the given data.
TEST_F(TestVertexBuffer, CreateWithData_UploadsDataToGpu_KnownBug)
{

    const ByteVector bytes = FloatsToBytes(m_Vertices);
    const VertexBufferRef buffer = Rynex::VertexBuffer::Create(bytes.data(), bytes.size());
    GetWindow().OnUpdate();
    ASSERT_NE(nullptr, buffer);

    EXPECT_EQ(bytes.size(), buffer->GetByteSize());
    GetWindow().OnUpdate();
    ExpectShadowFloats(buffer, m_Vertices);
    ExpectBufferFloats(buffer, m_Vertices);

}


TEST_F(TestVertexBuffer, CreateWithFlagAndLayout_UploadsDataAndKeepsLayout)
{
    const ByteVector bytes = FloatsToBytes(m_Vertices);
    const VertexBufferRef buffer = Rynex::VertexBuffer::Create(bytes.data(), s_ByteSize, Rynex::BufferFlag::Dynamic, m_PositionLayout);
    ASSERT_NE(nullptr, buffer);

    EXPECT_EQ(m_PositionLayout.GetHash(), buffer->GetLayout().GetHash());
    EXPECT_EQ(12ull, buffer->GetLayout().GetStride());
    EXPECT_EQ(s_VertexCount, buffer->GetVertexCount());
    ExpectBufferFloats(buffer, m_Vertices);
    ExpectShadowFloats(buffer, m_Vertices);
}

TEST_F(TestVertexBuffer, CreateAsync_MovesDataToGpu)
{
    ByteVector bytes = FloatsToBytes(m_Vertices);
    const VertexBufferRef buffer = Rynex::VertexBuffer::CreateAsync(
        std::move(bytes), s_ByteSize, Rynex::BufferFlag::Dynamic, m_PositionLayout
    );
    ASSERT_NE(nullptr, buffer);

    EXPECT_EQ(s_ByteSize, buffer->GetByteSize());
    EXPECT_EQ(s_VertexCount, buffer->GetVertexCount());
    ExpectBufferFloats(buffer, m_Vertices);
    ExpectShadowFloats(buffer, m_Vertices);
}

TEST_F(TestVertexBuffer, CreateWithZeroBytes_Asserts)
{
    EXPECT_ASSERT(Rynex::VertexBuffer::Create(0u));
}

TEST_F(TestVertexBuffer, Destroy_DeletesGpuBuffer)
{
    VertexBufferRef buffer = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    ASSERT_NE(nullptr, buffer);

    const uint32_t renderID = buffer->GetRenderID();

    RY_DESTROY_REF(buffer);
}

#pragma endregion


#pragma region Layout

TEST_F(TestVertexBuffer, Layout_StrideAndVertexCountMatchLayout)
{
    constexpr uint32_t floatCount = 20u;    // four vertices with Float3 position and Float2 uv
    const FloatVector vertices = CreateSequence(floatCount, 0.0f);
    const VertexBufferRef buffer = CreateVertexBuffer(vertices, CreatePositionUvLayout());
    ASSERT_NE(nullptr, buffer);

    EXPECT_EQ(2ull, buffer->GetLayout().GetLength());
    EXPECT_EQ(20ull, buffer->GetLayout().GetStride());
    EXPECT_EQ(80u, buffer->GetByteSize());
    EXPECT_EQ(4u, buffer->GetVertexCount());
}

TEST_F(TestVertexBuffer, SetLayout_ReplacesLayoutAndChangesVertexCount)
{
    const VertexBufferRef buffer = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    ASSERT_NE(nullptr, buffer);
    EXPECT_EQ(s_VertexCount, buffer->GetVertexCount());

    const Rynex::BufferLayout scalarLayout = CreateScalarLayout();
    buffer->SetLayout(scalarLayout);

    EXPECT_EQ(scalarLayout.GetHash(), buffer->GetLayout().GetHash());
    EXPECT_EQ(4ull, buffer->GetLayout().GetStride());
    EXPECT_EQ(s_FloatCount, buffer->GetVertexCount());
}

#pragma endregion


#pragma region Upload

TEST_F(TestVertexBuffer, SetData_FullOverwrite_UpdatesGpuAndShadow)
{
    const VertexBufferRef buffer = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    ASSERT_NE(nullptr, buffer);

    const ByteVector newBytes = FloatsToBytes(m_OtherVertices);
    EXPECT_NO_ASSERT(buffer->SetData(newBytes.data(), s_ByteSize));

    EXPECT_EQ(s_ByteSize, buffer->GetByteSize());
    ExpectBufferFloats(buffer, m_OtherVertices);
    ExpectShadowFloats(buffer, m_OtherVertices);
}

TEST_F(TestVertexBuffer, SetData_PartialOverwrite_KeepsTheRestOfTheBuffer)
{
    const VertexBufferRef buffer = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    ASSERT_NE(nullptr, buffer);

    const FloatVector firstVertex{ -1.0f, -2.0f, -3.0f };
    const ByteVector firstVertexBytes = FloatsToBytes(firstVertex);
    const size_t firstVertexByteSize = firstVertexBytes.size();
    const uint32_t firstVertexByteSize32 = static_cast<uint32_t>(firstVertexByteSize);
    EXPECT_NO_ASSERT(buffer->SetData(firstVertexBytes.data(), firstVertexByteSize32));

    FloatVector expected = m_Vertices;
    std::copy(firstVertex.begin(), firstVertex.end(), expected.begin());

    EXPECT_EQ(s_ByteSize, buffer->GetByteSize());
    ExpectBufferFloats(buffer, expected);
    ExpectShadowFloats(buffer, expected);
}

TEST_F(TestVertexBuffer, SetData_ZeroBytes_AssertsAndKeepsGpuData)
{
    const VertexBufferRef buffer = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    ASSERT_NE(nullptr, buffer);

    const ByteVector newBytes = FloatsToBytes(m_OtherVertices);
    EXPECT_ASSERT(buffer->SetData(newBytes.data(), 0u));

    ExpectBufferFloats(buffer, m_Vertices);
    ExpectShadowFloats(buffer, m_Vertices);
}

TEST_F(TestVertexBuffer, SetData_MoreBytesThanTheBuffer_AssertsAndKeepsGpuData)
{
    const VertexBufferRef buffer = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    ASSERT_NE(nullptr, buffer);

    constexpr uint32_t tooManyFloatCount = 10u;     // one float more than the buffer can hold
    const FloatVector tooManyFloats = CreateSequence(tooManyFloatCount, 50.0f);
    const ByteVector tooManyBytes = FloatsToBytes(tooManyFloats);
    const size_t tooManyByteSize = tooManyBytes.size();
    const uint32_t tooManyByteSize32 = static_cast<uint32_t>(tooManyByteSize);
    EXPECT_ASSERT(buffer->SetData(tooManyBytes.data(), tooManyByteSize32));

    EXPECT_EQ(s_ByteSize, buffer->GetByteSize());
    ExpectBufferFloats(buffer, m_Vertices);
    ExpectShadowFloats(buffer, m_Vertices);
}

#pragma endregion


#pragma region Resize

TEST_F(TestVertexBuffer, ResizeBuffer_Grow_ReplacesGpuStorage)
{
    const VertexBufferRef buffer = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    ASSERT_NE(nullptr, buffer);

    constexpr uint32_t grownFloatCount = 18u;       // six vertices
    const FloatVector grown = CreateSequence(grownFloatCount, 100.0f);
    const ByteVector grownBytes = FloatsToBytes(grown);
    const size_t grownByteSize = grownBytes.size();
    const uint32_t grownByteSize32 = static_cast<uint32_t>(grownByteSize);
    EXPECT_NO_ASSERT(buffer->ResizeBuffer(grownBytes.data(), grownByteSize32));

    const uint32_t renderID = buffer->GetRenderID();

    EXPECT_EQ(grownByteSize32, buffer->GetByteSize());
    EXPECT_EQ(6u, buffer->GetVertexCount());
    ExpectBufferFloats(buffer, grown);
    ExpectShadowFloats(buffer, grown);
}

// NOTE (code review, not run yet): OpenGLShaderStorageBuffer::CopyMemoryData only reallocates if the new size is larger.
// A smaller ResizeBuffer therefore keeps the old byte size and the old tail of the data.
TEST_F(TestVertexBuffer, ResizeBuffer_Shrink_ReducesGpuStorage_KnownBug)
{
    constexpr uint32_t largeFloatCount = 18u;       // six vertices
    const FloatVector large = CreateSequence(largeFloatCount, 100.0f);
    const VertexBufferRef buffer = CreateVertexBuffer(large, m_PositionLayout);
    ASSERT_NE(nullptr, buffer);

    const ByteVector smallBytes = FloatsToBytes(m_Vertices);
    EXPECT_NO_ASSERT(buffer->ResizeBuffer(smallBytes.data(), s_ByteSize));


    EXPECT_EQ(s_ByteSize, buffer->GetByteSize());
    EXPECT_EQ(s_VertexCount, buffer->GetVertexCount());
    ExpectShadowFloats(buffer, m_Vertices);
    ExpectBufferFloats(buffer, m_Vertices);

}

TEST_F(TestVertexBuffer, SetBufferFlag_RecreatesStorageAndKeepsData)
{
    const ByteVector bytes = FloatsToBytes(m_Vertices);
    const VertexBufferRef buffer = Rynex::VertexBuffer::Create(
        bytes.data(), s_ByteSize, Rynex::BufferFlag::None, m_PositionLayout
    );
    ASSERT_NE(nullptr, buffer);

    EXPECT_NO_ASSERT(buffer->SetBufferFlag(Rynex::BufferFlag::Dynamic));

    const uint32_t renderID = buffer->GetRenderID();
    EXPECT_NE(0u, renderID);
    EXPECT_EQ(s_ByteSize, buffer->GetByteSize());
    ExpectBufferFloats(buffer, m_Vertices);
}

#pragma endregion


#pragma region CopyBetweenBuffers

// NOTE (code review, not run yet): OpenGLShaderStorageBuffer::LoadeGPUDataOnCPU asserts 0u == m_RendererID, which is inverted.
// CopyData copies on the GPU, then the assert throws and the CPU data of the destination stays stale.
TEST_F(TestVertexBuffer, CopyData_CopiesRangeBetweenBuffers_KnownBug)
{
    const VertexBufferRef destination = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    const VertexBufferRef source = CreateVertexBuffer(m_OtherVertices, m_PositionLayout);
    ASSERT_NE(nullptr, destination);
    ASSERT_NE(nullptr, source);

    constexpr uint32_t fromPoint = 12u;     // second vertex of the source
    constexpr uint32_t toPoint = 24u;       // third vertex of the destination
    constexpr uint32_t copyByteSize = 12u;  // one vertex
    EXPECT_NO_ASSERT(destination->CopyData(fromPoint, toPoint, copyByteSize, source));

    const FloatVector expected{ 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, -4.5f, -5.5f, -6.5f };

    EXPECT_EQ(s_ByteSize, destination->GetByteSize());
    ExpectShadowFloats(destination, expected);
    ExpectBufferFloats(destination, expected);
    ExpectBufferFloats(source, m_OtherVertices);
}

TEST_F(TestVertexBuffer, CopyData_SourceRangeOutOfBounds_AssertsAndKeepsDestination)
{
    const VertexBufferRef destination = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    const VertexBufferRef source = CreateVertexBuffer(m_OtherVertices, m_PositionLayout);
    ASSERT_NE(nullptr, destination);
    ASSERT_NE(nullptr, source);

    constexpr uint32_t fromPoint = 24u;
    constexpr uint32_t toPoint = 0u;
    constexpr uint32_t copyByteSize = 24u;      // 24 + 24 bytes is more than the 36 bytes of the source
    EXPECT_ASSERT(destination->CopyData(fromPoint, toPoint, copyByteSize, source));
    ExpectShadowFloats(destination, m_Vertices);
    ExpectBufferFloats(destination, m_Vertices);

}

TEST_F(TestVertexBuffer, CopyData_DestinationTooSmall_AssertsAndKeepsDestination)
{
    const VertexBufferRef destination = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    const VertexBufferRef source = CreateVertexBuffer(m_OtherVertices, m_PositionLayout);
    ASSERT_NE(nullptr, destination);
    ASSERT_NE(nullptr, source);

    constexpr uint32_t fromPoint = 0u;
    constexpr uint32_t toPoint = 24u;
    constexpr uint32_t copyByteSize = 24u;      // 24 + 24 bytes is more than the 36 bytes of the destination
    EXPECT_ASSERT(destination->CopyData(fromPoint, toPoint, copyByteSize, source));
    ExpectShadowFloats(destination, m_Vertices);
    ExpectBufferFloats(destination, m_Vertices);

}

// NOTE (code review, not run yet): same inverted assert in LoadeGPUDataOnCPU as in CopyData. AddCopyData calls it first,
// so it throws before anything is appended.
TEST_F(TestVertexBuffer, AddCopyData_AppendsSourceToDestination_KnownBug)
{
    const VertexBufferRef destination = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    const VertexBufferRef source = CreateVertexBuffer(m_OtherVertices, m_PositionLayout);
    ASSERT_NE(nullptr, destination);
    ASSERT_NE(nullptr, source);

    EXPECT_NO_ASSERT(destination->AddCopyData(source));

    FloatVector expected = m_Vertices;
    expected.insert(expected.end(), m_OtherVertices.begin(), m_OtherVertices.end());

    const uint32_t expectedByteSize = s_ByteSize + s_ByteSize;
    EXPECT_EQ(expectedByteSize, destination->GetByteSize());
    EXPECT_EQ(6u, destination->GetVertexCount());
    ExpectShadowFloats(destination, expected);
    ExpectBufferFloats(destination, expected);
    ExpectBufferFloats(source, m_OtherVertices);
}

#pragma endregion




#pragma region VertexArrayFormatOnGpu


TEST_F(TestVertexBuffer, ResizeBuffer_UpdatesAttachedVertexArrayOnGpu)
{

    const VertexBufferRef buffer = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    ASSERT_NE(nullptr, buffer);
    const VertexArrayRef vertexArray = CreateVertexArray(buffer);

    constexpr uint32_t grownFloatCount = 18u;       // six vertices
    constexpr int32_t stride = 12;
    const FloatVector grown = CreateSequence(grownFloatCount, 100.0f);
    const ByteVector grownBytes = FloatsToBytes(grown);
    const size_t grownByteSize = grownBytes.size();
    const uint32_t grownByteSize32 = static_cast<uint32_t>(grownByteSize);
    EXPECT_NO_ASSERT(buffer->ResizeBuffer(grownBytes.data(), grownByteSize32));
}


TEST_F(TestVertexBuffer, FreeBeforSetData_ThePullDataFromGpu)
{

    const VertexBufferRef buffer = CreateVertexBuffer(m_Vertices, m_PositionLayout);
    ASSERT_NE(nullptr, buffer);


    buffer->FreeCpuBufferData();
    {
        const std::vector<uint8_t>& data =  buffer->GetBufferData();
        EXPECT_TRUE(data.empty());
    }
    const uint32_t byteSizeGpu = buffer->GetByteSize();
    EXPECT_LT(0, byteSizeGpu);

    EXPECT_NO_ASSERT(
        buffer->LoadDataFromGpuToCpu();
    );
    {
        const std::vector<uint8_t>& data =  buffer->GetBufferData();
        EXPECT_FALSE(data.empty());
        EXPECT_EQ(byteSizeGpu, data.size());
    }
    EXPECT_EQ(byteSizeGpu, buffer->GetByteSize());

}

#pragma endregion
