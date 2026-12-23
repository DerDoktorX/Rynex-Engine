#pragma once
// DrawListTypes created in Project Rynex-Rendering on 04/10/2026.
#include <rypch.h>
#include <Rynex/Renderer/CachedRegister/CachedBufferRegister.h>
#include <Rynex/Renderer/Rendering/ShaderDrawList.h>

namespace Rynex {



    // Instance fields an instance record can store (InstanceControl::s_Fields)
    // or that a MaterielControl fills (MaterielControl::s_InstanceFields).
    enum InstanceFieldBits : uint32_t
    {
        InstanceField_None           = 0u,
        InstanceField_MaterialIndex  = BIT(0),
        InstanceField_ParameterIndex = BIT(1),
        InstanceField_TextureIndex   = BIT(2),
        InstanceField_All            = InstanceField_MaterialIndex | InstanceField_ParameterIndex | InstanceField_TextureIndex
    };

    enum class DrawSplit : uint8_t
    {
        None = 0u,
        Same,
        NewCommand,     // only next command, but same draw call. Usually Geometry changes (indirect rendering)
        NewDraw         // new draw call command
    };

    /**
     * @None is state for none state (not expected to use).
     * @SuccessAcquire everything is fine all buffer set.
     * @FailureAcquire failed to acquire a buffer from @CachedBufferRegister.
     * @FailureAccessData failed to access valid data from @Interface. Could be access the buffer from Interface or a valid data buffer.
     */
    enum class RenderResource : uint8_t
    {
        None = 0u,
        SuccessAcquire,
        FailureAcquire,
        FailureAccessData
    };

    enum class SectionFill : uint8_t
    {
        HasRoom = 0u,   // element stored, next Add() fits into the same section
        Full            // element stored, the NEXT Add() needs a new section
    };

    enum ShaderFeatureBits
    {
        ShaderFeatureBits_None = 0,
        ShaderFeatureBits_BaseInstance = BIT(0),
        ShaderFeatureBits_DrawID = BIT(1),
        ShaderFeatureBits_Bindless = BIT(2),
        ShaderFeatureBits_CountDraw = BIT(3),
        ShaderFeatureBits_MultiViewLayer = BIT(4)
    };

    // Everything an InstanceControl may read from the caller for one instance. New field = new member, Add() keeps its shape.
    struct InstanceSource
    {
        const glm::mat4& m_Model;
        uint32_t m_EntityID;
    };

    // One draw call worth of instances. Always inside ONE group, so Bind() of the controls has exactly one state.
    struct DrawChunk
    {
        uint32_t m_Section;
        uint32_t m_FirstInstance;
        uint32_t m_InstanceCount;
    };

    struct NoIndices{ };

    // Measurable per frame counters (FEATURE.md R1).
    struct DrawListStats
    {
        uint32_t m_InstanceCount = 0u;
        uint32_t m_GroupCount = 0u;
        uint32_t m_ChunkCount = 0u;
        uint32_t m_ByteSize = 0u;
    };


    struct GeometryCommandInfo
    {
        uint32_t m_VertexCount;
        uint32_t m_IndexCount;
        uint32_t m_InstanceCount;

        GeometryCommandInfo()
            : m_IndexCount(0u)
            , m_InstanceCount(0u)
        {}
        GeometryCommandInfo(const GeometryCommandInfo&) = default;
        explicit GeometryCommandInfo(const uint32_t indexCount)
            : m_IndexCount(indexCount)
            , m_InstanceCount(0u)
        {}
        GeometryCommandInfo(const uint32_t indexCount, const uint32_t instanceCount)
            : m_IndexCount(indexCount)
            , m_InstanceCount(instanceCount)
        {}
    };

    // True when no bit is set in more than one of the four masks.
    constexpr bool AreMasksDisjoint(const uint64_t first, const uint64_t second, const uint64_t third, const uint64_t fourth)
    {
        const uint64_t firstSecond = first & second;
        const uint64_t firstThird = first & third;
        const uint64_t firstFourth = first & fourth;

        const uint64_t secondThird = second & third;
        const uint64_t secondFourth = second & fourth;
        const uint64_t thirdFourth = third & fourth;




        uint64_t overlap = firstSecond | firstThird;
        overlap |= firstFourth;
        overlap |= secondThird;
        overlap |= secondFourth;
        overlap |= thirdFourth;
        return 0ull == overlap;
    }

    constexpr uint32_t CountBits(const uint64_t slotMask)
    {
        uint32_t count = 0u;
        for (int i = 0; i < 64; i++)
        {
            const uint64_t bitValue = BIT(i);
            if (0 != (slotMask & bitValue))
                count++;
        }
        return count;
    }


}