#pragma once
// DisplaySize created in Project Rynex-Rendering on 01/01/2027.
#include <rypch.h>
#include <glm/glm.hpp>

namespace Rynex {

    struct DisplaySize
    {
        static constexpr uint32_t s_Count = 4;
        glm::ivec2 m_Size;
        glm::ivec2 m_Offset;

        DisplaySize(const DisplaySize&) = default;
        explicit DisplaySize(DisplaySize&&) = default;
        DisplaySize& operator=(const DisplaySize&) = default;
        DisplaySize& operator=(DisplaySize&&) = default;

        explicit DisplaySize(const glm::ivec2& size)
            : m_Size(size)
            , m_Offset(0, 0)
        {
        }

        explicit DisplaySize(const glm::vec2& size)
            : m_Size(size)
            , m_Offset(0, 0)
        {
        }

        explicit DisplaySize(const glm::uvec2& size)
            : m_Size(size)
            , m_Offset(0, 0)
        {
        }

        explicit DisplaySize(const glm::ivec4& displaySize)
            : m_Size(displaySize.x, displaySize.y)
            , m_Offset(displaySize.z, displaySize.w)
        {
        }

        explicit DisplaySize(const glm::vec4& displaySize)
            : m_Size(displaySize.x, displaySize.y)
            , m_Offset(displaySize.z, displaySize.w)
        {
        }

        explicit DisplaySize(const glm::uvec4& displaySize)
            : m_Size(displaySize.x, displaySize.y)
            , m_Offset(displaySize.z, displaySize.w)
        {
        }

        DisplaySize(const glm::ivec2& size, const glm::ivec2& offset)
            : m_Size(size)
            , m_Offset(offset)
        {
        }

        explicit DisplaySize(const glm::uvec2& size, const glm::uvec2& offset)
            : m_Size(size)
            , m_Offset(offset)
        {
        }

        explicit DisplaySize(const glm::vec2& size, const glm::vec2& offset)
            : m_Size(size)
            , m_Offset(offset)
        {
        }

        explicit DisplaySize(const int withe,const int height)
            : m_Size(withe, height)
            , m_Offset(0, 0)
        {
        }

        explicit DisplaySize(const float withe, const float height)
            : m_Size(withe, height)
            , m_Offset(0, 0)
        {
        }

        explicit DisplaySize(const uint32_t withe, const uint32_t height)
            : m_Size(withe, height)
            , m_Offset(0, 0)
        {
        }

        DisplaySize(const int withe,const int height, const int offsetX, const int offsetY)
            : m_Size(withe, height)
            , m_Offset(offsetX, offsetY)
        {
        }

        explicit DisplaySize(const float withe,const float height, const float offsetX, const float offsetY)
           : m_Size(withe, height)
           , m_Offset(offsetX, offsetY)
        {
        }

        explicit DisplaySize(const uint32_t withe,const uint32_t height, const uint32_t offsetX, const uint32_t offsetY)
           : m_Size(withe, height)
           , m_Offset(offsetX, offsetY)
        {
        }

        constexpr float operator[](const int index) const
        {
            return At(index);
        }

        constexpr float At(const int index) const
        {
            switch (index)
            {
            case 0: return m_Size.x;
            case 1: return m_Size.y;
            case 2: return m_Offset.x;
            case 3: return m_Offset.y;
            default:
                RY_CORE_ASSERT(false, "Invalid index DisplaySize!");
                return 0.0f;
            }
        }

    };

#pragma region BoolCompareOperatorsDisplaySize
    constexpr bool operator==(const DisplaySize& left, const DisplaySize& right)
    {
        bool value = false;
        for (int i = 0; i < DisplaySize::s_Count; i++)
        {
            value = left.At(i) == right.At(i) || value;
        }
        return value;
    }

    constexpr bool operator!=(const DisplaySize& left, const DisplaySize& right)
    {
        bool value = false;
        for (int i = 0; i < DisplaySize::s_Count; i++)
        {
            value = left[i] != right[i] || value;
        }
        return value;
    }
#pragma endregion BoolCompareOperatorsDisplaySize

#pragma region BoolCompareOperatorsDisplaySizeAndIntVec4
    constexpr bool operator==(const DisplaySize& left, const glm::ivec4& right)
    {
        bool value = false;
        for (int i = 0; i < DisplaySize::s_Count; i++)
        {
            value = left[i] == right[i] || value;
        }
        return value;
    }

    constexpr bool operator!=(const DisplaySize& left, const glm::ivec4& right)
    {
        bool value = false;
        for (int i = 0; i < DisplaySize::s_Count; i++)
        {
            value = left[i] != right[i] || value;
        }
        return value;
    }

    constexpr bool operator==( const glm::ivec4& left, const DisplaySize& right)
    {
        bool value = false;
        for (int i = 0; i < DisplaySize::s_Count; i++)
        {
            value = left[i] == right[i] || value;
        }
        return value;
    }

    constexpr bool operator!=( const glm::ivec4& left, const DisplaySize& right)
    {
        bool value = false;
        for (int i = 0; i < DisplaySize::s_Count; i++)
        {
            value = left[i] != right[i] || value;
        }
        return value;
    }
#pragma endregion BoolCompareOperatorsDisplaySizeAndIntVec4

#pragma region BoolCompareOperatorsDisplaySizeAndUintVec4
    constexpr bool operator==(const DisplaySize& left, const glm::uvec4& right)
    {
        bool value = false;
        for (int i = 0; i < DisplaySize::s_Count; i++)
        {
            value = left[i] == right[i] || value;
        }
        return value;
    }

    constexpr bool operator!=(const DisplaySize& left, const glm::uvec4& right)
    {
        bool value = false;
        for (int i = 0; i < DisplaySize::s_Count; i++)
        {
            value = left[i] != right[i] || value;
        }
        return value;
    }

    constexpr bool operator==( const glm::uvec4& left, const DisplaySize& right)
    {
        bool value = false;
        for (int i = 0; i < DisplaySize::s_Count; i++)
        {
            value = left[i] == right[i] || value;
        }
        return value;
    }

    constexpr bool operator!=( const glm::uvec4& left, const DisplaySize& right)
    {
        bool value = false;
        for (int i = 0; i < DisplaySize::s_Count; i++)
        {
            value = left[i] != right[i] || value;
        }
        return value;
    }
#pragma endregion BoolCompareOperatorsDisplaySizeAndUintVec4

}

