#pragma once
// InterfaceBase created in Project Rynex-Rendering on 01/11/2026.
#include <rypch.h>
#include <Rynex/Renderer/DrawList/DrawListTypes.h>


namespace Rynex {


    template<typename SectionType>
    class InterfaceBase
    {
    public:
        using Unit = uint32_t;
        using Section = SectionType;
    // public member operator --------------------------------------------------------------------------------------------------
        InterfaceBase()
            : m_SectionPtr(nullptr)
        {
        }


        // methods to control sectionPtr
        void BindSection(Section* sectionPtr)
        {
            m_SectionPtr = sectionPtr;
        }

        Section* GetSection() const
        {
            return m_SectionPtr;
        }


        void ClearStorage()
        {
            Section& section = Current();
            section = Section{};
        }
    protected:
        Section& Current()
        {
            RY_CORE_ASSERT(nullptr != m_SectionPtr, "Section is nullptr");
            return *m_SectionPtr;
        }

        const Section& Current() const
        {
            RY_CORE_ASSERT(nullptr != m_SectionPtr, "Section is nullptr");
            return *m_SectionPtr;
        }
    private:
        Section* m_SectionPtr;
    };

    template<typename RefSection>
    class RefInterface : public InterfaceBase<Shared<RefSection>>
    {
    public:
        using Source = Shared<RefSection>;
    // public member methode --------------------------------------------------------------------------------------------------
        DrawSplit HasStorage(const Source& source) const
        {
            Source* sectionPtr = this->GetSection();
            if (nullptr == sectionPtr)
                return DrawSplit::NewDraw;

            const Source& current = *sectionPtr;
            if (current == source)
                return DrawSplit::Same;

            return DrawSplit::NewDraw;
        }

        void SetStorage(const Source& source)
        {
            Source& current = this->Current();
            current = source;
        }

        SectionFill AddStorage(const Source& source)
        {
            static_assert(false, "In RefInterface has no AddStorage implemtion! use SetStorage or ControlSlot<T>.SetOnInterface(source) withe ControlSlot<T>.UploadCacheOnInterface() instead!");
        }

        bool IsSectionPtrEmpty() const
        {
            Source* sectionPtr = this->GetSection();
            return nullptr == sectionPtr;
        }

        bool IsSectionStorageEmpty() const
        {
            const Shared<RefSection>& sectionRef = this->Current();
            return nullptr == sectionRef;
        }

        uint32_t GetSectionStorageCount() const
        {
            return IsSectionStorageEmpty() ? 0u : 1u;
        }


        void ClearSection()
        {
            Source& current = this->Current();
            RY_DESTROY_REF(current);
        }

        static bool IsSourceEmpty(const Source& source)
        {
            return nullptr == source;
        }

        static bool IsSourceEqual(const Source& left, const Source& right)
        {
            return left == right;
        }
    protected:
        Source& GetResource()
        {
            Source& handle = this->Current();
            RY_CORE_ASSERT(nullptr != handle, "the stored resource is nullptr!");
            return handle;
        }

        const Source& GetResource() const
        {
            const Source& handle = this->Current();
            RY_CORE_ASSERT(nullptr != handle, "the stored resource is nullptr!");
            return handle;
        }

        RefSection& Get()
        {
            Source& handle = GetResource();
            return *(handle.get());
        }

        const RefSection& Get() const
        {
            const Source& handle = GetResource();
            return *(handle.get());
        }
    };

}
