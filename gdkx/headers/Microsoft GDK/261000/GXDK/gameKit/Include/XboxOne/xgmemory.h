//-------------------------------------------------------------------------------------------------
// Copyright (C) Microsoft Corporation.  All Rights Reserved.
//
// XG Memory runtime library for Xbox.
//
// XG Memory is an auxiliary runtime graphics library that is used for creating memory layouts
// consisting of a mixture of ESRAM and system memory pages.
//

#pragma once

#include <xg.h>
#include <d3d11_x.h>

#ifndef XG_ASSERT
#include <assert.h>
#define XG_ASSERT assert
#endif

class XGMemoryLayoutEngine;

#define XG_ALL_REMAINING_PAGES (-1)

//--------------------------------------------------------------------------------------------------
// Reference counting base class for XGMemoryLayout and XGMemoryLayoutEngine.
class XGRefCount
{
protected:
    LONG m_RefCount;
    void* m_pData;

    virtual void FinalRelease() { }

public:
    XGRefCount()
        : m_RefCount(1),
        m_pData(nullptr)
    { }

    LONG AddRef()
    {
        return InterlockedIncrement(&m_RefCount);
    }

    LONG Release()
    {
        LONG NewCount = InterlockedDecrement(&m_RefCount);
        if (NewCount == 0)
        {
            FinalRelease();
            delete this;
        }
        return NewCount;
    }

    void SetPrivateData(void* pData) { m_pData = pData; }
    void* GetPrivateData() const { return m_pData; }
};

//--------------------------------------------------------------------------------------------------
// Represents a linked list of free pages, stored as indices in an array. Supports up to 65535 pages
// in the free list.
class XGFreeList
{
private:
    static const USHORT NullIndex = (USHORT)-1;
    USHORT m_MaxPageIndex;
    USHORT* m_pFreeList;
    USHORT m_FirstFreePageIndex;
    USHORT m_FreePageCount;

public:
    XGFreeList()
        : m_pFreeList(nullptr),
        m_MaxPageIndex(0),
        m_FirstFreePageIndex(NullIndex),
        m_FreePageCount(0)
    { }

    bool Initialize(USHORT PageCount)
    {
        if (PageCount == 0)
        {
            return true;
        }

        m_MaxPageIndex = PageCount - 1;
        m_pFreeList = new USHORT[PageCount];
        if (m_pFreeList == nullptr)
        {
            return false;
        }

        Reset();

        return true;
    }

    void Reset()
    {
        if (m_pFreeList != nullptr)
        {
            for (USHORT i = 0; i < m_MaxPageIndex; ++i)
            {
                m_pFreeList[i] = i + 1;
            }
            m_pFreeList[m_MaxPageIndex] = NullIndex;
            m_FirstFreePageIndex = 0;
            m_FreePageCount = m_MaxPageIndex + 1;
        }
        else
        {
            m_FirstFreePageIndex = NullIndex;
            m_FreePageCount = 0;
        }
    }

    void Terminate()
    {
        delete[] m_pFreeList;
        m_pFreeList = nullptr;
        m_FirstFreePageIndex = NullIndex;
        m_MaxPageIndex = 0;
    }

    USHORT GetTotalPageCount() const { return m_MaxPageIndex + 1; }
    USHORT GetFreePageCount() const { return m_FreePageCount; }
    USHORT GetAllocatedPageCount() const { return GetTotalPageCount() - GetFreePageCount(); }

    bool AllocatePage(USHORT* pPageIndex)
    {
        if (m_FirstFreePageIndex == NullIndex)
        {
            XG_ASSERT(m_FreePageCount == 0);
            return false;
        }
        XG_ASSERT(m_FreePageCount > 0);
        const USHORT AllocIndex = m_FirstFreePageIndex;
        XG_ASSERT(AllocIndex <= m_MaxPageIndex);
        *pPageIndex = AllocIndex;
        m_FirstFreePageIndex = m_pFreeList[AllocIndex];
        --m_FreePageCount;
        return true;
    }

    bool AllocatePages(USHORT* pPageIndices, UINT32 PageCount)
    {
        XG_ASSERT(pPageIndices != nullptr && PageCount > 0);
        UINT32 FailCount = 0;
        for (UINT32 i = 0; i < PageCount; ++i)
        {
            bool Success = AllocatePage(&pPageIndices[i]);
            if (!Success)
            {
                FailCount = i;
                break;
            }
        }
        for (UINT32 i = 0; i < FailCount; ++i)
        {
            FreePage(pPageIndices[i]);
        }
        return (FailCount == 0);
    }

    bool FreePage(USHORT PageIndex)
    {
        if (PageIndex > m_MaxPageIndex)
        {
            return false;
        }
        XG_ASSERT(m_FreePageCount < GetTotalPageCount());
        m_pFreeList[PageIndex] = m_FirstFreePageIndex;
        m_FirstFreePageIndex = PageIndex;
        ++m_FreePageCount;
        return true;
    }

    bool FreePages(const USHORT* pPageIndices, UINT32 PageCount)
    {
        XG_ASSERT(pPageIndices != nullptr && PageCount > 0);
        bool Success = true;
        for (UINT32 i = 0; i < PageCount; ++i)
        {
            Success &= FreePage(pPageIndices[i]);
        }
        return Success;
    }
};

enum XG_LAYOUT_PATTERN_TYPE : UINT32
{
    XG_LAYOUT_PATTERN_UNKNOWN = 0,
    XG_LAYOUT_PATTERN_ALL_ESRAM = 1,
    XG_LAYOUT_PATTERN_ALL_SYSTEM = 2,
    XG_LAYOUT_PATTERN_RUN_LENGTH = 3,
    XG_LAYOUT_PATTERN_PRIORITY = 4,
};

struct XGMemoryLayoutMapping
{
    UINT32 StartPageIndex;
    UINT32 PageCount;
    XG_GPU_VIRTUAL_ADDRESS MappingBaseAddress;
    UINT32 EsramPageCount;
};

enum XG_RELINQUISH_MAPPING_FLAGS
{
    XG_RELINQUISH_MAPPING_PRESERVE_ESRAM_PAGES = 1,
    XG_RELINQUISH_MAPPING_PRESERVE_SYSTEM_MEMORY_PAGES = 2,
};

enum XG_COPY_MAPPING_FLAGS
{
    XG_COPY_MAPPING_REPLACE_ESRAM_PAGES = 1,
    XG_COPY_MAPPING_REPLACE_SYSTEM_MEMORY_PAGES = 2,
};

struct XGMemoryPageRange
{
    UINT32 StartIndex;
    UINT32 PageCount;
};

//--------------------------------------------------------------------------------------------------
// Represents a single layout of a virtual address range, mapped to ESRAM and/or system memory pages
// stored within the XGMemoryLayoutEngine.
class XGMemoryLayout : public XGRefCount
{
    friend class XGMemoryLayoutEngine;

private:
    static const UINT32 EsramMappingMask = 0x80000000;
    static const UINT32 FreedMappingMask = 0x40000000;

    // The engine that stores the ESRAM and system page number arrays to use for mapping.
    XGMemoryLayoutEngine* m_pEngine;

    // The base virtual address of this layout's virtual address range.
    void* m_pVirtualAddress;

    // The size of this layout's virtual address range.
    SIZE_T m_SizePages;

    // The current offset within this layout; each mapping increments the current offset.
    SIZE_T m_CurrentOffsetPages;

    // Valid flag. The layout can be invalidated by a failed mapping operation.
    bool m_Valid;

    // Array of page indices in the current mapping. High bit is ESRAM, -1 means no mapping.
    UINT32* m_pMappedIndices;

    // Linked list of free system page indices.
    XGFreeList m_SystemFreePageList;

    // Scratch memory for constructing system page number arrays.
    ULONG_PTR* m_pSystemMappingScratchList;

    // Linked list of free ESRAM page indices.
    XGFreeList m_EsramFreePageList;

    // Scratch memory for constructing ESRAM page number arrays.
    UINT32* m_pEsramMappingScratchList;

    // Scratch memory for constructing page index arrays.
    USHORT* m_pPageIndexScratchList;

    // High water mark for ESRAM usage in this layout:
    UINT32 m_MaxEsramPageUsage;

    // High water mark for system memory usage in this layout:
    UINT32 m_MaxSystemPageUsage;

    // Protected constructor; only XGMemoryLayoutEngine can construct.
    XGMemoryLayout()
        : m_pEngine(nullptr),
        m_pVirtualAddress(nullptr),
        m_SizePages(0),
        m_CurrentOffsetPages(0),
        m_pMappedIndices(nullptr),
        m_pSystemMappingScratchList(nullptr),
        m_pEsramMappingScratchList(nullptr),
        m_pPageIndexScratchList(nullptr),
        m_Valid(false),
        m_MaxEsramPageUsage(0),
        m_MaxSystemPageUsage(0)
    { }

    // Protected initialize method; only XGMemoryLayoutEngine can initialize.
    HRESULT Initialize(
        XGMemoryLayoutEngine* pEngine, 
        const WCHAR* strName,
        SIZE_T SizeBytes, 
        UINT32 SystemPageCount, 
        UINT32 EsramPageCount,
        XG_GPU_VIRTUAL_ADDRESS DesiredVirtualAddress);

public:
    // Returns true if the current layout is valid. Invalid layouts are the result of a mapping
    // failure.
    bool IsValid() const { return m_Valid; }

    // Returns the base GPU virtual address of this layout.
    void* GetBaseAddress() const { return m_pVirtualAddress; }
    XG_GPU_VIRTUAL_ADDRESS GetGpuBaseAddress() const { return (XG_GPU_VIRTUAL_ADDRESS)GetBaseAddress(); }

    // Returns the current GPU virtual address of this layout as it is being constructed.
    // Calls to the Map* APIs below will increment the current address.
    void* GetCurrentAddress() const 
    { 
        return (void*)((BYTE*)m_pVirtualAddress + (m_CurrentOffsetPages << XG_GPU_PAGE_SIZE_SHIFT)); 
    }
    XG_GPU_VIRTUAL_ADDRESS GetGpuCurrentAddress() const { return (XG_GPU_VIRTUAL_ADDRESS)GetCurrentAddress(); }

    // Returns the current page offset of this layout as it is being constructed.
    SIZE_T GetCurrentPageOffset() const { return m_CurrentOffsetPages; }

    // Returns the number of unmapped pages remaining in this layout.
    SIZE_T GetPageCountRemaining() const { return m_SizePages - m_CurrentOffsetPages; }

    // Returns the number of pages in the layout.
    SIZE_T GetPageCount() const { return m_SizePages; }

    // Returns the size of one page in this layout, in bytes.
    SIZE_T GetPageSizeBytes() const { return XG_GPU_PAGE_SIZE_BYTES; }

    // Checks if the layout has virtual address space remaining for a mapping of the given size in pages.
    bool EnsureMappingSize(UINT32 PageCount) const 
    { 
        return (m_CurrentOffsetPages + PageCount <= m_SizePages);
    }

    // Returns the number of free ESRAM pages remaining.
    UINT32 GetFreeEsramPageCount() const { return m_EsramFreePageList.GetFreePageCount(); }

    // Returns the number of free system memory pages remaining.
    UINT32 GetFreeSystemPageCount() const { return m_SystemFreePageList.GetFreePageCount(); }

    // Returns the max number of ESRAM pages in use at the same time in this layout.
    // This number may not correlate with the current free ESRAM page count due to released mappings.
    UINT32 GetMaxUsedEsramPageCount() const { return m_MaxEsramPageUsage; }

    // Returns the max number of system memory pages in use at the same time in this layout.
    // This number may not correlate with the current free system memory page count due to released 
    // mappings.
    UINT32 GetMaxUsedSystemPageCount() const { return m_MaxSystemPageUsage; }

    // Returns a pointer to the XGMemoryLayoutEngine used to create this layout.
    // Increments the reference count of the engine.
    XGMemoryLayoutEngine* GetEngine() const;

public:
    // Creates a new mapping with the given name.
    // For the mapping's virtual address alignment, specify 0 for the default alignment of XG_GPU_PAGE_SIZE_BYTES.
    HRESULT CreateMapping(_In_z_ const WCHAR* strName, 
        _Out_ XGMemoryLayoutMapping* pMapping,
        _In_ UINT32 AlignmentBytes = 0);

    // Relinquishes a previously defined mapping, placing its ESRAM and system pages back on the free
    // lists. Note that this does not unmap the pages; the pages are recycled for use in creating
    // future mappings in this layout. Consequently, consider the relinquish of a mapping as a barrier
    // where use of the memory in the relinquished mapping must strictly precede the use of any of the
    // memory in future mappings.
    HRESULT RelinquishMapping(_In_ const XGMemoryLayoutMapping* pMapping, UINT32 Flags);

    // Maps pages using a predefined pattern passed as a byte array.
    // The mapping is created with a specific page count and max ESRAM page count. These counts will
    // adjust the pattern in length and/or ESRAM usage. If the pattern is not large enough to
    // span the entire mapping, then system pages will be used to pad to the end of the mapping.
    // If PageCount is XG_ALL_REMAINING_PAGES, GetPageCountRemaining() is substituted.
    // If EsramPageCount is XG_ALL_REMAINING_PAGES, GetFreeEsramPageCount() is substituted.
    // The mapping result is updated in the pMapping parameter.
    HRESULT MapFromPattern(_Inout_ XGMemoryLayoutMapping* pMapping,
        UINT32 PageCount,
        _In_reads_(PatternSizeBytes) const BYTE* pPattern,
        SIZE_T PatternSizeBytes,
        UINT32 MaxEsramPageCount);

    // Maps pages using a simple arrangement of EsramPageCount ESRAM pages followed by 
    // (PageCount - EsramPageCount) system memory pages.
    // If PageCount is XG_ALL_REMAINING_PAGES, GetPageCountRemaining() is substituted.
    // If EsramPageCount is XG_ALL_REMAINING_PAGES, GetFreeEsramPageCount() is substituted.
    // The mapping result is updated in the pMapping parameter.
    HRESULT MapSimple(_Inout_ XGMemoryLayoutMapping* pMapping,
        UINT32 PageCount,
        UINT32 EsramPageCount);

    // Maps pages using a run length array of tokens. Each token represents a block of ESRAM or
    // system pages (see the EsramToken and SystemToken macros).
    // The mapping is created with a specific page count and max ESRAM page count. These counts will
    // adjust the decoded run length array in length and/or ESRAM usage. If the decoded run length 
    // array is not large enough to span the entire mapping, then system pages will be used to pad 
    // to the end of the mapping.
    // If PageCount is XG_ALL_REMAINING_PAGES, GetPageCountRemaining() is substituted.
    // If MaxEsramPageCount is XG_ALL_REMAINING_PAGES, GetFreeEsramPageCount() is substituted.
    // The mapping result is updated in the pMapping parameter.
    HRESULT MapRunLengthArray(_Inout_ XGMemoryLayoutMapping* pMapping,
        _In_reads_(TokenCount) const USHORT* pTokens, 
        UINT32 TokenCount,
        UINT32 PageCount,
        UINT32 MaxEsramPageCount);

    // Maps pages using a page priority array. Each value in the page priority array corresponds to
    // one page, arranged in virtual address order. Values are user defined, with larger values
    // indicating higher priority.
    // Before the mapping is applied, the max ESRAM page count is translated into a minimum priority
    // value, where any priority values in the array greater than or equal to the minimum priority
    // value are mapped using ESRAM pages. Translating from max ESRAM page count to minimum priority
    // value is an O(n log n) operation on the mapping page count.
    // The mapping is created with a specific page count and max ESRAM page count. These counts will
    // adjust the mapping in length and/or ESRAM usage. If the page priority value array is not 
    // large enough to span the entire mapping, then system pages will be used to pad to the end of 
    // the mapping.
    // If PageCount is XG_ALL_REMAINING_PAGES, GetPageCountRemaining() is substituted.
    // If MaxEsramPageCount is XG_ALL_REMAINING_PAGES, GetFreeEsramPageCount() is substituted.
    // The mapping result is updated in the pMapping parameter.
    HRESULT MapPagePriorityArray(_Inout_ XGMemoryLayoutMapping* pMapping,
        _In_reads_(PagePriorityCount) const UINT32* pPagePriorityValues,
        UINT32 PagePriorityCount,
        UINT32 PageCount,
        UINT32 MaxEsramPageCount);

    // Returns a set of page ranges within the mapping that are mapped to ESRAM pages. The number
    // of range structs in the array is provided in pRangeCount, and the output number of page ranges
    // with valid contents is returned via pRangeCount.
    // If the page range array is of insufficient size to describe all of the ESRAM ranges, then
    // this method will return E_INVALIDARG.
    HRESULT GetEsramPageRanges(_In_ const XGMemoryLayoutMapping* pMapping,
        _Out_writes_(*pRangeCount) XGMemoryPageRange* pRanges, 
        _Inout_ UINT32* pRangeCount);

    // Copies a source mapping into a destination mapping, with the optional ability to replace
    // ESRAM page mappings in the source mapping with newly allocated system memory pages in the 
    // destination mapping.
    HRESULT CopyMapping(_In_ XGMemoryLayoutMapping* pDestMapping,
        _In_ const XGMemoryLayoutMapping* pSourceMapping,
        UINT32 Flags );

    // Resets the layout. This will decommit all pages from the virtual address range, return
    // all ESRAM and system memory pages to the free lists, and invalidate all mappings made upon
    // this layout.
    // Take care to ensure that the layout is not in use by the GPU before calling Reset().
    HRESULT Reset();

private:
    bool CanContinueMapping(_In_ XGMemoryLayoutMapping* pMapping)
    {
        return (pMapping->StartPageIndex + pMapping->PageCount) == m_CurrentOffsetPages;
    }

    // Maps a number of ESRAM pages to the current virtual address in the layout.
    // A page count of XG_ALL_REMAINING_PAGES will attempt to map all remaining virtual address 
    // space in the layout to ESRAM.
    HRESULT MapEsramPages(UINT32 PageCount);
    HRESULT MapEsramPagesRaw(UINT32 PageCount, 
        _In_reads_(PageCount) UINT32* pPageNumbers,
        _In_reads_(PageCount) USHORT* pPageIndices);

    // Maps a number of system memory pages to the current virtual address in the layout.
    // A page count of XG_ALL_REMAINING_PAGES will attempt to map all remaining virtual address 
    // space in the layout to system memory.
    HRESULT MapSystemPages(UINT32 PageCount);
    HRESULT MapSystemPagesRaw(UINT32 PageCount, 
        _In_reads_(PageCount) ULONG_PTR* pPageNumbers,
        _In_reads_(PageCount) USHORT* pPageIndices);

    // Checks if a given run length array mapping can be created at the current location, with the
    // current number of free pages available. Returns E_OUTOFMEMORY if the mapping would fail, and
    // returns the total number of ESRAM and system memory pages in the mapping in all cases.
    HRESULT CheckRunLengthArray(
        _In_reads_(TokenCount) const USHORT* pTokens, 
        UINT32 TokenCount, 
        _Out_ UINT32* pEsramPageCount, 
        _Out_ UINT32* pSystemPageCount);

    // Checks if a given priority mapping can be created at the current location, with the
    // current number of free pages available. Returns E_OUTOFMEMORY if the mapping would fail, and
    // returns the total number of ESRAM and system memory pages in the mapping in all cases.
    HRESULT CheckPriorityPageList(
        _In_reads_(PageCount) const UINT32* pPagePriorities, 
        UINT32 PageCount, 
        UINT32 MinPriorityForEsram, 
        _Out_ UINT32* pEsramPageCount, 
        _Out_ UINT32* pSystemPageCount);

    // Searches for the min priority value required to use no more than the given amount of ESRAM
    // pages in a priority mapping. This method runs in O(n log n) time.
    HRESULT SearchPriorityPageListForEsramUsage(
        _In_reads_(PageCount) const UINT32* pPagePriorities, 
        UINT32 PageCount, 
        UINT32 EsramPageCount,
        _Out_ UINT32* pMinPriorityForEsram);

    // Maps the given priority mapping to the current virtual address location. If the mapping fails,
    // then the current state of the layout is invalid.
    HRESULT MapPriorityPageListWithPriorityValue(
        _In_reads_(PageCount) const UINT32* pPagePriorities, 
        UINT32 PageCount, 
        UINT32 MinPriorityForEsram,
        _Out_ UINT32* pEsramPageCount);

private:
    // Page allocate and free methods for ESRAM.
    HRESULT AllocateEsramPages(
        UINT32 PageCount, 
        _Out_writes_(PageCount) UINT32* pPageList, 
        _Out_writes_(PageCount) USHORT* pPageIndexList);
    HRESULT FreeEsramPages(
        UINT32 PageCount, 
        _In_reads_(PageCount) const USHORT* pPageIndexList);

    // Page allocate and free methods for system memory.
    HRESULT AllocateSystemPages(
        UINT32 PageCount, 
        _Out_writes_(PageCount) ULONG_PTR* pPageList, 
        _Out_writes_(PageCount) USHORT* pPageIndexList);
    HRESULT FreeSystemPages(
        UINT32 PageCount, 
        _In_reads_(PageCount) const USHORT* pPageIndexList);

    // Record a mapping into the mapping indices array.
    void RecordMapping(UINT32 StartPageIndex,
        UINT32 PageCount,
        _In_reads_(PageCount) USHORT* pPageIndexList,
        bool IsEsram);

    // Free pages from the mapping indices array. This will mark the freed pages with a bit
    // indicating that the page has been freed for reuse.
    bool FreePages(UINT32 StartPageIndex, UINT32 PageCount, UINT32 Flags);

    // Final release when refcount reaches 0.
    void FinalRelease();
};

//--------------------------------------------------------------------------------------------------
class XGMemoryLayoutEngine : public XGRefCount
{
private:
    // Array of system 64KB page numbers, from AllocateTitlePhysicalPages.
    ULONG_PTR* m_pSystemPages;

    // Number of system pages tracked by this engine.
    UINT32 m_SystemPageCount;

    // True if XGMemoryLayoutEngine allocated the system memory pages.
    bool m_OwnSystemPages;

    // Array of ESRAM 64KB page numbers, each in the range of 0-511.
    UINT32* m_pEsramPages;

    // Number of ESRAM pages tracked by this engine.
    UINT32 m_EsramPageCount;

public:
    XGMemoryLayoutEngine()
        : m_pSystemPages(nullptr),
        m_SystemPageCount(0),
        m_pEsramPages(nullptr),
        m_EsramPageCount(0),
        m_OwnSystemPages(false)
    { }

    ~XGMemoryLayoutEngine()
    {
        FinalRelease();
    }

    // Initializes the XGMemoryLayoutEngine with system and ESRAM page counts. Pages will be
    // allocated automatically and freed with the final Release().
    HRESULT InitializeWithPageCounts(
        UINT32 SystemPageCount, 
        UINT32 EsramPageCount, 
        UINT32 EsramPageOffset);

    // Initializes the XGMemoryLayoutEngine with preallocated system and ESRAM page number arrays.
    HRESULT InitializeWithPageArrays(
        _In_reads_(SystemPageCount) const ULONG_PTR* pSystemPageList,
        UINT32 SystemPageCount,
        _In_reads_(EsramPageCount) const UINT32* pEsramPageList,
        UINT32 EsramPageCount);

    // Creates a new memory layout with a given name and size.
    // Pass 0 for the desired virtual address to automatically assign a virtual address.
    HRESULT CreateMemoryLayout(
        _In_z_ const WCHAR* strName,
        SIZE_T LayoutSizeBytes,
        XG_GPU_VIRTUAL_ADDRESS DesiredVirtualAddress,
        _Out_ XGMemoryLayout** ppLayout);

    // Returns the number of ESRAM pages tracked by this XGMemoryLayoutEngine.
    UINT32 GetEsramPageCount() const { return m_EsramPageCount; }

    // Returns the number of system memory pages tracked by this XGMemoryLayoutEngine.
    UINT32 GetSystemPageCount() const { return m_SystemPageCount; }

    // Returns an ESRAM page number by page index.
    UINT32 GetEsramPageNumber(UINT32 Index) const 
    { 
        XG_ASSERT(Index < m_EsramPageCount); 
        return m_pEsramPages[Index]; 
    }

    // Returns a system memory page number by page index.
    ULONG_PTR GetSystemPageNumber(UINT32 Index) const
    {
        XG_ASSERT(Index < m_SystemPageCount);
        return m_pSystemPages[Index];
    }

private:
    // Final release when refcount reaches 0.
    void FinalRelease();
};

#define XGEsramToken(x) ((USHORT)(0x8000 | ((x) & 0x7fff)))
#define XGSystemToken(x) ((USHORT)((x) & 0x7fff))

#include "xgmemory.inl"
