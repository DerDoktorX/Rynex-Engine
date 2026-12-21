// TestVertexBuffer created in Project Rynex-Rendering on 29/11/2026.
#pragma once
#include <Test/Core/TestApplicationSystem.h>

#include <Rynex/Renderer/API/Buffer.h>
#include <Rynex/Renderer/API/VertexArray.h>

/**
 * Behavior tests for Rynex::VertexBuffer (Rynex/Renderer/API/Buffer.h).
 *
 * The tests do not trust the CPU side state of the buffer alone. Every GPU side action (create, upload, resize, copy, flag change,
 * layout) is verified by reading the data and the state back from the OpenGL driver with the render ID of the buffer:
 *  - buffer content   -> glGetNamedBufferSubData
 *  - buffer state     -> glGetNamedBufferParameteriv, glIsBuffer, GL_ARRAY_BUFFER_BINDING
 *  - format on GPU    -> glGetVertexAttribiv on a Rynex::VertexArray that uses the buffer
 * No shader is needed for that, so there is no inline shader code in this test.
 *
 * The raw OpenGL calls are only compiled in if <glad/glad.h> is reachable for Rynex-Test (see TestVertexBuffer.cpp).
 * Without it the GPU readback tests report SKIPPED instead of failing.
 *
 * Not tested on purpose:
 *  - VertexBuffer::Default(): a static singleton that outlives the OpenGL context of the test window.
 *  - IsTransferd() / FreeBufferData(): not implemented in OpenGLVertexBuffer yet.
 *
 * Tests with the suffix _KnownBug describe the intended behavior, but the current OpenGLVertexBuffer implementation looks like
 * it violates it (found by code review). They are expected to fail until the bug is fixed.
 * Run without them: --gtest_filter=-*_KnownBug
 */
class TestVertexBuffer : public TestApplicationSystem
{
protected:
    using ByteVector = std::vector<uint8_t>;
    using FloatVector = std::vector<float>;
    using VertexBufferRef = Rynex::Shared<Rynex::VertexBuffer>;
    using VertexArrayRef = Rynex::Shared<Rynex::VertexArray>;

    enum class GpuAttributeType : uint8_t
    {
        Unknown = 0u,
        Float,
        Int,
        UnsignedInt
    };

    // State of one vertex attribute as the OpenGL driver reports it.
    struct GpuVertexAttribute
    {
        bool m_Enabled = false;
        bool m_Integer = false;
        bool m_Normalized = false;
        GpuAttributeType m_Type = GpuAttributeType::Unknown;
        int32_t m_ComponentCount = 0;
        int32_t m_Stride = 0;
        int32_t m_RelativeOffset = 0;
        int32_t m_Divisor = 0;
        uint32_t m_BufferRenderID = 0u;
    };

    TestVertexBuffer();
    void SetUp() override;

// --- protected static methode -----------------------------------------------------------------------------------------------
    static FloatVector CreateSequence(uint32_t count, float start);
    static ByteVector FloatsToBytes(const FloatVector& values);
    static FloatVector BytesToFloats(const ByteVector& bytes);

    static Rynex::BufferLayout CreatePositionLayout();
    static Rynex::BufferLayout CreatePositionUvLayout();
    static Rynex::BufferLayout CreateIntFloatLayout();
    static Rynex::BufferLayout CreateInactiveElementLayout();
    static Rynex::BufferLayout CreateScalarLayout();
    static Rynex::BufferLayout CreateInstanceLayout(uint32_t instanceIncrease);

    static VertexBufferRef CreateVertexBuffer(const FloatVector& values, const Rynex::BufferLayout& layout);
    static VertexArrayRef CreateVertexArray(const VertexBufferRef& buffer);


    static void ExpectBufferFloats(const VertexBufferRef& buffer, const FloatVector& expected);
    static void ExpectShadowFloats(const VertexBufferRef& buffer, const FloatVector& expected);

    static GpuVertexAttribute MakeExpectedAttribute(GpuAttributeType type, int32_t componentCount, int32_t relativeOffset, int32_t stride, uint32_t bufferRenderID, int32_t divisor = 0);
    static void ExpectAttribute(uint32_t attributeIndex, const GpuVertexAttribute& expected, const GpuVertexAttribute& actual);

// protected static constexpr ---------------------------------------------------------------------------------------------------
    static constexpr uint32_t s_FloatCount = 9u;    // three vertices with a Float3 position
    static constexpr uint32_t s_VertexCount = 3u;
    static constexpr uint32_t s_ByteSize = 36u;     // 9 floats with 4 bytes each

// protected member variable ----------------------------------------------------------------------------------------------------
    FloatVector m_Vertices;
    FloatVector m_OtherVertices;
    Rynex::BufferLayout m_PositionLayout;
};
