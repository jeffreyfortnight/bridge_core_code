---
author: M-Stahl
title: "Diagnostics and memory tracking"
description: "Describes diagnostics and memory tracking in the Microsoft Game Development Kit (GDK)."
kindex: Diagnostics and memory tracking
ms.author: mikester
ms.topic: article
edited: '08/17/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Diagnostics and memory tracking

The Xbox development environment provides developers with several tool choices to diagnose and optimize memory utilization (for example, PIX and Windows Performance Analyzer (WPA)).  

For the Microsoft Game Development Kit (GDK), a key design goal of the memory system is to ensure that it's possible to perform precise accounting of memory utilization from within game code. Our experience partnering with game developers has greatly influenced the design of these mechanisms. As a priority, Xbox provides support in areas that developers have traditionally struggled with measuring.  

The memory utilized by a game falls into many different categories.  Each requiring different techniques or strategies to compute.  The list below covers many of the categories.

1. Allocations made by game code through VirtualAlloc/XMemVirtualAlloc
2. Allocations made by the game through HeapAlloc
3. Allocations made by the game/OS through XMemAlloc
4. Memory consumed by thread local storage
5. Memory consumed by thread stacks
6. Memory consumed by executable code (DLLs/EXEs)
7. Memory used by CPU page tables
8. Memory used by GPU driver (page tables and frame preserve buffer)
9. Memory used by the Direct Storage driver (scratch buffer and queue memory)

Each category requires different techniques to track accurately from within game code.  The sections below provide details for computing costs associated with items #2-#9.  Item #1 is generally well tracked by game engines internally and through memory analysis tools such as PIX.

## Query overall memory use

The usage of the title partition can be queried at any time by using the [*XMemGetWorkingSetStatistics*](../../../reference/system/xmem/functions/xmemgetworkingsetstatistics.md) API. The output is the current memory usage of the title partition as well as the total size. As a result, the game can determine exactly how much memory it has allocated or has been allocated on its behalf within the OS.  

The following code example shows this usage.

```
    XMEM_WORKING_SET_STATISTICS stats = { 0 };
    XMemGetWorkingSetStatistics(XMEM_WORKING_SET_TITLE, &stats);
    sprintf(buf, "Currently using %I64d of %I64d bytes\n", stats.GameUsed, stats.GameLimit);
```

## Querying the state of memory from the debugger

While using the debugger, either attached to a running title, or from debugging a crash dump, it's possible to see a history of the amount of memory used as well as 
a history of allocations. Using Visual Studio enter `xmem.dll!XMemHistoryData` in the watch
window to view the data. If using WinDbg you can use `?? xmem!XMemHistoryData` in the
command window.

There are three main fields within the structure.  

* WorkingSetHistory - XMemGetWorkingSetStatistics is queried at regular intervals and the contents of the last eight queries is kept here.
* XMemHeaps - Pointers to the various heaps used by XMemAlloc. The structure definition can be found in the source code included with the GDK. `C:\Program Files (x86)\Microsoft GDK\\<version\>\GXDK\gameKit\Source\amd64\heap.c`. 
* EventHistory - A circular buffer containing the last 32 XMem memory allocations. The base address, size, page protection, and XMem flags.

> [!NOTE] 
> This information is only available in the debugger, it is not available to the title during execution.

## Track Win32 heap allocations

Although some games will have little to no code that deliberately uses the Win32 heap (instead, favoring their own heap implementations), the Win32 heap supplies memory for APIs such as `malloc`, and `new` (if not overridden) and is, therefore, important to include in memory accounting. A common source of Win32 heap usage comes from non-game&ndash;specific middleware, for example, which uses C-standard allocation routines that were very difficult to track at runtime in the Xbox One ERA OS.  

On the Microsoft Game Development Kit (GDK), there are several ways to account for Win32 heap allocations. The `XMemGetWin32HeapStatistics` API provides an exact commit size of an individual heap and is the most accurate way to account for the additional footprint overhead that's inherent in heaps due to padding and free lists. Additionally, the `XMemSetWin32HeapTrackingHooks` API can be used to obtain a runtime callback for every call to `HeapAlloc`/`HeapReAlloc`/`HeapFree` that's made by game code.

The following code example shows this usage.

```
// XMemGetWin32HeapStatistics example
WIN32_HEAP_STATISTICS whs;
if (XMemGetWin32HeapStatistics(GetProcessHeap(), &whs) == FALSE) {
    sprintf(buf, "The process heap is using %I64d bytes\n", whs.LargeAllocCommitSize + whs.SegmentCommitSize);
}

// XMemSetWin32HeapTrackingHooks eample
VOID
WINAPI
OnWin32HeapAlloc(HANDLE Heap, DWORD Flags, SIZE_T Size, PVOID Addr)
{
    // Heap Alloc tracking...
}

VOID
WINAPI
OnWin32HeapReAlloc(HANDLE Heap, DWORD Flags, SIZE_T Size, PVOID OldAddr, PVOID NewAddr)
{
    // Heap ReAlloc tracking...
}

VOID
WINAPI
OnWin32HeapFree(HANDLE Heap, DWORD flags, PVOID addr)
{
    // HeapFree tracking...
}

// Set tracking callbacks.
XMemSetWin32HeapTrackingHooks(OnWin32HeapAlloc, OnWin32HeapReAlloc, OnWin32HeapFree);

```
## Compute memory used by XMemAllocDefault

XMemAllocDefault uses 3 main strategies to satisfy allocation requests.  Allocations may be sent to HeapAlloc, handled internally in an XMem heap, or handled by a direct call to XMemVirtualAlloc.  See [XMemAllocDefault](../../../reference/system/xmem/functions/xmemallocdefault.md) for a more detailed description of when each of these options are used.

For the memory that is handled by HeapAlloc, the details in the previous section regarding the Win32 Heap can be applicable for runtime tracking.

For the memory that is handled by the internal XMem heaps, the [XMemGetAllocationStatistics](../../../reference/system/xmem/functions/xmemgetallocationstatistics.md) API enables accurate accounting of in-use memory.  Memory is allocated and freed in 4MB segments.

The following code example shows how to compute the memory usage for a single XMem heap.  Each memory type may have both a small and large block heap.
```
    const SIZE_T _4MB = (4 * 1024 * 1024);
    XMEM_HEAP_STATISTICS heapStats;
    XMemGetAllocationStatistics(XALLOC_MEMTYPE_GRAPHICS_WRITECOMBINE, FALSE, &heapStats);
    sprintf(buf, "The XALLOC_MEMTYPE_GRAPHICS_WRITECOMBINE small block heap uses %I64d Bytes\n", (heapStats.dwAllocationCount - heapStats.dwFreeCount) * _4MB);
```

For the memory that is allocated by a direct call to XMemVirtualAlloc a combination of XMemSetOption and XMemVirtualQuery is needed to compute the total memory usage.

```
       // To enable commit tracking
       XMEM_OPTION option;
       option.Option = eXMEMOPT_XMEMALLOCDEFAULT_TAG_VIRTUALALLOC;
       option.u.Bool = TRUE;
       XMemSetOption(option);

       // To query the total commit
       SIZE_T address = 0;
       SIZE_T commitSize = 0;
       XMEM_BASIC_INFORMATION info; = {};
       while (XMemVirtualQuery(GetCurrentProcess(), (PVOID)address, &info))
       {
              if ((info.State & MEM_COMMIT) &&
                     (*(PDWORD)(info.TagFourCC) == *(PDWORD)("XmVA"))) {

                     commitSize += info.RegionSize;
              }

              address += info.RegionSize;
       }

       sprintf(buf1, "Total XmVA commit size is: %I64d Bytes\n", commitSize);
```

## Compute memory use by Thread Stacks and Thread Local Storage (TLS)
Each thread contains two primary means of memory consumption that is local to the thread.  The stack space allocated for the thread and Thread Local Storage (TLS).  By default, the stack size of a thread is determined based on the [/STACK](/cpp/build/reference/stack-stack-allocations?view=msvc-170) parameter provided by the linker.  This can be overridden by using the dwStackSize parameters of [CreateThread](/windows/win32/api/processthreadsapi/nf-processthreadsapi-createthread).  On Xbox, a heap with a well-known name of "TLSHeap" is used exclusively for TLS allocations.  

The following code example shows how to determine the size of stack memory and TLS memory

```
// Compute the total memory used by thread stacks
XMEM_WORKING_SET_STATISTICS stats = { 0 };
XMemGetWorkingSetStatistics(XMEM_WORKING_SET_STACK, &stats);
UINT32 ThreadStackSize = stats.StackUsed;

// Compute the size of TLS
SIZE_T TLSsize;
int count = GetProcessHeaps(heapHandles);

for (int i = 0; i < count; ++i) {
  HANDLE heap = heapHandles[i];
  XMemGetWin32HeapName(heap, name, ARRAYSIZE(name));
  if (strcmp(name, "TLSHeap") != 0) continue;

  WIN32_HEAP_STATISTICS hs;
  XMemGetWin32HeapStatistics(heap, &hs);
  TLSsize = hs.SegmentCommitSize + hs.LargeAllocCommitSize;
}
```
> [!NOTE] 
> Most threads will use <32KB of stack space though it is typical for the primary threads of a game to require significantly more.  A common mistake game developers make is to increase the initial stack commit with the /STACK linker flag.  This setting applies to all threads, including thread pool threads, which can be numerous but typically will not require an increased stack size.


## Compute memory use by game code (DLLs/EXEs) 

The memory that's used by game code as well as memory mapped files can be computed at runtime by summing the size of the appropriate memory regions that are returned from `XMemVirtualQuery`. All executable images contain the `MEM_IMAGE` flag. Also, any memory charged to the title partition has a nonzero `XMemFlags` field. These values can be used to identify the memory that's used by executable code that's charged against the title partition versus the system partition.

The following code example shows this usage.
```
    XMEM_BASIC_INFORMATION info;
    BOOL status;
    SIZE_T address;
    SIZE_T titleModuleSize, systemModuleSize;

    address = 0;
    titleModuleSize = systemModuleSize = 0;

    do
    {
        status = XMemVirtualQuery((PVOID)address, &info);

        if (status != FALSE) {

            if ((info.Type & MEM_IMAGE) == MEM_IMAGE) {

                if (info.XMemFlags != 0) {

                    titleModuleSize += info.RegionSize;

                } else {

                    systemModuleSize += info.RegionSize;

                }
            }

            address += info.RegionSize;
        }

    } while (status != FALSE);

    sprintf(buf1, "Size of title modules is: %I64d bytes\n", titleModuleSize);
    sprintf(buf2, "Size of system modules is: %I64d bytes\n", systemModuleSize);
```

## Estimate memory used by CPU page tables, GPU page tables, GPU Frame Preserve Buffer and Direct Storage

The memory used by CPU and GPU page tables, the GPU frame preserve buffer, and Direct Storage scratch buffers and queues is allocated by the kernel on behalf of the title and, therefore, cannot participate in user callbacks through XMemAlloc.

The frame preserve buffer is used to, optionally, preserve a splashscreen through the duration of a call to [XLaunchNewGame](../../../reference/system/xgame/functions/xlaunchnewgame.md).  If a title does not use this API, or need a splashscreen preserved during a call to this API, this memory is not needed.  The default size for the frame preserve buffer is 10MB on Xbox One and 0MB on Scarlett.  See [D3DConfigureVirtualMemory](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/functions/d3dconfigurevirtualmemory) for more information on configuring the frame preserve buffer on Xbox One.


```
// Compute the total memory used CPU PTEs, GPU PTEs, Direct Storage 
XMEM_WORKING_SET_STATISTICS stats = { 0 };
XMemGetWorkingSetStatistics(XMEM_WORKING_SET_TITLE | XMEM_WORKING_SET_CPUPTE, &stats);

UINT32 cpuPteSize = stats.CpuPageTableSize;
UINT32 gpuPteSize = stats.GpuPageTableSize;
UINT32 gpuFpbSize = stats.FramePreserveBufferSize;
UINT32 directStorageSize = stats.DirectStorageUsed;
```
