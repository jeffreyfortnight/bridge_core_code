---
author: M-Stahl
title: "XMem API contents"
description: "Reference material for memory APIs."
kindex:
- XMem
- reference, memory
ms.author: dannych
ms.topic: article
edited: 06/13/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# XMem
  
Reference material for memory APIs.  
  
  
## Functions  
  
| Function | Description |  
| --- | --- |  
| [PHEAP_TRACK_ALLOC_ROUTINE callback](./functions/pheap_track_alloc_routine.md) | Represents a tracking callback function for heap allocation. |  
| [PHEAP_TRACK_FREE_ROUTINE callback](./functions/pheap_track_free_routine.md) | Represents a tracking callback function for heap de-allocation. |  
| [PHEAP_TRACK_REALLOC_ROUTINE callback](./functions/pheap_track_realloc_routine.md) | Represents a tracking callback function for heap reallocation. |  
| [XMemAlloc](./functions/xmemalloc.md) | Represents an application-defined memory allocation callback function that replaces the default memory allocator. |  
| [XMEMALLOC_ROUTINE callback](./functions/xmemalloc_routine.md) | Defines the syntax of the memory allocation routines, [XMemAlloc](./functions/xmemalloc.md) and `XMemAllocDefault`. |  
| [XMemAllocatePhysicalPages](./functions/xmemallocatephysicalpages.md) | Allocates contiguous physical pages for the specified subject process. |  
| [XMemAllocDefault](./functions/xmemallocdefault.md) | The default memory allocation routine. |  
| [XMemCreateWin32Heap](./functions/xmemcreatewin32heap.md) | Creates a Win32 heap. |  
| [XMemFree](./functions/xmemfree.md) | Defines the memory deallocation routine. |  
| [XMEMFREE_ROUTINE callback](./functions/xmemfree_routine.md) | Defines the syntax of the memory de-allocation routines, [XMemFree](./functions/xmemfree.md) and `XMemFreeDefault`. |  
| [XMemFreeDefault](./functions/xmemfreedefault.md) | The default memory deallocate routine. |  
| [XMemFreePhysicalPages](./functions/xmemfreephysicalpages.md) | Releases pages allocated with [XMemAllocatePhysicalPages](./functions/xmemallocatephysicalpages.md) back to the memory manager. |  
| [XMemGetAllocationHysteresis](./functions/xmemgetallocationhysteresis.md) | Gets the hysteresis amount for a given heap, rounded up to an internal allocation boundary. |  
| [XMemGetAllocationStatistics](./functions/xmemgetallocationstatistics.md) | Gets the statistics for a given heap. |  
| [XMemGetPhysicalMemoryLayout](./functions/xmemgetphysicalmemorylayout.md) | Gets the physical memory layout. |  
| [XMemGetTitleHeap](./functions/xmemgettitleheap.md) | Returns a pointer to the title heap. |  
| [XMemGetWin32HeapName](./functions/xmemgetwin32heapname.md) | XMemGetWin32HeapName API documentation |  
| [XMemGetWin32HeapStatistics](./functions/xmemgetwin32heapstatistics.md) | Gets the statistics for a given Win32 heap. |  
| [XMemGetWorkingSetStatistics](./functions/xmemgetworkingsetstatistics.md) | Provides details of the exact usage of the memory in a title process. |  
| [XMemGetWriteWatch](./functions/xmemgetwritewatch.md) | XMemGetWriteWatch API documentaion |  
| [XMemIsToolsMemAvailable](./functions/xmemistoolsmemavailable.md) | Indicates whether tools memory is available. |  
| [XMemMakeTag](./functions/xmemmaketag.md) | Creates a 24-bit tag based on a four-character code. |  
| [XMemMapPhysicalPages](./functions/xmemmapphysicalpages.md) | Maps pages allocated by [XMemAllocatePhysicalPages](./functions/xmemallocatephysicalpages.md) into the virtual address space. |  
| [XMemMapPhysicalPagesScatter](./functions/xmemmapphysicalpagesscatter.md) | Maps physical pages into virtual memory. |  
| [XMemPreallocateFreeSpace](./functions/xmempreallocatefreespace.md) | Allocates free pages for a heap up to its hysteresis value. |  
| [XMemResetWriteWatch](./functions/xmemresetwritewatch.md) | XMemResetWriteWatch API documentation |  
| [XMemResumeWriteWatch](./functions/xmemresumewritewatch.md) | Informs XMem that the caller is ready to resume write-tracking after it has been suspended by a PIX GPU capture. |  
| [XMemSetAllocationHooks](./functions/xmemsetallocationhooks.md) | Used by titles to register memory allocation hooks. |  
| [XMemSetAllocationHysteresis](./functions/xmemsetallocationhysteresis.md) | Sets the hysteresis amount for a given heap, rounded up to an internal allocation boundary (4 MB). |  
| [XMemSetOption](./functions/xmemsetoption.md) | Sets a configuration setting for XMem. |  
| [XMemSetWin32HeapName](./functions/xmemsetwin32heapname.md) | XMemSetWin32HeapName API documentation |  
| [XMemSetWin32HeapTrackingHooks](./functions/xmemsetwin32heaptrackinghooks.md) | Sets tracking callback functions for memory allocation, reallocation, and deallocation of Win32 heaps. |  
| [XMemTransferMemory](./functions/xmemtransfermemory.md) | Transfers memory between partitions. |  
| [XMemVirtualAlloc](./functions/xmemvirtualalloc.md) | Reserves, commits, or changes the state of a region of pages in the virtual address space of the calling process. |  
| [XMemVirtualQuery](./functions/xmemvirtualquery.md) | Retrieves information about a range of pages in the virtual address space of the calling process. |  
  
## Structures  
  
| Structure | Description |  
| --- | --- |  
| [WIN32_HEAP_STATISTICS](./structs/win32_heap_statistics.md) | Contains statistics for a given heap. |  
| [XALLOC_ATTRIBUTES](./structs/xalloc_attributes.md) | Contains values that describe the attributes of a memory allocation. |  
| [XMEM_ALLOCATION_HOOKS](./structs/xmem_allocation_hooks.md) | Represents the hooks to memory allocation and de-allocation functions for a title. |  
| [XMEM_BASIC_INFORMATION](./structs/xmem_basic_information.md) | Contains information about a range of pages in the virtual address space of a process. |  
| [XMEM_HEAP_STATISTICS](./structs/xmem_heap_statistics.md) | Contains statistics for a given heap. |  
| [XMEM_OPTION](./structs/xmem_option.md) | Specifies the type and value of a memory option. |  
| [XMEM_PHYSICAL_MEMORY_LAYOUT](./structs/xmem_physical_memory_layout.md) | Contains details of the physical memory layout for the current console. |  
| [XMEM_WORKING_SET_STATISTICS](./structs/xmem_working_set_statistics.md) | Contains details of the exact usage of the memory in a game title process. |  
  
## Enumerations  
  
| Enumeration | Description |  
| --- | --- |  
| [XALLOC_ALLOCATOR_IDS](./enums/xalloc_allocator_ids.md) | Defines the range for the set of IDs for different types of allocators used by memory allocation routines. |  
| [XMEM_OPTIONS](./enums/xmem_options.md) | The XMEM_OPTIONS values are used as the Option parameter for the [XMEM_OPTION](./structs/xmem_option.md) struct. |  
| [XMEM_TRANSFER_TYPE](./enums/xmem_transfer_type.md) | Indicates where to transfer memory to and from. |  
  
## Macros  
  
| Macro | Description |  
| --- | --- |  
| [XMEM_SET_ALLOCATION_HOOKS](./macros/xmem_set_allocation_hooks.md) | Used by titles to register memory allocation hooks. |  

## Conceptual documentation

- [Xbox One Memory System](../features\console\memory/system-memory-overview.md)
- [Analyzing memory allocations](../../../features/console/memory/system-memory-diagnostics.md)
- [Memory management (Microsoft Game Development Kit (GDK) Porting Guide for Xbox Titles)](porting-guide-for-existing-ERA.md#MEMMGMT)

## See also  
[System API reference](../reference\system/gc-reference-system-toc.md)
  
  


