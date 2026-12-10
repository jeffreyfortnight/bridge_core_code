/*++

Copyright (c) Microsoft Corporation. All rights reserved.

--*/

#pragma once

#include "GXDK.h"


#ifdef __cplusplus
#define XMEM_EXTERN_C extern "C"
#else
#define XMEM_EXTERN_C
#endif

#ifdef _MSC_VER
    #define XMEM_ALLOCATOR __declspec(allocator)
#else
    #define XMEM_ALLOCATOR
#endif

#if defined(__cplusplus)
extern "C" {
#endif

// The Windows headers that ship with the GDK currently do not
// include this constant so it is duplicated here temporarily
// This will be removed when the Windows headers are updated.
#ifndef PAGE_GRAPHICS_NOCACHE
#define PAGE_GRAPHICS_NOCACHE           0x40000
#endif

//
// MEM_LARGE_PAGES is ambiguous because it is platform specific. 
// It currently refers to 2MB pages instead of 64KB pages as
// was the case in ERA.  The following prevents calling code from
// using MEM_LARGE_PAGES unintentionally and getting the size wrong
//

#define MEM_2MB_PAGES                0x20000000

#ifndef ALLOW_MEM_LARGE_PAGES

  #undef MEM_LARGE_PAGES
  #undef MEM_64K_PAGES
  #define MEM_64K_PAGES              (MEM_2MB_PAGES | MEM_PHYSICAL)

#endif

//
// MEM_4MB_PAGES was available in ERA but not supported and should
// be replaced with MEM_2MB_PAGES instead.
//

#undef MEM_4MB_PAGES

#define XMEM_CPU                     0x00000001ULL
#define XMEM_GRAPHICS                0x00000003ULL
#define XMEM_GRAPHICS_32BIT_ADDRESS  0x00000007ULL

#define XMEM_TOOL                    0x00000010ULL
#define XMEM_MAPPABLE                0x00000020ULL
#define XMEM_2MB_ALIGN               0x00000040ULL

#define XMEM_STANDARD_BANDWIDTH_REQUIRED     0x00000080ULL
#define XMEM_STANDARD_BANDWIDTH_PREFERRED    0x00000180ULL
#define XMEM_GPU_OPTIMAL_BANDWIDTH_REQUIRED  0x00000280ULL
#define XMEM_GPU_OPTIMAL_BANDWIDTH_PREFERRED 0x00000380ULL

//
// These are short-hand versions of the above
//

#define XMEM_STD_BW_REQ     (XMEM_STANDARD_BANDWIDTH_REQUIRED)
#define XMEM_STD_BW_PREF    (XMEM_STANDARD_BANDWIDTH_PREFERRED)
#define XMEM_GPU_OPTBW_REQ  (XMEM_GPU_OPTIMAL_BANDWIDTH_REQUIRED)
#define XMEM_GPU_OPTBW_PREF (XMEM_GPU_OPTIMAL_BANDWIDTH_PREFERRED)

#define XMEM_40BIT_ADDRESS           0x00007000ULL
#define XMEM_41BIT_ADDRESS           0x00006000ULL
#define XMEM_42BIT_ADDRESS           0x00005000ULL
#define XMEM_43BIT_ADDRESS           0x00004000ULL
#define XMEM_44BIT_ADDRESS           0x00003000ULL
#define XMEM_45BIT_ADDRESS           0x00002000ULL
#define XMEM_46BIT_ADDRESS           0x00001000ULL

#define XMEM_2MB_CLUSTERS            (MEM_2MB_PAGES)

ULONGLONG
WINAPI
XMemMakeTag(
    _In_ UINT32 Tag
    );

_Ret_maybenull_ _Post_writable_byte_size_(Size)
PVOID
WINAPI
XMemVirtualAlloc(
    _In_opt_ PVOID BaseAddress,
    _In_ SIZE_T Size,
    _In_ DWORD AllocationType,
    _In_ ULONGLONG XMemFlags,
    _In_ DWORD PageProtection
    );

BOOL
WINAPI
XMemAllocatePhysicalPages(
    _In_ ULONGLONG XMemFlags,
    _Inout_ PULONG_PTR NumberOfPages,
    _Out_writes_to_(*NumberOfPages, *NumberOfPages) PULONG_PTR PageArray
    );

typedef struct _XMEM_PHYSICAL_MEMORY_LAYOUT {
    ULONG_PTR LowestPageNumber;
    ULONG_PTR LowestPageNumberGpuOptimalBandwidth;
} XMEM_PHYSICAL_MEMORY_LAYOUT, *PXMEM_PHYSICAL_MEMORY_LAYOUT;

BOOL
WINAPI
XMemGetPhysicalMemoryLayout(
    _Inout_ PXMEM_PHYSICAL_MEMORY_LAYOUT layout
    );

BOOL
WINAPI
XMemMapPhysicalPagesScatter(
    _In_ PVOID *VirtualAddressArray,
    _In_ ULONG_PTR NumberOfPages,
    _In_reads_opt_(NumberOfPages) PULONG_PTR PageArray
    );

PVOID
WINAPI
XMemMapPhysicalPages(
    _In_ PVOID VirtualAddress,
    _In_ ULONG_PTR NumberOfPages,
    _In_reads_opt_(NumberOfPages) PULONG_PTR PageArray
    );

BOOL
WINAPI
XMemFreePhysicalPages(
    _In_ ULONG_PTR NumberOfPages,
    _In_reads_(NumberOfPages) PULONG_PTR PageArray
    );

typedef struct _XMEM_BASIC_INFORMATION {
    PVOID BaseAddress;
    PVOID AllocationBase;
    DWORD AllocationProtect;
    SIZE_T RegionSize;
    DWORD State;
    DWORD Protect;
    DWORD Type;
    ULONGLONG XMemFlags;
    DWORD TagCode;
    CHAR TagFourCC[4];
} XMEM_BASIC_INFORMATION, *PXMEM_BASIC_INFORMATION;

_Success_(return)
BOOL
WINAPI
XMemVirtualQuery(
    _In_ HANDLE Process,
    _In_opt_ PVOID Address,
    _Out_ PXMEM_BASIC_INFORMATION Buffer
    );

typedef struct _XMEM_WORKING_SET_STATISTICS {
  SIZE_T GameLimit;
  SIZE_T GameUsed;
  SIZE_T ToolsLimit;
  SIZE_T ToolsUsed;
  UINT32 StackUsed;
  UINT32 GameAllocatedPhysicalPageCount;
  SIZE_T GpuOptimalBandwidthLimit;
  SIZE_T GpuOptimalBandwidthUsed;
  SIZE_T ToolsGpuOptimalBandwidthLimit;
  SIZE_T ToolsGpuOptimalBandwidthUsed;
  UINT32 KernelPoolUsed;
  UINT32 KernelPoolLimit;
  UINT32 DirectStorageUsed;
  UINT32 FramePreserveBufferSize;
  SIZE_T GameUsedPeak;
  UINT32 GpuPageTableSize;
  UINT32 CpuPageTableSize;
  SIZE_T reserved1[2];
} XMEM_WORKING_SET_STATISTICS, *PXMEM_WORKING_SET_STATISTICS;

#define XMEM_WORKING_SET_TITLE       (0x20000001)
#define XMEM_WORKING_SET_TOOLS       (0x20000002)
#define XMEM_WORKING_SET_STACK       (0x20000004)
#define XMEM_WORKING_SET_KERNEL_POOL (0x20000008)
#define XMEM_WORKING_SET_CPU_PTE     (0x20000010)
#define XMEM_WORKING_SET_ALL         (XMEM_WORKING_SET_TITLE       | \
                                      XMEM_WORKING_SET_TOOLS       | \
                                      XMEM_WORKING_SET_STACK       | \
                                      XMEM_WORKING_SET_KERNEL_POOL | \
                                      XMEM_WORKING_SET_CPU_PTE)

BOOL
WINAPI
XMemGetWorkingSetStatistics(
   _In_ DWORD WorkingSetFlags,
   _Out_ PXMEM_WORKING_SET_STATISTICS Statistics
   );

BOOL
WINAPI
XMemIsToolsMemAvailable(
    VOID
    );

typedef enum _XMEM_TRANSFER_TYPE {
    XMemTransferTitleToSystem,
    XMemTransferToolsToSystem,
    XMemTransferToolsToTitle
} XMEM_TRANSFER_TYPE, *PXMEM_TRANSFER_TYPE;

BOOL
WINAPI
XMemTransferMemory(
    _In_ XMEM_TRANSFER_TYPE TransferType,
    _In_ SIZE_T TransferSize
    );

#define XMEM_HEAP_DEFAULT            0x00000000ULL     // baseAddr must be 0
#define XMEM_HEAP_TOOL               0x00000001ULL     // baseAddr must be 0
#define XMEM_HEAP_INPLACE            0x00000002ULL     // baseAddr must be provided
#define XMEM_HEAP_64K_PAGES          0x00000004ULL     // baseAddr must be 0

HANDLE
WINAPI
XMemCreateWin32Heap(
    _In_ ULONGLONG HeapFlags,
    _In_ PVOID baseAddress
    );

typedef
VOID
WINAPI
HEAP_TRACK_ALLOC_ROUTINE(
    _In_ HANDLE Heap,
    _In_ DWORD Flags,
    _In_ SIZE_T Size,
    _In_ PVOID Addr
    );

typedef HEAP_TRACK_ALLOC_ROUTINE *PHEAP_TRACK_ALLOC_ROUTINE;

typedef
VOID
WINAPI
HEAP_TRACK_REALLOC_ROUTINE(
    _In_ HANDLE Heap,
    _In_ DWORD Flags,
    _In_ SIZE_T Size,
    _In_ PVOID OldAddr,
    _In_ PVOID NewAddr
    );

typedef HEAP_TRACK_REALLOC_ROUTINE *PHEAP_TRACK_REALLOC_ROUTINE;

typedef
VOID
WINAPI
HEAP_TRACK_FREE_ROUTINE(
    _In_ HANDLE Heap,
    _In_ DWORD flags,
    _In_ PVOID addr
    );

typedef HEAP_TRACK_FREE_ROUTINE *PHEAP_TRACK_FREE_ROUTINE;

VOID
WINAPI
XMemSetWin32HeapTrackingHooks(
    _In_ PHEAP_TRACK_ALLOC_ROUTINE AllocRoutine,
    _In_ PHEAP_TRACK_REALLOC_ROUTINE ReAllocRoutine,
    _In_ PHEAP_TRACK_FREE_ROUTINE FreeRoutine
    );

typedef struct _XMEM_WIN32_HEAP_STATISTICS {
    SIZE_T SegmentCommitSize;
    SIZE_T LargeAllocCommitSize;
    SIZE_T reserved[6];
} WIN32_HEAP_STATISTICS, *PWIN32_HEAP_STATISTICS;

_Success_(return)
BOOL
WINAPI
XMemGetWin32HeapStatistics(
    _In_ HANDLE Heap,
    _Out_ PWIN32_HEAP_STATISTICS Statistics
    );

PVOID
XMemGetTitleHeap(
    VOID
    );

BOOL
XMemSetWin32HeapName(
    _In_ HANDLE Heap,
    _In_ PCSTR Buffer,
    _In_ SIZE_T SizeOfBuffer
    );

_Success_(return)
BOOL
XMemGetWin32HeapName(
    _In_      HANDLE Heap,
    _Out_     PSTR Buffer,
    _In_      SIZE_T SizeOfBuffer,
    _Out_opt_ PSIZE_T ReturnLength
    );

typedef enum _XMEM_OPTIONS {

    //
    // Description: If enabled, performs validation checks on memory returned by XMemAlloc
    // Type: Bool
    //
    eXMEMOPT_VALIDATE_XMEMALLOC = 0x1,

    //
    // Description: If enabled, tags (with XMemMakeTag) all XMemVirtualAlloc calls made by XMemAllocDefault
    // Type: Bool
    //
    eXMEMOPT_XMEMALLOCDEFAULT_TAG_VIRTUALALLOC = 0x2,

    //
    // Description: If enabled, the supplied FreeRoutine is called on HeapRealloc (used with XMemSetWin32HeapTrackingCallbacks)
    // Type: Bool
    //
    eXMEMOPT_RAISE_HEAPFREE_CALLBACK_ON_REALLOC = 0x3,

    //
    // Description: If enabled, prevents XMemAllocDefault from falling back to 64KB pages if it fails expand using 2MB pages (must be set prior to any calls to XMemAlloc)
    // Type: Bool
    //
    eXMEMOPT_XMEMALLOCDEFAULT_DISABLEPAGESIZEDEMOTION = 0x4,

    //
    // Description: If enabled, promotes all XMemAlloc/FreeDefault calls to XMemVirtualAlloc/VirtualFree to aid in catching use-after-free bugs
    // Type: Bool
    //
    eXMEMOPT_XMEMALLOCDEFAULT_TRAPUSEAFTERFREE = 0x5,

    //
    // Description: If enabled, limits XMemAllocDefault to using 64KB pages (and a smaller commit/decommit granularity) for it's internal heaps
    // Type: Bool
    //
    eXMEMOPT_XMEMALLOCDEFAULT_USE64KPAGES = 0x6,

    //
    // Description: If enabled, allows CreateFileMappingA/W to succeed when called with writeable flags
    // Type: Bool
    //
    eXMEMOPT_ALLOW_WRITEABLE_FILEMAPPINGS = 0x7,

    //
    // Description: If enabled, the XMem Tag Tree is set to the specified Int parameter in megabytes
    // Type: Int
    eXMEMOPT_SET_XMEM_TAG_TREE_SIZE = 0x8,

    //
    // Description: If enabled, an error is raised if an allocation is made after the XMem Tag Tree gets full
    // Type: Bool
    //
    eXMEMOPT_XMEM_WARN_WHEN_TAG_TREE_FULL = 0x9,

    eXMEMOPT_MAX = 0xFFFF,
} XMEM_OPTIONS;

typedef struct _XMEM_OPTION
{
    XMEM_OPTIONS Option;
    union {
        BOOL Bool;
        UINT64 Int;
        PVOID Pointer;
    } u;
} XMEM_OPTION, *PXMEM_OPTION;

VOID
XMemSetOption(
    _In_ XMEM_OPTION option
    );

//
// Memory allocation hooks
//

typedef enum _XALLOC_ALLOCATOR_IDS {
    eXALLOCAllocatorId_GameMin                  = 0,
    eXALLOCAllocatorId_GameMax                  = 127,
    eXALLOCAllocatorId_PlatformReservedMin      = 128,
    eXALLOCAllocatorId_D3D                      = 128,
    eXALLOCAllocatorId_Audio                    = 129,
    eXALLOCAllocatorId_Video                    = 130,
    eXALLOCAllocatorId_ApplicationClip          = 131,
    eXALLOCAllocatorId_SmartGlass               = 132,
    eXALLOCAllocatorId_Networking               = 133,
    eXALLOCAllocatorId_AppPlatform              = 134,
    eXALLOCAllocatorId_Input                    = 135,
    eXALLOCAllocatorId_ShellAPI                 = 136,
    eXALLOCAllocatorId_MultimediaControl        = 137,
    eXALLOCAllocatorId_COM                      = 138,
    eXALLOCAllocatorId_CpuProfilers             = 139,
    eXALLOCAllocatorId_WinRT                    = 140,
    eXALLOCAllocatorId_RPC                      = 141,
    eXALLOCAllocatorId_PIX                      = 142,
    eXALLOCAllocatorId_XMem                     = 143,
    eXALLOCAllocatorId_PlatformReservedMax      = 191,
    eXALLOCAllocatorId_MiddlewareReservedMin    = 192,
    eXALLOCAllocatorId_MiddlewareReservedMax    = 255
} XALLOC_ALLOCATOR_IDS;

#define XALLOC_PAGESIZE_4KB                         0
#define XALLOC_PAGESIZE_64KB                        1
#define XALLOC_PAGESIZE_2MB                         2

#define XALLOC_MEMTYPE_HEAP_CACHEABLE                                 0x0
#define XALLOC_MEMTYPE_GRAPHICS_WRITECOMBINE                          0x1
#define XALLOC_MEMTYPE_GRAPHICS_WRITECOMBINE_GPU_READONLY             0x2
#define XALLOC_MEMTYPE_GRAPHICS_CACHEABLE                             0x3
#define XALLOC_MEMTYPE_GRAPHICS_CACHEABLE_NONCOHERENT_GPU_READONLY    0x4
#define XALLOC_MEMTYPE_GRAPHICS_COMMAND_BUFFER_WRITECOMBINE           0x5
#define XALLOC_MEMTYPE_GRAPHICS_COMMAND_BUFFER_CACHEABLE              0x6
#define XALLOC_MEMTYPE_PHYSICAL_CACHEABLE                             0x7
#define XALLOC_MEMTYPE_PHYSICAL_WRITECOMBINE                          0x8
#define XALLOC_MEMTYPE_PHYSICAL_UNCACHED                              0x9
#define XALLOC_MEMTYPE_GRAPHICS_GPU_UNCACHED                          0xA
#define XALLOC_MEMTYPE_GRAPHICS_SHADER_CACHEABLE_NONCOHERENT          0xB
#define XALLOC_MEMTYPE_GRAPHICS_EXECUTABLE_WRITECOMBINE               0xC

#define XALLOC_ALIGNMENT_ANY                        0x0
#define XALLOC_ALIGNMENT_4                          0x2
#define XALLOC_ALIGNMENT_8                          0x3
#define XALLOC_ALIGNMENT_16                         0x4
#define XALLOC_ALIGNMENT_32                         0x5
#define XALLOC_ALIGNMENT_64                         0x6
#define XALLOC_ALIGNMENT_128                        0x7
#define XALLOC_ALIGNMENT_256                        0x8
#define XALLOC_ALIGNMENT_512                        0x9
#define XALLOC_ALIGNMENT_1K                         0xA
#define XALLOC_ALIGNMENT_2K                         0xB
#define XALLOC_ALIGNMENT_4K                         0xC
#define XALLOC_ALIGNMENT_8K                         0xD
#define XALLOC_ALIGNMENT_16K                        0xE
#define XALLOC_ALIGNMENT_32K                        0xF
#define XALLOC_ALIGNMENT_64K                        0x10
#define XALLOC_ALIGNMENT_128K                       0x11
#define XALLOC_ALIGNMENT_256K                       0x12
#define XALLOC_ALIGNMENT_512K                       0x13

#pragma warning(push)
#pragma warning(disable:4214)

typedef union _XALLOC_ATTRIBUTES {
    ULONGLONG Attributes;
    struct {
        ULONGLONG ObjectType:14;
        ULONGLONG PageSize:2;
        ULONGLONG AllocatorId:8;
        ULONGLONG Alignment:5;
        ULONGLONG MemoryType:4;
        ULONGLONG Address32BitMapping:1;
        ULONGLONG reserved:30;
    } s;
} XALLOC_ATTRIBUTES, *PXALLOC_ATTRIBUTES;

#pragma warning(pop)

FORCEINLINE
ULONGLONG
MAKE_XALLOC_ATTRIBUTES(
    _In_ ULONGLONG AllocatorId,
    _In_ ULONGLONG ObjectType,
    _In_ ULONGLONG MemoryType,
    _In_ ULONGLONG PageSize,
    _In_ ULONGLONG Alignment,
    _In_ ULONGLONG Address32BitMapping
    )
{
    XALLOC_ATTRIBUTES Attributes;

    Attributes.s.ObjectType = ObjectType;
    Attributes.s.AllocatorId = AllocatorId;
    Attributes.s.Alignment = Alignment;
    Attributes.s.MemoryType = MemoryType;
    Attributes.s.PageSize = PageSize;
    Attributes.s.Address32BitMapping = Address32BitMapping;
    Attributes.s.reserved = 0;

    return Attributes.Attributes;
}

typedef
_Ret_maybenull_ _Post_writable_byte_size_(Size)
PVOID
WINAPI
XMEMALLOC_ROUTINE(
    _In_ SIZE_T Size,
    _In_ ULONGLONG Attributes
    );

typedef XMEMALLOC_ROUTINE *PXMEMALLOC_ROUTINE;

typedef
VOID
WINAPI
XMEMFREE_ROUTINE(
    _In_ PVOID Address,
    _In_ ULONGLONG Attributes
    );

typedef XMEMFREE_ROUTINE *PXMEMFREE_ROUTINE;

typedef struct _XMEM_ALLOCATION_HOOKS {
    PXMEMALLOC_ROUTINE AllocRoutine;
    PXMEMFREE_ROUTINE FreeRoutine;
} XMEM_ALLOCATION_HOOKS, *PXMEM_ALLOCATION_HOOKS;


// Use XMEM_SET_ALLOCATION_HOOKS to register a handler for XMemAlloc and XMemFree
// The hooks are identified by an exported symbol named "__XMemAllocationHooks__" and only
// the EXE is checked for this symbol.  If the allocation hooks exist within a DLL, use
// an export forwarder for the symbol by adding the following to the EXE link command line:
//
//    /export:__XMemAllocationHooks__=DllName.__XMemAllocationHooks__
//
#define XMEM_SET_ALLOCATION_HOOKS(AllocRoutine, FreeRoutine) \
    XMEM_EXTERN_C __declspec(dllexport) XMEM_ALLOCATION_HOOKS __XMemAllocationHooks__ = { AllocRoutine, FreeRoutine };

#ifndef XMEM_ALLOW_DEPRECATED_APIS
__declspec(deprecated("XMemSetAllocationHooks is deprecated.  Use XMEM_SET_ALLOCATION_HOOKS instead.  You can #define XMEM_ALLOW_DEPRECATED_APIS to bypass this error temporarily."))
#endif
VOID
WINAPI
XMemSetAllocationHooks(
    _In_ PXMEMALLOC_ROUTINE AllocRoutine,
    _In_ PXMEMFREE_ROUTINE FreeRoutine
    );

XMEM_ALLOCATOR XMEMALLOC_ROUTINE XMemAlloc;
XMEMALLOC_ROUTINE XMemAllocDefault;
XMEMFREE_ROUTINE XMemFree;
XMEMFREE_ROUTINE XMemFreeDefault;

BOOL
WINAPI
XMemSetAllocationHysteresis(
    _In_ DWORD MemType,
    _In_ BOOL LargeHeap,
    _In_ SIZE_T Size
    );

BOOL
WINAPI
XMemPreallocateFreeSpace(
    _In_ DWORD MemType,
    _In_ BOOL LargeHeap
    );

SIZE_T
WINAPI
XMemGetAllocationHysteresis(
    _In_ DWORD MemType,
    _In_ BOOL LargeHeap
    );

typedef struct _XMEM_HEAP_STATISTICS {
    ULONG dwSize;
    ULONG dwPageGroupSize;
    SIZE_T dwMaximumAllocatedSize;
    SIZE_T dwMinimumFreeDepth;
    ULONG dwAllocationCount;
    ULONG dwFreeCount;
} XMEM_HEAP_STATISTICS, *PXMEM_HEAP_STATISTICS;

BOOL
WINAPI
XMemGetAllocationStatistics(
    _In_ DWORD MemType,
    _In_ BOOL LargeHeap,
    _Inout_ PXMEM_HEAP_STATISTICS Statistics
    );

_Success_(return == ERROR_SUCCESS)
UINT
WINAPI
XMemGetWriteWatch(
    _In_ DWORD dwFlags,
    _In_ PVOID lpBaseAddress,
    _In_ SIZE_T dwRegionSize,
    _Out_writes_to_opt_(*lpdwCount, *lpdwCount) PVOID* lpAddresses,
    _Inout_opt_ ULONG_PTR* lpdwCount,
    _Out_opt_ LPDWORD lpdwGranularity
    );

UINT
WINAPI
XMemResetWriteWatch(
    _In_ PVOID lpBaseAddress,
    _In_ SIZE_T dwRegionSize
    );

BOOL
WINAPI
XMemResumeWriteWatch(
    VOID
    );

#if defined(__cplusplus)
}
#endif

