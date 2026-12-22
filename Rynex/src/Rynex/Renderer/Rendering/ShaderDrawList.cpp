#include "rypch.h"
#include "ShaderDrawList.h"




namespace Rynex {

    namespace {

       struct SortVariantValidShared
       {

           template<typename T>
           static bool IsSharedValidType(const Shared<T>& ref)
           {
               return nullptr == ref;
           }

           bool operator()(const Shared<StorageBuffer>& shared) const {  return IsSharedValidType(shared); }
           bool operator()(const Shared<BindlessTextureArray>& shared) const {  return IsSharedValidType(shared);  }
           bool operator()(const Shared<Texture>& shared) const { return IsSharedValidType(shared); }

           bool operator()(const Shared<LinkedTextureArray>& shared) const { return IsSharedValidType(shared);  }
           bool operator()(const Shared<UniformBuffer>& shared) const { return IsSharedValidType(shared); }
       };

       struct GetVariantPtrNumber
       {
           template<typename T>
           static uint64_t GetPtrNumber(const Shared<T>& shared)
           {
               T* ptr = shared.get();
               const int64_t ptrValue = reinterpret_cast<int64_t>(ptr);
               return ptrValue;
           }

           uint64_t operator()(const Shared<StorageBuffer>& shared) const {  return GetPtrNumber(shared); }
           uint64_t operator()(const Shared<BindlessTextureArray>& shared) const {  return GetPtrNumber(shared);  }
           uint64_t operator()(const Shared<Texture>& shared) const { return GetPtrNumber(shared); }

           uint64_t operator()(const Shared<LinkedTextureArray>& shared) const { return GetPtrNumber(shared);  }
           uint64_t operator()(const Shared<UniformBuffer>& shared) const { return GetPtrNumber(shared); }
       };

        struct SortTexture
       {
            Shared<Texture>& m_ValueA;

            explicit SortTexture(Shared<Texture>& valueA)
                : m_ValueA(valueA)
            {
            }

            bool operator() (const Shared<Texture>& sharedB) const {  return nullptr != sharedB && nullptr == m_ValueA; }
            bool operator()(const Shared<LinkedTextureArray>& sharedB) const {  return false; }
       };
        struct SortLinkedTextureArray
        {
            Shared<LinkedTextureArray>& m_ValueA;

            explicit SortLinkedTextureArray(Shared<LinkedTextureArray>& valueA)
                 : m_ValueA(valueA)
            {
            }

            bool operator()(const Shared<Texture>& sharedRight) const {  return false; }
            bool operator()(const Shared<LinkedTextureArray>& sharedRight) const { return nullptr != sharedRight && nullptr == m_ValueA; }
        };
        struct SortVariantTexture
        {
            TextureVariants& m_VariantB;

            explicit SortVariantTexture(TextureVariants& variantB)
                : m_VariantB(variantB)
            { }

            bool operator()(Shared<Texture>& sharedRight) const {  return std::visit(SortTexture{ sharedRight }, m_VariantB); }
            bool operator()(Shared<LinkedTextureArray>& sharedRight) const {  return std::visit(SortLinkedTextureArray{ sharedRight }, m_VariantB); }

        };


        struct SortStorageBuffer
        {
            Shared<StorageBuffer>& m_ValueA;

            explicit SortStorageBuffer(Shared<StorageBuffer>& valueA)
                 : m_ValueA(valueA)
            {
            }


            bool operator()(const Shared<StorageBuffer>& sharedRight) const {  return nullptr != sharedRight && nullptr == m_ValueA; }
            bool operator()(const Shared<BindlessTextureArray>& sharedRight) const {  return false; }
        };

        struct SortBindlessTextureArray
        {
            Shared<BindlessTextureArray>& m_ValueA;

            explicit SortBindlessTextureArray(Shared<BindlessTextureArray>& valueA)
                 : m_ValueA(valueA)
            {
            }
            bool operator()(const Shared<StorageBuffer>& sharedRight) const {  return false; }
            bool operator()(const Shared<BindlessTextureArray>& sharedRight) const {  return nullptr != sharedRight && nullptr == m_ValueA; }

        };
        struct SortVariantStorageBuffer
        {
            StorageBufferVarints& m_VariantB;

            explicit SortVariantStorageBuffer(StorageBufferVarints& variantB)
                 : m_VariantB(variantB)
            { }

            bool operator()(Shared<StorageBuffer>& sharedRight) const {  return std::visit(SortStorageBuffer{ sharedRight }, m_VariantB); }
            bool operator()(Shared<BindlessTextureArray>& sharedRight) const {  return std::visit(SortBindlessTextureArray{ sharedRight }, m_VariantB); }

        };
   }

    namespace Utils {
        static bool SortTexture(TextureVariants& variantLeft, TextureVariants& variantRight)
        {
            return std::visit(SortVariantTexture{variantRight }, variantLeft);
        }

        static  bool SortStorageBuffer(StorageBufferVarints& variantLeft, StorageBufferVarints& variantRight)
        {
            return std::visit(SortVariantStorageBuffer{ variantRight }, variantLeft);
        }
    }

    bool BindingShaderLayoutStatic::IsEqualSort(const BindingShaderLayoutStatic& bindingShaderLayoutRight) const
    {
        constexpr size_t sTextureMultyplyer = 1;
        constexpr size_t sUniformMultyplyer = 1;
        constexpr size_t sStorageMultyplyer = 1;
        int eqaul = 0;
        int notEqual = 0;
        for (int i = 0; i < m_BindTextures.size(); i++)
        {
#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS
            const bool isThisValidSSBO = std::visit(SortVariantValidShared{}, this->m_BindStorage[i]);
            // bool isThisValidSSBO = std::visit([](const auto& refThis) { return nullptr == refThis; }, this->m_BindStorage[i]);
            const bool isRightValidSSBO = std::visit(SortVariantValidShared{}, bindingShaderLayoutRight.m_BindStorage[i]);

            if (isThisValidSSBO && isRightValidSSBO)
                continue;
#else
            if (this->m_BindStorage[i] && bindingShaderLayoutRight->m_BindStorage[i])
                continue;
#endif

#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS
            if (this->m_BindTextures[i] == bindingShaderLayoutRight.m_BindTextures[i])
#else
            if (this->m_BindTextures[i] == bindingShaderLayoutRight->m_BindTextures[i])
#endif
                eqaul += sTextureMultyplyer;
            else
                notEqual += sTextureMultyplyer;
        }

        for (int i = 0; i < m_BindUniform.size(); i++)
        {
#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS

            const bool isThisValidShaderStoagBufferObject = std::visit(SortVariantValidShared{}, this->m_BindStorage[i]);
            const bool isRightValidShaderStoagBufferObject = std::visit(SortVariantValidShared{}, bindingShaderLayoutRight.m_BindStorage[i]);

            if (isThisValidShaderStoagBufferObject && isRightValidShaderStoagBufferObject)
                continue;
#else
            if (this->m_BindStorage[i] && bindingShaderLayoutRight->m_BindStorage[i])
                continue;
#endif

            if (this->m_BindUniform[i] == bindingShaderLayoutRight.m_BindUniform[i])
                eqaul += sUniformMultyplyer;
            else
                notEqual += sUniformMultyplyer;
        }

        for (int i = 0; i < m_BindStorage.size(); i++)
        {
#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS
            const int64_t thisPtrShaderStorageBufferObject = std::visit(GetVariantPtrNumber{}, this->m_BindStorage[i]);
            const int64_t rightPtrShaderStorageBufferObject = std::visit(GetVariantPtrNumber{}, bindingShaderLayoutRight.m_BindStorage[i]);

            if (0ull != thisPtrShaderStorageBufferObject && 0ull != rightPtrShaderStorageBufferObject)
                continue;

            if (thisPtrShaderStorageBufferObject == rightPtrShaderStorageBufferObject)
                eqaul += sStorageMultyplyer;
            else
                notEqual += sStorageMultyplyer;
#else
            if (this->m_BindStorage[i] == rigth->m_BindStorage[i])
                eqaul += sUniformMultyplyer;
            else
                notEqual += sUniformMultyplyer;
#endif
        }
        bool result = eqaul > notEqual;
        return result;
    }

    bool BindingShaderLayoutStatic::IsEqualSort(const Shared<BindingShaderLayoutStatic>& right) const
    {
        constexpr size_t sTextureMultyplyer = 1;
        constexpr size_t sUniformMultyplyer = 1;
        constexpr size_t sStorageMultyplyer = 1;
        int eqaul = 0;
        int notEqual = 0;
        for (int i = 0; i < m_BindTextures.size(); i++)
        {
#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS
            bool isthisVaildSSBO = std::visit(SortVariantValidShared{}, this->m_BindStorage[i]);
            bool isRigthVaildSSBO = std::visit(SortVariantValidShared{}, right->m_BindStorage[i]);

            if (isthisVaildSSBO && isRigthVaildSSBO)
                continue;
#else
            if (this->m_BindStorage[i] && right->m_BindStorage[i])
                continue;
#endif

#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS
            if (this->m_BindTextures[i] == right->m_BindTextures[i])
#else
            if (this->m_BindTextures[i] == right->m_BindTextures[i])
#endif
                eqaul += sTextureMultyplyer;
            else
                notEqual += sTextureMultyplyer;
        }

        for (int i = 0; i < m_BindUniform.size(); i++)
        {
#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS

            const bool isThisValidSSBO = std::visit(SortVariantValidShared{}, this->m_BindStorage[i]);
            const bool isRightValidSSBO = std::visit(SortVariantValidShared{}, right->m_BindStorage[i]);

            if (isThisValidSSBO && isRightValidSSBO)
                continue;
#else
            if (this->m_BindStorage[i] && right->m_BindStorage[i])
                continue;
#endif

            if (this->m_BindUniform[i] == right->m_BindUniform[i])
                eqaul += sUniformMultyplyer;
            else
                notEqual += sUniformMultyplyer;
        }

        for (int i = 0; i < m_BindStorage.size(); i++)
        {
#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS
            const int64_t thisPtrSSBO = std::visit(GetVariantPtrNumber{}, this->m_BindStorage[i]);
            const int64_t rightPtrSSBO = std::visit(GetVariantPtrNumber{}, right->m_BindStorage[i]);

            if (thisPtrSSBO != 0ll && rightPtrSSBO != 0ll)
                continue;

            if (thisPtrSSBO == rightPtrSSBO)
                eqaul += sStorageMultyplyer;
            else
                notEqual += sStorageMultyplyer;
#else
            if (this->m_BindStorage[i] == rigth->m_BindStorage[i])
                eqaul += sUniformMultyplyer;
            else
                notEqual += sUniformMultyplyer;
#endif
        }
        const bool result = eqaul > notEqual;
        return result;
    }

    bool BindingShaderLayoutStatic::IsEqualComplete(const Shared<BindingShaderLayoutStatic>& right) const
    {
        constexpr size_t sTextureMultyplyer = 1u;
        constexpr size_t sUniformMultyplyer = 1u;
        constexpr size_t sStorageMultyplyer = 1u;
        int eqaul = 0;
        int notEqual = 0;
        for (int i = 0; i < m_BindTextures.size(); i++)
        {
            if (this->m_BindTextures[i] == right->m_BindTextures[i])
                notEqual += sTextureMultyplyer;
        }

        for (int i = 0; i < m_BindUniform.size(); i++)
        {
            if (this->m_BindUniform[i] != right->m_BindUniform[i])
                notEqual += sUniformMultyplyer;
        }

        for (int i = 0; i < m_BindStorage.size(); i++)
        {
            if (this->m_BindStorage[i] != right->m_BindStorage[i])
                notEqual += sStorageMultyplyer;
        }


        const bool result = 0 == notEqual;
        return result;
    }

    void BindingShaderLayoutStatic::Sort()
    {
#ifdef RY_TEXTURE_VARIANTS
       std::sort(m_BindTextures.begin(), m_BindTextures.end(), Utils::SortTexture);
#else
        std::sort(m_BindTextures.begin(), m_BindTextures.end(), [](Shared<Texture>& a, Shared<Texture>& b) {return nullptr != a && nullptr == b;  });
#endif

#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS
        std::sort(m_BindStorage.begin(), m_BindStorage.end(), Utils::SortStorageBuffer);
#else
        std::sort(m_BindStorage.begin(), m_BindStorage.end(), [](Shared<StorageBuffer>& a, Shared<StorageBuffer>& b) {return nullptr != a && nullptr == b;  });
#endif
        std::sort(m_BindUniform.begin(), m_BindUniform.end(),
                  [](const Shared<UniformBuffer>& a, const Shared<UniformBuffer>& b) -> bool
                  {
                      return nullptr != a && nullptr == b;
                  }
        );
    }

    void BindingShaderLayoutStatic::Clear()
    {
#ifdef RY_TEXTURE_VARIANTS
        for (TextureVariants& texture : m_BindTextures)
        {
            std::visit([](auto& ref) -> void { RY_DESTROY_REF(ref); }, texture);
        }
#else
        for (Shared<Texture>& tex : m_BindTextures)
        {
            RY_DESTROY_REF(tex);
        }
#endif

        for (Shared<UniformBuffer>& uniform : m_BindUniform)
        {
            RY_DESTROY_REF(uniform);
        }
#ifdef RY_SHADER_STORAGE_BUFFER_OBJECT_VARIANTS
        for (StorageBufferVarints& storage : m_BindStorage)
        {
            std::visit([](auto& ref) -> void { RY_DESTROY_REF(ref); }, storage);
        }
#else
        for (Shared<StorageBuffer>& storage : m_BindStorage)
        {
            RY_DESTROY_REF(storage);
        }
#endif
    }

    bool BindingShaderLayoutStatic::IsEmpty()
    {
        for (const TextureVariants& texture : m_BindTextures)
        {
            const bool isNotEmpty = std::visit([](const auto& ref) -> bool {  return nullptr != ref; }, texture);
            if (isNotEmpty)
                return false;
        }

        for (const Shared<UniformBuffer>& uniform : m_BindUniform)
        {
            if (nullptr != uniform)
                return false;
        }

        for (const StorageBufferVarints& texture : m_BindStorage)
        {
            const bool isNotEmpty = std::visit([](const auto& ref) -> bool {  return nullptr != ref; }, texture);
            if (isNotEmpty)
                return false;
        }
        return true;
    }

    ShaderDrawList::ShaderDrawList()
        : m_ShaderProgram(nullptr)
        , m_VAO(nullptr)
        , m_IndicesCount(0u)
        , m_DrawBuffer(nullptr)
        , m_DrawElement()
        , m_BindingLayout()
        , m_RenderMode(0)
    {
    }

    ShaderDrawList::ShaderDrawList(
        const Shared<Shader>& program,
        const Shared<VertexArray>& vao,
        const uint32_t indicesCount,
        const Shared<IndirectBuffer>& drawBuffer,
        const Mesh::PerDrawObject& drawElement,
        const BindingShaderLayoutStatic& bindingLayout,
        const int renderMode
    )
        : m_ShaderProgram(program)
        , m_VAO(vao)
        , m_IndicesCount(indicesCount)
        , m_DrawBuffer(drawBuffer)
        , m_DrawElement(drawElement)
        , m_BindingLayout(bindingLayout)
        , m_RenderMode(renderMode)
    {
    }

    void ShaderDrawList::Sort()
    {
        m_BindingLayout.Sort();
    }

    void ShaderDrawList::Clear()
    {
        RY_DESTROY_REF(m_ShaderProgram);
        RY_DESTROY_REF(m_DrawBuffer);
        RY_DESTROY_REF(m_VAO);
        m_BindingLayout.Clear();
    }

    TextureBindArray& ShaderDrawList::GetBindTexture()
    {
        return m_BindingLayout.m_BindTextures;
    }



    UniformBindArray& ShaderDrawList::GetBindUniform()
    {
        return m_BindingLayout.m_BindUniform;
    }

    StorageBindArray& ShaderDrawList::GetBindStorage()
    {
        return m_BindingLayout.m_BindStorage;
    }

    TextureVariants& ShaderDrawList::GetBindTextureAt(uint32_t index)
    {
        return GetBindTexture().at(index);
    }

    Shared<UniformBuffer>& ShaderDrawList::GetBindUniformAt(uint32_t index)
    {
        return GetBindUniform().at(index);
    }

    StorageBufferVarints& ShaderDrawList::GetBindStorageAt(uint32_t index)
    {
        return GetBindStorage().at(index);
    }



    const TextureBindArray& ShaderDrawList::GetBindTexture() const
    {
        return m_BindingLayout.m_BindTextures;
    }

    const UniformBindArray& ShaderDrawList::GetBindUniform() const
    {
        return m_BindingLayout.m_BindUniform;
    }

    const StorageBindArray& ShaderDrawList::GetBindStorage() const
    {
        return m_BindingLayout.m_BindStorage;
    }

    const TextureVariants& ShaderDrawList::GetBindTextureAt(uint32_t index) const
    {
        return GetBindTexture().at(index);
    }

    const Shared<UniformBuffer>& ShaderDrawList::GetBindUniformAt(uint32_t index) const
    {
        return GetBindUniform().at(index);
    }

    const StorageBufferVarints& ShaderDrawList::GetBindStorageAt(uint32_t index) const
    {
        return GetBindStorage().at(index);
    }

    bool ShaderDrawList::IsEmpty()
    {
        const bool emptyBindingLayout = m_BindingLayout.IsEmpty();
        const bool emptyIndicesCount = 0u == m_IndicesCount;
        const bool emptyDrawBuffer = nullptr == m_DrawBuffer;
        const bool emptyDrawElement = m_DrawElement.IsEmpty();
        const bool emptyRenderMode = 0u == m_RenderMode;
        const bool emptyVertexAttributeObject = nullptr == m_VAO;
        const bool emptyShaderProgram = nullptr == m_ShaderProgram;
        const bool empty = emptyBindingLayout && emptyIndicesCount && emptyDrawBuffer && emptyDrawElement && emptyRenderMode && emptyVertexAttributeObject && emptyShaderProgram;
        return empty;
    }
}
