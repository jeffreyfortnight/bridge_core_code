//-------------------------------------------------------------------------------------------------
// Copyright (C) Microsoft Corporation.  All Rights Reserved.
//
// XG Memory runtime library for Xbox.
//
// This header file contains the inline implementation of the XG memory library.
//

#pragma once

//--------------------------------------------------------------------------------------------------
template<typename T>
inline T XGMin(T A, T B)
{
    return (A < B) ? A : B;
}

//--------------------------------------------------------------------------------------------------
template<typename T>
inline T XGMax(T A, T B)
{
    return (A > B) ? A : B;
}

//--------------------------------------------------------------------------------------------------
template < typename T >
__forceinline
bool XGIsPow2(T v)
{
    return v != T(0) && (v & (v - T(1))) == T(0);
}

//--------------------------------------------------------------------------------------------------
template < typename T, typename M >
__forceinline
T XGNextMultiple(
    T Value,
    M Multiple)
{
    XG_ASSERT(XGIsPow2(Multiple));

    return (Value + T(Multiple - M(1))) & ~T(Multiple - M(1));
}


//--------------------------------------------------------------------------------------------------
inline HRESULT XGMemoryLayoutEngine::InitializeWithPageCounts(UINT32 SystemPageCount, 
                                                              UINT32 EsramPageCount, 
                                                              UINT32 EsramPageOffset)
{
    // Parameter validation:
    XG_ASSERT(m_pEsramPages == nullptr);
    XG_ASSERT(m_pSystemPages == nullptr);

    if (SystemPageCount > 65535)
    {
        return E_INVALIDARG;
    }
    if ((EsramPageOffset + EsramPageCount) > 512)
    {
        return E_INVALIDARG;
    }

    if (SystemPageCount == 0 && EsramPageCount == 0)
    {
        return E_INVALIDARG;
    }

    HRESULT hr = S_OK;
    ULONG_PTR TitlePhysicalPageCount = SystemPageCount;

    // Allocate an ESRAM page number list:
    if (EsramPageCount > 0)
    {
        m_pEsramPages = new UINT32[EsramPageCount];
        if (m_pEsramPages == nullptr)
        {
            hr = E_OUTOFMEMORY;
            goto Cleanup;
        }

        // Fill in the ESRAM page number list with page numbers based on EsramPageOffset:
        for (UINT32 i = 0; i < EsramPageCount; ++i)
        {
            m_pEsramPages[i] = EsramPageOffset + i;
        }
    }

    // Allocate a system memory page number list:
    if (SystemPageCount > 0)
    {
        m_pSystemPages = new ULONG_PTR[SystemPageCount];
        if (m_pSystemPages == nullptr)
        {
            hr = E_OUTOFMEMORY;
            goto Cleanup;
        }

        // Allocate system memory pages:
#if WINAPI_FAMILY_PARTITION(WINAPI_FAMILY_GAMES)
        BOOL Success = XMemAllocatePhysicalPages(MEM_64K_PAGES, &TitlePhysicalPageCount, m_pSystemPages);
#else
        BOOL Success = AllocateTitlePhysicalPages(GetCurrentProcess(), MEM_64K_PAGES, &TitlePhysicalPageCount, m_pSystemPages);
#endif
        if (!Success)
        {
            hr = E_OUTOFMEMORY;
            goto Cleanup;
        }
    }

    // Initialize the memory layout engine with pre-made page number lists:
    hr = InitializeWithPageArrays(m_pSystemPages, SystemPageCount, m_pEsramPages, EsramPageCount);
    if (!SUCCEEDED(hr) && TitlePhysicalPageCount > 0)
    {
#if WINAPI_FAMILY_PARTITION(WINAPI_FAMILY_GAMES)
        XMemFreePhysicalPages(TitlePhysicalPageCount, m_pSystemPages);
#else
        FreeTitlePhysicalPages(GetCurrentProcess(), TitlePhysicalPageCount, m_pSystemPages);
#endif
        goto Cleanup;
    }

    m_OwnSystemPages = true;

    return hr;

Cleanup:
    delete[] m_pEsramPages;
    m_pEsramPages = nullptr;
    delete[] m_pSystemPages;
    m_pSystemPages = nullptr;
    return hr;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayoutEngine::InitializeWithPageArrays(const ULONG_PTR* pSystemPageList, 
                                                              UINT32 SystemPageCount, 
                                                              const UINT32* pEsramPageList, 
                                                              UINT32 EsramPageCount)
{
    // Parameter validation:
    XG_ASSERT(m_EsramPageCount == 0);
    XG_ASSERT(m_SystemPageCount == 0);

    if (SystemPageCount > 65535)
    {
        return E_INVALIDARG;
    }
    if (EsramPageCount > 512)
    {
        return E_INVALIDARG;
    }
    if (SystemPageCount == 0 && EsramPageCount == 0)
    {
        return E_INVALIDARG;
    }

    HRESULT hr = S_OK;

    bool CopiedSystemPageList = false;
    bool CopiedEsramPageList = false;

    // Make a copy of the system page number array if we don't already own it:
    if (SystemPageCount > 0 && pSystemPageList != m_pSystemPages)
    {
        CopiedSystemPageList = true;
        m_pSystemPages = new ULONG_PTR[SystemPageCount];
        if (m_pSystemPages == nullptr)
        {
            hr = E_OUTOFMEMORY;
            goto Cleanup;
        }
        memcpy(m_pSystemPages, pSystemPageList, SystemPageCount * sizeof(ULONG_PTR));
    }

    // Make a copy of the ESRAM page number array if we don't already own it:
    if (EsramPageCount > 0 && pEsramPageList != m_pEsramPages)
    {
        CopiedEsramPageList = true;
        m_pEsramPages = new UINT32[EsramPageCount];
        if (m_pEsramPages == nullptr)
        {
            hr = E_OUTOFMEMORY;
            goto Cleanup;
        }
        memcpy(m_pEsramPages, pEsramPageList, EsramPageCount * sizeof(UINT32));
    }

    m_SystemPageCount = SystemPageCount;
    m_EsramPageCount = EsramPageCount;

    return hr;

Cleanup:
    if (CopiedEsramPageList)
    {
        delete[] m_pEsramPages;
        m_pEsramPages = nullptr;
    }
    if (CopiedSystemPageList)
    {
        delete[] m_pSystemPages;
        m_pSystemPages = nullptr;
    }
    return hr;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayoutEngine::CreateMemoryLayout(const WCHAR* strName, 
                                                        SIZE_T LayoutSizeBytes, 
                                                        XG_GPU_VIRTUAL_ADDRESS DesiredVirtualAddress,
                                                        XGMemoryLayout** ppLayout)
{
    // Parameter validation:
    if (ppLayout == nullptr)
    {
        return E_INVALIDARG;
    }
    if ((LayoutSizeBytes & XG_GPU_PAGE_SIZE_MASK) != 0)
    {
        return E_INVALIDARG;
    }

    // Create a new memory layout:
    XGMemoryLayout* pLayout = new XGMemoryLayout();
    if (pLayout == nullptr)
    {
        return E_OUTOFMEMORY;
    }

    // Initialize the memory layout:
    HRESULT hr = pLayout->Initialize(this, 
                                     strName, 
                                     LayoutSizeBytes, 
                                     m_SystemPageCount, 
                                     m_EsramPageCount, 
                                     DesiredVirtualAddress);
    if (FAILED(hr))
    {
        pLayout->Release();
        return hr;
    }

    *ppLayout = pLayout;
    return S_OK;
}

//--------------------------------------------------------------------------------------------------
inline void XGMemoryLayoutEngine::FinalRelease()
{
    // Free the system pages if they were allocated internally:
    if (m_OwnSystemPages)
    {
#if WINAPI_FAMILY_PARTITION(WINAPI_FAMILY_GAMES)
        XMemFreePhysicalPages(m_SystemPageCount, m_pSystemPages);
#else
        FreeTitlePhysicalPages(GetCurrentProcess(), m_SystemPageCount, m_pSystemPages);
#endif
        m_OwnSystemPages = false;
    }

    // Free the page number arrays:
    delete[] m_pEsramPages;
    m_pEsramPages = nullptr;
    m_EsramPageCount = 0;
    delete[] m_pSystemPages;
    m_pSystemPages = nullptr;
    m_SystemPageCount = 0;
}

//--------------------------------------------------------------------------------------------------
inline void XGMemoryLayout::FinalRelease()
{
    // Free the scratch lists:
    delete[] m_pEsramMappingScratchList;
    m_pEsramMappingScratchList = nullptr;
    delete[] m_pSystemMappingScratchList;
    m_pSystemMappingScratchList = nullptr;
    delete[] m_pPageIndexScratchList;
    m_pPageIndexScratchList = nullptr;

    // Free the mapping indices array:
    delete[] m_pMappedIndices;
    m_pMappedIndices = nullptr;

    // Free the free page lists:
    m_EsramFreePageList.Terminate();
    m_SystemFreePageList.Terminate();

    // Release the virtual address range:
    if (m_pVirtualAddress != nullptr)
    {
        VirtualFree(m_pVirtualAddress, 0, MEM_RELEASE);
        m_pVirtualAddress = nullptr;
    }

    // Deref the engine:
    m_pEngine->Release();
    m_pEngine = nullptr;

    m_SizePages = 0;
    m_CurrentOffsetPages = 0;
}

//--------------------------------------------------------------------------------------------------
inline HRESULT XGMemoryLayout::Initialize(XGMemoryLayoutEngine* pEngine, 
                                          const WCHAR* strName,
                                          SIZE_T SizeBytes, 
                                          UINT32 SystemPageCount, 
                                          UINT32 EsramPageCount,
                                          XG_GPU_VIRTUAL_ADDRESS DesiredVirtualAddress)
{
    UNREFERENCED_PARAMETER(strName);

    m_pEngine = pEngine;
    m_pEngine->AddRef();

    m_SizePages = SizeBytes >> XG_GPU_PAGE_SIZE_SHIFT;
    m_CurrentOffsetPages = 0;
    m_Valid = true;

    // Allocate the system page number scratch array:
    if (SystemPageCount > 0)
    {
        m_pSystemMappingScratchList = new ULONG_PTR[SystemPageCount];
        if (m_pSystemMappingScratchList == nullptr)
        {
            return E_OUTOFMEMORY;
        }
    }

    // Allocate the ESRAM page number scratch array:
    if (EsramPageCount > 0)
    {
        m_pEsramMappingScratchList = new UINT32[EsramPageCount];
        if (m_pEsramMappingScratchList == nullptr)
        {
            return E_OUTOFMEMORY;
        }
    }

    // Allocate the mapping indices array:
    m_pMappedIndices = new UINT32[m_SizePages];
    if (m_pMappedIndices == nullptr)
    {
        return E_OUTOFMEMORY;
    }
    memset(m_pMappedIndices, 0xFF, sizeof(UINT32) * m_SizePages);

    // Allocate the page index scratch array:
    const UINT32 MaxPageCount = XGMax(EsramPageCount, SystemPageCount);
    m_pPageIndexScratchList = new USHORT[MaxPageCount];
    if (m_pPageIndexScratchList == nullptr)
    {
        return E_OUTOFMEMORY;
    }

    // Initialize the system free page list:
    if (!m_SystemFreePageList.Initialize((USHORT)SystemPageCount))
    {
        return E_OUTOFMEMORY;
    }
    // Initialize the ESRAM free page list:
    if (!m_EsramFreePageList.Initialize((USHORT)EsramPageCount))
    {
        return E_OUTOFMEMORY;
    }

    // Reserve the virtual address space for the layout:
#if WINAPI_FAMILY_PARTITION(WINAPI_FAMILY_GAMES)
    m_pVirtualAddress = XMemVirtualAlloc((void*)DesiredVirtualAddress, 
                                            SizeBytes, 
                                            MEM_RESERVE | MEM_64K_PAGES, 
                                            XMEM_GRAPHICS | XMEM_MAPPABLE, 
                                            PAGE_READWRITE | PAGE_WRITECOMBINE | PAGE_GRAPHICS_READWRITE);
#else
    m_pVirtualAddress = VirtualAlloc((void*)DesiredVirtualAddress,
                                     SizeBytes,
                                     MEM_GRAPHICS | MEM_LARGE_PAGES | MEM_RESERVE,
                                     PAGE_READWRITE | PAGE_WRITECOMBINE);
#endif
    if (m_pVirtualAddress == nullptr)
    {
        return E_OUTOFMEMORY;
    }
    return S_OK;
}

//-------------------------------------------------------------------------------------------------
inline XGMemoryLayoutEngine* XGMemoryLayout::GetEngine() const
{
    m_pEngine->AddRef();
    return m_pEngine;
}


_Use_decl_annotations_
inline HRESULT XGMemoryLayout::CreateMapping(const WCHAR* strName, 
                                             XGMemoryLayoutMapping* pMapping,
                                             UINT32 AlignmentBytes)
{
    UNREFERENCED_PARAMETER(strName);

    if (pMapping == nullptr)
    {
        return E_INVALIDARG;
    }
    if (GetPageCountRemaining() == 0)
    {
        return E_FAIL;
    }

    if (AlignmentBytes > XG_GPU_PAGE_SIZE_BYTES)
    {
        const UINT64 AlignmentPages = (UINT64)AlignmentBytes >> XG_GPU_PAGE_SIZE_SHIFT;
        if (!XGIsPow2(AlignmentPages))
        {
            return E_INVALIDARG;
        }
        const UINT64 CurrentAddressPages = GetGpuCurrentAddress() >> XG_GPU_PAGE_SIZE_SHIFT;
        const UINT64 AlignedAddressPages = XGNextMultiple(CurrentAddressPages, AlignmentPages);
        const UINT64 PageOffset = AlignedAddressPages - CurrentAddressPages;
        m_CurrentOffsetPages += PageOffset;
    }

    pMapping->StartPageIndex = (UINT32)GetCurrentPageOffset();
    pMapping->MappingBaseAddress = GetGpuCurrentAddress();
    pMapping->PageCount = 0;
    pMapping->EsramPageCount = 0;
    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::MapFromPattern(XGMemoryLayoutMapping* pMapping, 
                                              UINT32 PageCount, 
                                              const BYTE* pPattern, 
                                              SIZE_T PatternSizeBytes, 
                                              UINT32 MaxEsramPageCount)
{
    // Parameter validation:
    if (pMapping == nullptr)
    {
        return E_INVALIDARG;
    }
    if (PageCount == -1)
    {
        PageCount = (UINT32)GetPageCountRemaining();
    }
    if (MaxEsramPageCount == -1)
    {
        MaxEsramPageCount = XGMin(GetFreeEsramPageCount(), PageCount);
    }
    if (!EnsureMappingSize(PageCount))
    {
        return E_INVALIDARG;
    }
    if (!CanContinueMapping(pMapping))
    {
        return E_FAIL;
    }
    if (PageCount == 0)
    {
        return S_OK;
    }
    if (pPattern == nullptr)
    {
        return E_INVALIDARG;
    }
    if (PatternSizeBytes < sizeof(UINT32))
    {
        return E_INVALIDARG;
    }

    // Decode pattern into type and payload:
    UINT32 Type = *(const UINT32*)pPattern;
    const BYTE* pPayload = pPattern + sizeof(UINT32);
    switch (Type)
    {
    case XG_LAYOUT_PATTERN_ALL_ESRAM:
        return MapSimple(pMapping, PageCount, MaxEsramPageCount);
    case XG_LAYOUT_PATTERN_ALL_SYSTEM:
        return MapSimple(pMapping, PageCount, 0);
    case XG_LAYOUT_PATTERN_RUN_LENGTH:
        {
            if (PatternSizeBytes < 6)
            {
                return E_INVALIDARG;
            }
            UINT32 TokenCount = (UINT32)((PatternSizeBytes - 4) / 2);
            const USHORT* pTokens = (const USHORT*)pPayload;
            return MapRunLengthArray(pMapping, pTokens, TokenCount, PageCount, MaxEsramPageCount);
        }
    case XG_LAYOUT_PATTERN_PRIORITY:
        {
            if (PatternSizeBytes < 8)
            {
                return E_INVALIDARG;
            }
            UINT32 PriorityPageCount = (UINT32)((PatternSizeBytes - 4) / 4);
            const UINT32* pPagePriorities = (const UINT32*)pPayload;
            return MapPagePriorityArray(pMapping, pPagePriorities, PriorityPageCount, PageCount, MaxEsramPageCount);
        }
    default:
        return E_INVALIDARG;
    }
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::MapSimple(XGMemoryLayoutMapping* pMapping, 
                                         UINT32 PageCount, 
                                         UINT32 EsramPageCount)
{
    if (pMapping == nullptr)
    {
        return E_INVALIDARG;
    }
    if (PageCount == -1)
    {
        PageCount = (UINT32)GetPageCountRemaining();
    }
    if (EsramPageCount == -1)
    {
        EsramPageCount = XGMin(GetFreeEsramPageCount(), PageCount);
    }
    if (!EnsureMappingSize(PageCount))
    {
        return E_INVALIDARG;
    }
    if (!CanContinueMapping(pMapping))
    {
        return E_FAIL;
    }
    if (PageCount == 0)
    {
        return S_OK;
    }
    if (EsramPageCount > PageCount)
    {
        return E_INVALIDARG;
    }
    if (EsramPageCount > GetFreeEsramPageCount())
    {
        return E_OUTOFMEMORY;
    }
    const UINT32 SystemPageCount = PageCount - EsramPageCount;
    if (SystemPageCount > GetFreeSystemPageCount())
    {
        return E_OUTOFMEMORY;
    }

    HRESULT hr = MapEsramPages(EsramPageCount);
    if (FAILED(hr))
    {
        return hr;
    }
    pMapping->PageCount += EsramPageCount;
    pMapping->EsramPageCount += EsramPageCount;

    hr = MapSystemPages(SystemPageCount);
    if (FAILED(hr))
    {
        return hr;
    }
    pMapping->PageCount += SystemPageCount;

    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::MapRunLengthArray(XGMemoryLayoutMapping* pMapping,
                                                 const USHORT* pTokens, 
                                                 UINT32 TokenCount,
                                                 UINT32 PageCount,
                                                 UINT32 MaxEsramPageCount)
{
    if (pMapping == nullptr)
    {
        return E_INVALIDARG;
    }
    if (PageCount == -1)
    {
        PageCount = (UINT32)GetPageCountRemaining();
    }
    if (MaxEsramPageCount == -1)
    {
        MaxEsramPageCount = XGMin(GetFreeEsramPageCount(), PageCount);
    }
    if (!EnsureMappingSize(PageCount))
    {
        return E_INVALIDARG;
    }
    if (!CanContinueMapping(pMapping))
    {
        return E_FAIL;
    }
    if (PageCount == 0)
    {
        return S_OK;
    }
    if (MaxEsramPageCount > PageCount)
    {
        return E_INVALIDARG;
    }
    if (MaxEsramPageCount > GetFreeEsramPageCount())
    {
        return E_OUTOFMEMORY;
    }
    if (!IsValid())
    {
        return E_FAIL;
    }

    // Parameter validation:
    if (pTokens == nullptr || TokenCount == 0)
    {
        return E_INVALIDARG;
    }

    UINT32 PageCountRemaining = PageCount;
    HRESULT hr = S_OK;

    // Iterate through the run length array tokens, performing ESRAM or system memory mappings
    // based on the high bit of each token:
    for (UINT32 i = 0; i < TokenCount; ++i)
    {
        const bool IsEsram = (pTokens[i] & 0x8000) != 0;
        UINT32 TokenPageCount = (UINT32)(pTokens[i] & 0x7FFF);
        if (TokenPageCount == 0x7FFF)
        {
            TokenPageCount = (UINT32)GetPageCountRemaining();
        }

        TokenPageCount = XGMin(TokenPageCount, PageCountRemaining);

        if (IsEsram)
        {
            TokenPageCount = XGMin(TokenPageCount, MaxEsramPageCount);
            hr = MapEsramPages(TokenPageCount);
            if (SUCCEEDED(hr))
            {
                MaxEsramPageCount -= TokenPageCount;
                pMapping->EsramPageCount += TokenPageCount;
                pMapping->PageCount += TokenPageCount;
            }
        }
        else
        {
            hr = MapSystemPages(TokenPageCount);
            if (SUCCEEDED(hr))
            {
                pMapping->PageCount += TokenPageCount;
            }
        }
        if (FAILED(hr))
        {
            // If a mapping failed, then invalidate the layout and return:
            m_Valid = false;
            return hr;
        }

        PageCountRemaining -= TokenPageCount;

        if (PageCountRemaining == 0)
        {
            break;
        }
    }

    if (PageCountRemaining > 0)
    {
        hr = MapSystemPages(PageCountRemaining);
        if (SUCCEEDED(hr))
        {
            pMapping->PageCount += PageCountRemaining;
        }
    }

    return hr;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::MapPagePriorityArray(XGMemoryLayoutMapping* pMapping,
                                                    const UINT32* pPagePriorityValues,
                                                    UINT32 PagePriorityCount,
                                                    UINT32 PageCount,
                                                    UINT32 MaxEsramPageCount)
{
    if (pPagePriorityValues == nullptr || PagePriorityCount == 0)
    {
        return E_INVALIDARG;
    }
    if (pMapping == nullptr)
    {
        return E_INVALIDARG;
    }
    if (PageCount == -1)
    {
        PageCount = (UINT32)GetPageCountRemaining();
    }
    if (MaxEsramPageCount == -1)
    {
        MaxEsramPageCount = XGMin(GetFreeEsramPageCount(), PageCount);
    }
    if (!EnsureMappingSize(PageCount))
    {
        return E_INVALIDARG;
    }
    if (!CanContinueMapping(pMapping))
    {
        return E_FAIL;
    }
    if (PageCount == 0)
    {
        return S_OK;
    }
    if (MaxEsramPageCount > PageCount)
    {
        return E_INVALIDARG;
    }
    if (MaxEsramPageCount > GetFreeEsramPageCount())
    {
        return E_OUTOFMEMORY;
    }
    if (!IsValid())
    {
        return E_FAIL;
    }

    PagePriorityCount = XGMin(PagePriorityCount, PageCount);
    const UINT32 SystemPageCount = PageCount - PagePriorityCount;

    UINT32 MinPriorityValue = 0;
    HRESULT hr = SearchPriorityPageListForEsramUsage(pPagePriorityValues, 
        PagePriorityCount, 
        MaxEsramPageCount, 
        &MinPriorityValue);
    if (FAILED(hr))
    {
        return hr;
    }

    UINT32 TotalEsramPageCount = 0;
    hr = MapPriorityPageListWithPriorityValue(pPagePriorityValues, 
        PagePriorityCount, 
        MinPriorityValue, 
        &TotalEsramPageCount);
    if (FAILED(hr))
    {
        return hr;
    }
    pMapping->PageCount += PagePriorityCount;
    XG_ASSERT(TotalEsramPageCount <= MaxEsramPageCount);
    pMapping->EsramPageCount += TotalEsramPageCount;

    hr = MapSystemPages(SystemPageCount);
    if (SUCCEEDED(hr))
    {
        pMapping->PageCount += SystemPageCount;
    }
    return hr;
}

//--------------------------------------------------------------------------------------------------
inline HRESULT XGMemoryLayout::RelinquishMapping(_In_ const XGMemoryLayoutMapping* pMapping, 
                                                 UINT32 Flags)
{
    if (pMapping == nullptr)
    {
        return E_INVALIDARG;
    }

    if (pMapping->StartPageIndex + pMapping->PageCount > m_SizePages)
    {
        return E_INVALIDARG;
    }

    bool Success = FreePages(pMapping->StartPageIndex, pMapping->PageCount, Flags);

    return Success ? S_OK : E_FAIL;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline void XGMemoryLayout::RecordMapping(UINT32 StartPageIndex, 
                                          UINT32 PageCount, 
                                          USHORT* pPageIndexList, 
                                          bool IsEsram)
{
    XG_ASSERT(StartPageIndex + PageCount <= m_SizePages);
    for (UINT32 i = 0; i < PageCount; ++i)
    {
        UINT32 MappingValue = (UINT32)pPageIndexList[i];
        if (IsEsram)
        {
            MappingValue |= EsramMappingMask;
        }
        XG_ASSERT(m_pMappedIndices[StartPageIndex + i] == -1);
        m_pMappedIndices[StartPageIndex + i] = MappingValue;
    }
}

//--------------------------------------------------------------------------------------------------
inline bool XGMemoryLayout::FreePages(UINT32 StartPageIndex, UINT32 PageCount, UINT32 Flags)
{
    XG_ASSERT(StartPageIndex + PageCount <= m_SizePages);
    for (UINT32 i = 0; i < PageCount; ++i)
    {
        UINT32 CurrentMapping = m_pMappedIndices[StartPageIndex + i];
        if (CurrentMapping == -1)
        {
            continue;
        }
        if (CurrentMapping & FreedMappingMask)
        {
            continue;
        }
        if (CurrentMapping & EsramMappingMask)
        {
            if ((Flags & XG_RELINQUISH_MAPPING_PRESERVE_ESRAM_PAGES) == 0)
            {
                m_EsramFreePageList.FreePage((USHORT)(CurrentMapping & 0xFFFF));
                CurrentMapping |= FreedMappingMask;
            }
        }
        else if ((Flags & XG_RELINQUISH_MAPPING_PRESERVE_SYSTEM_MEMORY_PAGES) == 0)
        {
            m_SystemFreePageList.FreePage((USHORT)(CurrentMapping & 0xFFFF));
            CurrentMapping |= FreedMappingMask;
        }
        m_pMappedIndices[StartPageIndex + i] = CurrentMapping;
    }
    return true;
}

//--------------------------------------------------------------------------------------------------
inline HRESULT XGMemoryLayout::MapEsramPages(UINT32 PageCount)
{
    if (!IsValid())
    {
        return E_FAIL;
    }

    // Parameter validation and early outs:
    if (PageCount == -1)
    {
        PageCount = (UINT32)(m_SizePages - m_CurrentOffsetPages);
    }
    if (PageCount == 0)
    {
        return S_OK;
    }
    if (PageCount > m_EsramFreePageList.GetTotalPageCount())
    {
        return E_OUTOFMEMORY;
    }

    // Ensure that we have enough virtual address range for the mapping:
    if (!EnsureMappingSize(PageCount))
    {
        return E_OUTOFMEMORY;
    }

    // Attempt to allocate the number of ESRAM pages from the free list:
    HRESULT hr = AllocateEsramPages(PageCount, m_pEsramMappingScratchList, m_pPageIndexScratchList);
    if (FAILED(hr))
    {
        return E_OUTOFMEMORY;
    }

    // Map the ESRAM pages to the virtual address range:
    hr = MapEsramPagesRaw(PageCount, m_pEsramMappingScratchList, m_pPageIndexScratchList);
    if (FAILED(hr))
    {
        FreeEsramPages(PageCount, m_pPageIndexScratchList);
        return hr;
    }

    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::MapEsramPagesRaw(UINT32 PageCount, 
                                                UINT32* pPageNumbers, 
                                                USHORT* pPageIndices)
{
    BYTE* pMappingBase = (BYTE*)m_pVirtualAddress + (m_CurrentOffsetPages << XG_GPU_PAGE_SIZE_SHIFT);
    HRESULT hr = D3DMapEsramMemory(D3D11_MAP_ESRAM_LARGE_PAGES, pMappingBase, PageCount, pPageNumbers);

    if (SUCCEEDED(hr))
    {
        // Record the mapping in the mapping indices array:
        RecordMapping((UINT32)m_CurrentOffsetPages, PageCount, pPageIndices, true);

        // Increment the current location in the mapping:
        m_CurrentOffsetPages += PageCount;
    }

    return hr;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::AllocateEsramPages(UINT32 PageCount, 
                                                  UINT32* pPageList, 
                                                  USHORT* pPageIndexList)
{
    // Allocate ESRAM page indices from the free list:
    bool Success = m_EsramFreePageList.AllocatePages(pPageIndexList, PageCount);
    if (!Success)
    {
        return E_OUTOFMEMORY;
    }

    m_MaxEsramPageUsage = XGMax(m_MaxEsramPageUsage, (UINT32)m_EsramFreePageList.GetAllocatedPageCount());

    // Convert the page indices to page numbers, using the page number arrays in the layout engine:
    for (UINT32 i = 0; i < PageCount; ++i)
    {
        const USHORT PageIndex = pPageIndexList[i];
        pPageList[i] = m_pEngine->GetEsramPageNumber(PageIndex);
    }

    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::FreeEsramPages(UINT32 PageCount, const USHORT* pPageIndexList)
{
    // Free the page indices:
    bool Success = m_EsramFreePageList.FreePages(pPageIndexList, PageCount);
    if (!Success)
    {
        return E_FAIL;
    }
    return S_OK;
}

//--------------------------------------------------------------------------------------------------
inline HRESULT XGMemoryLayout::MapSystemPages(UINT32 PageCount)
{
    if (!IsValid())
    {
        return E_FAIL;
    }

    // Parameter validation and early outs:
    if (PageCount == -1)
    {
        PageCount = (UINT32)(m_SizePages - m_CurrentOffsetPages);
    }
    if (PageCount == 0)
    {
        return S_OK;
    }
    if (PageCount > m_SystemFreePageList.GetTotalPageCount())
    {
        return E_OUTOFMEMORY;
    }

    // Ensure that we have enough virtual address range for the mapping:
    if (!EnsureMappingSize(PageCount))
    {
        return E_OUTOFMEMORY;
    }

    // Attempt to allocate the number of system memory pages from the free list:
    HRESULT hr = AllocateSystemPages(PageCount, m_pSystemMappingScratchList, m_pPageIndexScratchList);
    if (FAILED(hr))
    {
        return E_OUTOFMEMORY;
    }

    // Map the system memory pages to the virtual address range:
    hr = MapSystemPagesRaw(PageCount, m_pSystemMappingScratchList, m_pPageIndexScratchList);
    if (FAILED(hr))
    {
        FreeSystemPages(PageCount, m_pPageIndexScratchList);
        return hr;
    }

    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::MapSystemPagesRaw(UINT32 PageCount, 
                                                 ULONG_PTR* pPageNumbers, 
                                                 USHORT* pPageIndices)
{
    BYTE* pMappingBase = (BYTE*)m_pVirtualAddress + (m_CurrentOffsetPages << XG_GPU_PAGE_SIZE_SHIFT);
#if WINAPI_FAMILY_PARTITION(WINAPI_FAMILY_GAMES)
    void* pResult = XMemMapPhysicalPages(pMappingBase, 
                                          PageCount, 
                                          pPageNumbers);
#else
    void* pResult = MapTitlePhysicalPages(pMappingBase, 
                                          PageCount, 
                                          MEM_GRAPHICS | MEM_LARGE_PAGES,
                                          PAGE_READWRITE | PAGE_WRITECOMBINE,
                                          pPageNumbers);
#endif

    if (pResult == nullptr || pResult != pMappingBase)
    {
        return E_FAIL;
    }

    // Record the mapping in the mapping indices array:
    RecordMapping((UINT32)m_CurrentOffsetPages, PageCount, pPageIndices, false);

    // Increment the current location in the mapping:
    m_CurrentOffsetPages += PageCount;

    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::AllocateSystemPages(UINT32 PageCount, 
                                                   ULONG_PTR* pPageList, 
                                                   USHORT* pPageIndexList)
{
    // Allocate system memory page indices from the free list:
    bool Success = m_SystemFreePageList.AllocatePages(pPageIndexList, PageCount);
    if (!Success)
    {
        return E_OUTOFMEMORY;
    }

    m_MaxSystemPageUsage = XGMax(m_MaxSystemPageUsage, (UINT32)m_SystemFreePageList.GetAllocatedPageCount());

    // Convert the page indices to page numbers, using the page number arrays in the layout engine:
    for (UINT32 i = 0; i < PageCount; ++i)
    {
        const USHORT PageIndex = pPageIndexList[i];
        pPageList[i] = m_pEngine->GetSystemPageNumber(PageIndex);
    }

    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::FreeSystemPages(UINT32 PageCount, const USHORT* pPageIndexList)
{
    // Free the page indices:
    bool Success = m_SystemFreePageList.FreePages(pPageIndexList, PageCount);
    if (!Success)
    {
        return E_FAIL;
    }
    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::CheckRunLengthArray(const USHORT* pTokens, 
                                                   UINT32 TokenCount, 
                                                   UINT32* pEsramPageCount, 
                                                   UINT32* pSystemPageCount)
{
    if (!IsValid())
    {
        return E_FAIL;
    }

    // Parameter validation:
    if (pTokens == nullptr || TokenCount == 0)
    {
        return E_INVALIDARG;
    }

    // Iterate through the run length array tokens, accumulating the ESRAM and system page counts:
    UINT32 EsramPageCount = 0;
    UINT32 SystemPageCount = 0;
    for (UINT32 i = 0; i < TokenCount; ++i)
    {
        const bool IsEsram = (pTokens[i] & 0x8000) != 0;
        UINT32 PageCount = (UINT32)(pTokens[i] & 0x7FFF);
        if (PageCount == 0x7FFF)
        {
            UINT32 RemainingPageCount = (UINT32)(m_SizePages - m_CurrentOffsetPages);
            if (RemainingPageCount > (EsramPageCount + SystemPageCount))
            {
                RemainingPageCount -= EsramPageCount;
            }
            else
            {
                RemainingPageCount = 0;
            }
            PageCount = RemainingPageCount;
        }

        if (IsEsram)
        {
            EsramPageCount += PageCount;
        }
        else
        {
            SystemPageCount += PageCount;
        }
    }
    const UINT32 TotalPageCount = EsramPageCount + SystemPageCount;

    // Return the ESRAM and system page counts:
    if (pEsramPageCount != nullptr)
    {
        *pEsramPageCount = EsramPageCount;
    }
    if (pSystemPageCount != nullptr)
    {
        *pSystemPageCount = SystemPageCount;
    }

    // Check if there's enough virtual address range to perform the mapping:
    if (!EnsureMappingSize(TotalPageCount))
    {
        return E_OUTOFMEMORY;
    }
    // Check if there's enough ESRAM free pages to perform the mapping:
    if (EsramPageCount > GetFreeEsramPageCount())
    {
        return E_OUTOFMEMORY;
    }
    // Check if there's enough system memory free pages to perform the mapping:
    if (SystemPageCount > GetFreeSystemPageCount())
    {
        return E_OUTOFMEMORY;
    }

    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::CheckPriorityPageList(const UINT32* pPagePriorities, 
                                                     UINT32 PageCount, 
                                                     UINT32 MinPriorityForEsram, 
                                                     UINT32* pEsramPageCount, 
                                                     UINT32* pSystemPageCount)
{
    if (!IsValid())
    {
        return E_FAIL;
    }

    // Parameter validation:
    if (pPagePriorities == nullptr || PageCount == 0)
    {
        return E_INVALIDARG;
    }

    // Iterate through the page priority list. For each page priority, the page will be mapped with
    // ESRAM if it's greater than or equal to the MinPriorityForEsram value, and mapped with system
    // memory otherwise. Accumulate the ESRAM and system memory page counts:
    UINT32 EsramPageCount = 0;
    UINT32 SystemPageCount = 0;
    for (UINT32 i = 0; i < PageCount; ++i)
    {
        const UINT32 CurrentPagePriority = pPagePriorities[i];
        const bool IsEsram = (CurrentPagePriority >= MinPriorityForEsram);

        if (IsEsram)
        {
            ++EsramPageCount;
        }
        else
        {
            ++SystemPageCount;
        }
    }

    // Return the ESRAM and system memory page counts:
    if (pEsramPageCount != nullptr)
    {
        *pEsramPageCount = EsramPageCount;
    }
    if (pSystemPageCount != nullptr)
    {
        *pSystemPageCount = SystemPageCount;
    }

    // Check if there's enough virtual address range to perform the mapping:
    if (!EnsureMappingSize(PageCount))
    {
        return E_OUTOFMEMORY;
    }
    // Check if there's enough ESRAM free pages to perform the mapping:
    if (EsramPageCount > GetFreeEsramPageCount())
    {
        return E_OUTOFMEMORY;
    }
    // Check if there's enough system memory free pages to perform the mapping:
    if (SystemPageCount > GetFreeSystemPageCount())
    {
        return E_OUTOFMEMORY;
    }

    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::SearchPriorityPageListForEsramUsage(const UINT32* pPagePriorities, 
                                                                   UINT32 PageCount, 
                                                                   UINT32 EsramPageCount, 
                                                                   UINT32* pMinPriorityForEsram)
{
    if (!IsValid())
    {
        return E_FAIL;
    }

    // Parameter validation:
    if (pPagePriorities == nullptr || PageCount == 0)
    {
        return E_INVALIDARG;
    }
    if (!EnsureMappingSize(PageCount))
    {
        return E_OUTOFMEMORY;
    }

    // Iterate through the page priority list and determine the max priority value in the list:
    UINT32 MaxPriorityValue = 0;
    for (UINT32 i = 0; i < PageCount; ++i)
    {
        // Determine if the current page is ESRAM or system memory:
        const UINT32 CurrentPagePriority = pPagePriorities[i];
        MaxPriorityValue = XGMax(MaxPriorityValue, CurrentPagePriority);
    }

    // If the requested ESRAM page count is 0, then the min priority value is simply one greater
    // than the max priority value found in the page priority list:
    if (EsramPageCount == 0 && MaxPriorityValue != -1)
    {
        if (pMinPriorityForEsram != nullptr)
        {
            *pMinPriorityForEsram = MaxPriorityValue + 1;
        }
        return S_OK;
    }

    // Perform a binary search using CheckPriorityPageList, determining the ESRAM usage of various
    // trial values of MinPriorityValue. Goal is reached when EsramPageCount is reached but not
    // exceeded:
    UINT32 RangeMin = 0;
    UINT32 RangeMax = MaxPriorityValue;
    UINT32 TestEsramPageCount = 0;
    UINT32 TestValue = 0;
    while (TestValue != RangeMax)
    {
        TestValue = (RangeMin + RangeMax + 1) >> 1;
        CheckPriorityPageList(pPagePriorities, PageCount, TestValue, &TestEsramPageCount, nullptr);
        if (TestEsramPageCount > EsramPageCount)
        {
            // Too many ESRAM pages with the test value; need to raise the test value:
            RangeMin = TestValue + 1;
        }
        else
        {
            // Too few ESRAM pages with the test value; need to lower the test value:
            RangeMax = TestValue;
        }
    }

    if (TestEsramPageCount <= EsramPageCount)
    {
        if (pMinPriorityForEsram != nullptr)
        {
            *pMinPriorityForEsram = TestValue;
        }
        return S_OK;
    }
    return E_FAIL;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::MapPriorityPageListWithPriorityValue(const UINT32* pPagePriorities, 
                                                                    UINT32 PageCount, 
                                                                    UINT32 MinPriorityForEsram,
                                                                    UINT32* pEsramPageCount)
{
    if (!IsValid())
    {
        return E_FAIL;
    }

    // Parameter validation:
    if (pPagePriorities == nullptr || PageCount == 0)
    {
        return E_INVALIDARG;
    }
    if (!EnsureMappingSize(PageCount))
    {
        return E_OUTOFMEMORY;
    }

    // Iterate through the page priority list. For each page priority, the page will be mapped with
    // ESRAM if it's greater than or equal to the MinPriorityForEsram value, and mapped with system
    // memory otherwise. Accumulate virtually contiguous ranges of ESRAM and system memory pages, 
    // committing each range as the page type changes:
    UINT32 TotalEsramPageCount = 0;
    UINT32 CurrentRunSize = 0;
    bool CurrentRunIsEsram = false;
    for (UINT32 i = 0; i < PageCount; ++i)
    {
        // Determine if the current page is ESRAM or system memory:
        const UINT32 CurrentPagePriority = pPagePriorities[i];
        const bool IsEsram = (CurrentPagePriority >= MinPriorityForEsram);

        // Check if the memory type has changed from the current range:
        if (IsEsram && !CurrentRunIsEsram)
        {
            // Complete the accumulated system memory page range:
            HRESULT hr = MapSystemPages(CurrentRunSize);
            if (FAILED(hr))
            {
                m_Valid = false;
                return hr;
            }
            // Start a new range of ESRAM pages:
            CurrentRunSize = 1;
            CurrentRunIsEsram = true;
        }
        else if (!IsEsram && CurrentRunIsEsram)
        {
            // Complete the accumulated ESRAM page range:
            HRESULT hr = MapEsramPages(CurrentRunSize);
            if (FAILED(hr))
            {
                m_Valid = false;
                return hr;
            }
            TotalEsramPageCount += CurrentRunSize;
            // Start a new range of system memory pages:
            CurrentRunSize = 1;
            CurrentRunIsEsram = false;
        }
        else
        {
            // Memory type has not changed; enlarge current range:
            ++CurrentRunSize;
        }
    }

    // Complete any accumulated range at the end of the mapping:
    if (CurrentRunSize > 0)
    {
        if (!CurrentRunIsEsram)
        {
            HRESULT hr = MapSystemPages(CurrentRunSize);
            if (FAILED(hr))
            {
                m_Valid = false;
                return hr;
            }
        }
        else if (CurrentRunIsEsram)
        {
            HRESULT hr = MapEsramPages(CurrentRunSize);
            if (FAILED(hr))
            {
                m_Valid = false;
                return hr;
            }
            TotalEsramPageCount += CurrentRunSize;
        }
    }

    *pEsramPageCount = TotalEsramPageCount;

    return S_OK;
}

//--------------------------------------------------------------------------------------------------
inline HRESULT XGMemoryLayout::Reset()
{
#pragma prefast(suppress: 6250, "Intentionally decommitting pages here without releasing addr space")
#if WINAPI_FAMILY_PARTITION(WINAPI_FAMILY_GAMES)
    PVOID ReturnAddress = XMemMapPhysicalPages(m_pVirtualAddress, m_SizePages, nullptr);
    BOOL Success = (ReturnAddress != nullptr);
#else
    BOOL Success = VirtualFree(m_pVirtualAddress, m_SizePages << XG_GPU_PAGE_SIZE_SHIFT, MEM_DECOMMIT);
#endif
    if (!Success)
    {
        return E_FAIL;
    }

    m_EsramFreePageList.Reset();
    m_SystemFreePageList.Reset();

    memset(m_pMappedIndices, 0xFF, sizeof(UINT32) * m_SizePages);

    m_CurrentOffsetPages = 0;
    m_MaxEsramPageUsage = 0;
    m_MaxSystemPageUsage = 0;
    m_Valid = true;

    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::GetEsramPageRanges(const XGMemoryLayoutMapping* pMapping, 
                                           XGMemoryPageRange* pRanges, 
                                           UINT32* pRangeCount)
{
    if (pMapping == nullptr || pRanges == nullptr || pRangeCount == nullptr)
    {
        return E_INVALIDARG;
    }

    const UINT32 MaxRangeCount = *pRangeCount;
    UINT32 CurrentRangeCount = 0;
    UINT32 RangeStartIndex = 0;

    bool CurrentPageIsEsram = false;
    const UINT32 StartPageIndex = pMapping->StartPageIndex;
    const UINT32 EndPageIndex = pMapping->StartPageIndex + pMapping->PageCount;
    for (UINT32 i = StartPageIndex; i < EndPageIndex; ++i)
    {
        const UINT32 CurrentMapping = m_pMappedIndices[i];
        const bool IsEsram = (CurrentMapping & EsramMappingMask) != 0;

        if (IsEsram && !CurrentPageIsEsram)
        {
            CurrentPageIsEsram = true;
            RangeStartIndex = i;
        }
        else if (!IsEsram && CurrentPageIsEsram)
        {
            CurrentPageIsEsram = false;
            pRanges[CurrentRangeCount].PageCount = i - RangeStartIndex;
            pRanges[CurrentRangeCount].StartIndex = RangeStartIndex - StartPageIndex;
            ++CurrentRangeCount;
            if (CurrentRangeCount > MaxRangeCount)
            {
                return E_INVALIDARG;
            }
        }
    }

    if (CurrentPageIsEsram)
    {
        if (CurrentRangeCount >= MaxRangeCount)
        {
            return E_INVALIDARG;
        }
        pRanges[CurrentRangeCount].PageCount = EndPageIndex - RangeStartIndex;
        pRanges[CurrentRangeCount].StartIndex = RangeStartIndex - StartPageIndex;
        ++CurrentRangeCount;
    }

    XG_ASSERT(CurrentRangeCount <= MaxRangeCount);
    *pRangeCount = CurrentRangeCount;
    return S_OK;
}

//--------------------------------------------------------------------------------------------------
_Use_decl_annotations_
inline HRESULT XGMemoryLayout::CopyMapping(XGMemoryLayoutMapping* pDestMapping, 
                                    const XGMemoryLayoutMapping* pSourceMapping, 
                                    UINT32 Flags)
{
    if (pDestMapping == nullptr || pSourceMapping == nullptr)
    {
        return E_INVALIDARG;
    }

    if (!CanContinueMapping(pDestMapping))
    {
        return E_INVALIDARG;
    }

    const UINT32 PageCount = pSourceMapping->PageCount;
    if (!EnsureMappingSize(PageCount))
    {
        return E_OUTOFMEMORY;
    }

    const UINT32 SourceStartIndex = pSourceMapping->StartPageIndex;

    UINT32 CurrentMappingSize = 0;
    bool CurrentMappingIsEsram = false;
    const bool ReplaceEsramPages = (Flags & XG_COPY_MAPPING_REPLACE_ESRAM_PAGES) != 0;
    const bool ReplaceSystemPages = (Flags & XG_COPY_MAPPING_REPLACE_SYSTEM_MEMORY_PAGES) != 0;
    if (ReplaceEsramPages && ReplaceSystemPages)
    {
        return E_INVALIDARG;
    }
    HRESULT hr;

    for (UINT32 i = 0; i < PageCount; ++i)
    {
        const UINT32 SourceMapping = m_pMappedIndices[i + SourceStartIndex];
        if (SourceMapping & FreedMappingMask)
        {
            return E_INVALIDARG;
        }

        UINT32 EsramPageNumber = static_cast<UINT32>(-1);
        ULONG_PTR SystemPageNumber = static_cast<ULONG_PTR>(-1);
        USHORT PageNumberIndex = static_cast<USHORT>(-1);

        bool CurrentPageIsEsram = (SourceMapping & EsramMappingMask) != 0;
        if (CurrentPageIsEsram && ReplaceEsramPages)
        {
            // Allocate a new system page to replace the ESRAM page:
            hr = AllocateSystemPages(1, &SystemPageNumber, &PageNumberIndex);
            if (FAILED(hr))
            {
                return hr;
            }
            CurrentPageIsEsram = false;
        }
        else if (!CurrentPageIsEsram && ReplaceSystemPages)
        {
            // Allocate a new ESRAM page to replace the system memory page:
            hr = AllocateEsramPages(1, &EsramPageNumber, &PageNumberIndex);
            if (FAILED(hr))
            {
                return hr;
            }
            CurrentPageIsEsram = true;
        }
        else if (CurrentPageIsEsram)
        {
            PageNumberIndex = (USHORT)(SourceMapping & ~EsramMappingMask);
            EsramPageNumber = m_pEngine->GetEsramPageNumber(PageNumberIndex);
        }
        else
        {
            PageNumberIndex = (USHORT)SourceMapping;
            SystemPageNumber = m_pEngine->GetSystemPageNumber(PageNumberIndex);
        }

        if (CurrentPageIsEsram && !CurrentMappingIsEsram)
        {
            hr = MapSystemPagesRaw(CurrentMappingSize, m_pSystemMappingScratchList, m_pPageIndexScratchList);
            if (FAILED(hr))
            {
                m_Valid = false;
                return hr;
            }

            pDestMapping->PageCount += CurrentMappingSize;
            CurrentMappingSize = 0;
            CurrentMappingIsEsram = true;
        }
        else if (!CurrentPageIsEsram && CurrentMappingIsEsram)
        {
            hr = MapEsramPagesRaw(CurrentMappingSize, m_pEsramMappingScratchList, m_pPageIndexScratchList);
            if (FAILED(hr))
            {
                m_Valid = false;
                return hr;
            }

            pDestMapping->PageCount += CurrentMappingSize;
            pDestMapping->EsramPageCount += CurrentMappingSize;
            CurrentMappingSize = 0;
            CurrentMappingIsEsram = false;
        }

        // Add the current page index and number to the current mapping:
        m_pPageIndexScratchList[CurrentMappingSize] = PageNumberIndex;
        if (CurrentPageIsEsram)
        {
            m_pEsramMappingScratchList[CurrentMappingSize] = EsramPageNumber;
        }
        else
        {
            m_pSystemMappingScratchList[CurrentMappingSize] = SystemPageNumber;
        }
        ++CurrentMappingSize;
    }

    if (!CurrentMappingIsEsram)
    {
        hr = MapSystemPagesRaw(CurrentMappingSize, m_pSystemMappingScratchList, m_pPageIndexScratchList);
        if (FAILED(hr))
        {
            m_Valid = false;
            return hr;
        }
        pDestMapping->PageCount += CurrentMappingSize;
    }
    else
    {
        hr = MapEsramPagesRaw(CurrentMappingSize, m_pEsramMappingScratchList, m_pPageIndexScratchList);
        if (FAILED(hr))
        {
            m_Valid = false;
            return hr;
        }
        pDestMapping->PageCount += CurrentMappingSize;
        pDestMapping->EsramPageCount += CurrentMappingSize;
    }

    return S_OK;
}
