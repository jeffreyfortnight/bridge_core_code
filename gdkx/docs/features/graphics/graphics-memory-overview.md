---
author: sdgmiller
title: "Xbox Series X&#124;S graphics memory overview"
description: "The graphics virtual memory system has been rebuilt for the Microsoft Game Development Kit (GDK). While the internals are all new, the broad feature set isn't greatly different from that of the Xbox One ERA title operating system."
kindex:
- Graphics memory overview
- overview, graphics memory
ms.author: mattlee
ms.topic: article
edited: 07/03/2019
ms.date: '08/01/2022'
permissioned-type: private
---

# Xbox Series X&#124;S graphics memory overview

## Introduction

The graphics virtual memory system has been rebuilt for the Microsoft Game Development Kit (GDK).  While the internals are all new, the broad feature set isn't greatly different from that of the Xbox One ERA operating system.
The feature set includes:
-    A unified CPU and GPU virtual address space for graphics memory, inhabiting the low 1,024 GB of the virtual address space, with the low 4 GB set aside for specific graphics allocations requiring 32-bit addresses.
-    A native 64 KB page size for graphics, as well as a larger 2 MB page size.
-    Graphics attributes specified at memory allocation time include read/write, execute, and GPU cache-coherent.
-    XMemAlloc, which is a flexible, fast user mode heap for graphics memory, including the ability to intercept allocations from various Xbox title libraries.
-    Title-accessible physical page allocation and mapping APIs.
-    Direct GPU access to the GPU page mappings via the Direct3D 12 tiled resources and page mapping extension APIs.
-    Title-controllable GPU page table memory allocation size, which is allocated at initialization time (no runtime allocations).

## Initializing the graphics memory system

Before allocating graphics memory, the title must initialize the graphics memory system in the kernel. This is a new requirement for the Microsoft Game Development Kit (GDK). The easiest way to initialize the graphics memory system is by creating a Direct3D 12 device via the [D3D12CreateDevice](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/functions/d3d12createdevice) API. If the title must allocate or reserve graphics memory before the Direct3D 12 device is created, the [D3D12ConfigureVirtualMemoryX](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_xs/functions/d3d12configurevirtualmemoryx) (Xbox Series X&#124;S)/[D3DConfigureVirtualMemory](/gaming/xbox-nda-docs/_content/gc/reference/graphics/d3d12_x/functions/d3dconfigurevirtualmemory) (Xbox One) API can also be used to initialize the graphics memory system. Creating a Direct3D 12 device is equivalent to calling **D3D12ConfigureVirtualMemoryX** with default parameters.

## New flags for allocating graphics memory

A new title API, [XMemVirtualAlloc](../../reference/system/xmem/functions/xmemvirtualalloc.md), has been introduced as a replacement for the extended VirtualAlloc present in Xbox One ERA. VirtualAlloc in the Microsoft Game Development Kit (GDK) is now restricted to "stock" platform behavior, identical to desktop Windows.

The standard VirtualFree API is used to release and/or decommit memory allocated with [XMemVirtualAlloc](../../reference/system/xmem/functions/xmemvirtualalloc.md). A new [XMemVirtualQuery](../../reference/system/xmem/functions/xmemvirtualquery.md) API has been added to retrieve the full set of CPU and GPU protection flags for a given virtual address.

[XMemVirtualAlloc](../../reference/system/xmem/functions/xmemvirtualalloc.md) takes a new combination of XMem flags that indicate requests for graphics and/or tool memory. An allocation flag of MEM_GRAPHICS for VirtualAlloc in Xbox One ERA is equivalent to an XMem flag of XMEM_GRAPHICS for [XMemVirtualAlloc](../../reference/system/xmem/functions/xmemvirtualalloc.md).

A new flag, **XMEM_GRAPHICS_32BIT_ADDRESS**, combined with XMEM_GRAPHICS, allocates graphics memory but restricts the auto-assigned virtual address to the 2 GB&ndash;4 GB range. Without the **XMEM_GRAPHICS_32BIT_ADDRESS** flag, auto assigned virtual addresses are above 4 GB and below the end of the range covered by the graphics page table (159 GB by default). The end virtual address of the graphics page tables is defined by the amount of memory dedicated to the graphics page tables and can be adjusted before the first graphics allocation by using the **D3D12ConfigureVirtualMemoryX** API.

The page size flags have also changed semantics. Xbox One ERA used MEM_LARGE_PAGES for 64 KB pages, and MEM_4MB_PAGES for 4 MB pages. The Microsoft Game Development Kit (GDK) now uses **MEM_64K_PAGES** for 64 KB pages, and **MEM_2MB_PAGES** for 2 MB pages. Note that existing title code using MEM_LARGE_PAGES has to be carefully and thoroughly updated to use MEM_64K_PAGES. Four MB pages aren't supported in the Microsoft Game Development Kit (GDK).

Finally, the page protection flags for graphics have also changed. The PAGE_GPU_* flags from Xbox One ERA have been replaced with a PAGE_GRAPHICS_* enumeration and a PAGE_GRAPHICS_COHERENT flag to better match the existing patterns for CPU page protections. All graphics allocations via XMemGraphics must include only one of the following protection flags:
- PAGE_GRAPHICS_NOACCESS          
- PAGE_GRAPHICS_READONLY          
- PAGE_GRAPHICS_READWRITE         
- PAGE_GRAPHICS_EXECUTE           
- PAGE_GRAPHICS_EXECUTE_READ      
- PAGE_GRAPHICS_EXECUTE_READWRITE

PAGE_GRAPHICS_COHERENT can be combined with any of the previously mentioned protection flags to indicate GPU coherent memory, also known as "onion" memory.

PAGE_GRAPHICS_NOCACHE can only be used on Xbox Series X&#124;S hardware and indicates that the memory should not be cached by the GPU (bypass caching). This memory flag is used for command buffer memory as well as fence writeback memory on Xbox Series X&#124;S. In the case of command buffer memory, it is critical that the command buffer prefetch hardware does not cache memory contents that have yet to be written by the CPU. In the case of fence writeback memory, where timely CPU visibility of writeback data is desired, setting GPU noncached will ensure that the end of pipe writebacks are immediately visible in memory to the CPU, instead of staying in a cache line within the GPU caches.

The following table shows the translation guide between Xbox One ERA and Microsoft Game Development Kit (GDK) flags used to allocate common graphics memory types, as well as the corresponding [XMemAlloc](../../reference/system/xmem/functions/xmemalloc.md) memory types.

| Description    | XMemAlloc type | Xbox One ERA protection flags | Microsoft Game Development Kit (GDK) protection flags | Xbox Series X&#124;S protection flags |
| --- | --- | --- | --- | --- |
| "Garlic" memory: CPU write-combined and GPU noncoherent | `XALLOC_MEMTYPE_GRAPHICS_WRITECOMBINE` | `PAGE_READWRITE | PAGE_WRITECOMBINE` | `PAGE_READWRITE | PAGE_WRITECOMBINE | PAGE_GRAPHICS_READWRITE` | `PAGE_READWRITE | PAGE_WRITECOMBINE | PAGE_GRAPHICS_READWRITE` |
| "Onion" memory: CPU cached and GPU coherent | `XALLOC_MEMTYPE_GRAPHICS_CACHEABLE` | `PAGE_READWRITE | PAGE_GPU_COHERENT` | `PAGE_READWRITE | PAGE_GRAPHICS_COHERENT | PAGE_GRAPHICS_READWRITE` | `PAGE_READWRITE | PAGE_GRAPHICS_COHERENT | PAGE_GRAPHICS_READWRITE` |
| "Garlic" command buffer | `XALLOC_MEMTYPE_GRAPHICS_COMMAND_BUFFER_WRITECOMBINE` | `PAGE_READWRITE | PAGE_WRITECOMBINE | PAGE_GPU_EXECUTE` | `PAGE_READWRITE | PAGE_WRITECOMBINE | PAGE_GRAPHICS_EXECUTE_READWRITE` | `PAGE_READWRITE | PAGE_WRITECOMBINE | PAGE_GRAPHICS_EXECUTE_READWRITE | PAGE_GRAPHICS_NOCACHE` |
| "Onion" command buffer | `XALLOC_MEMTYPE_GRAPHICS_COMMAND_BUFFER_CACHEABLE` | `PAGE_READWRITE | PAGE_GPU_EXECUTE | PAGE_GPU_COHERENT` | `PAGE_READWRITE | PAGE_GRAPHICS_EXECUTE_READWRITE | PAGE_GRAPHICS_COHERENT` | `PAGE_READWRITE | PAGE_GRAPHICS_EXECUTE_READWRITE | PAGE_GRAPHICS_NOCACHE | PAGE_GRAPHICS_COHERENT` |
| "Cached garlic" memory: CPU cached, GPU noncoherent, and read-only | `XALLOC_MEMTYPE_GRAPHICS_CACHEABLE_NONCOHERENT_GPU_READONLY` | `PAGE_READWRITE | PAGE_GPU_READONLY` | `PAGE_READWRITE | PAGE_GRAPHICS_READONLY` | `PAGE_READWRITE | PAGE_GRAPHICS_READONLY` |
| Fence writeback memory: CPU cached and GPU coherent | `XALLOC_MEMTYPE_GRAPHICS_GPU_UNCACHED` | n/a (used XALLOC_MEMTYPE_GRAPHICS_CACHEABLE) | `PAGE_READWRITE | PAGE_GRAPHICS_COHERENT | PAGE_GRAPHICS_READWRITE` | `PAGE_READWRITE | PAGE_GRAPHICS_COHERENT | PAGE_GRAPHICS_NOCACHE | PAGE_GRAPHICS_READWRITE` |

## XMemAlloc for the Microsoft Game Development Kit (GDK)

The XMemAlloc user mode memory heap has been brought to the Microsoft Game Development Kit (GDK) with minimal changes. It now lives in its own DLL (xmem.dll) and link library (xmem.lib). Existing XMemAlloc APIs, including [XMemAlloc](../../reference/system/xmem/functions/xmemalloc.md), [XMemFree](../../reference/system/xmem/functions/xmemfree.md), and [XMemSetAllocationHooks](../../reference/system/xmem/functions/xmemsetallocationhooks.md) are still present and work the same way they did in Xbox One ERA.

A new **Address32BitMapping** flag was added to the [XALLOC_ATTRIBUTES](../../reference/system/xmem/structs/xalloc_attributes.md) struct that's passed to [XMemAlloc](../../reference/system/xmem/functions/xmemalloc.md) and [XMemFree](../../reference/system/xmem/functions/xmemfree.md). The new flag indicates that the caller wants to allocate memory and that allocation must have a 32-bit address. The Microsoft Game Development Kit (GDK) Direct3D 12 user mode graphics driver uses this flag when creating specific memory allocations, including descriptor heaps and pipeline state object memory. These allocations are long-lived and are always 64 KB page aligned, so they don't need to be heaped. Instead, the allocation requests can be passed along to [XMemVirtualAlloc](../../reference/system/xmem/functions/xmemvirtualalloc.md) with the **XMEM_GRAPHICS_32BIT_ADDRESS** flag.  

The Direct3D 12 graphics driver in Xbox One ERA used a complicated, expensive mechanism behind the scenes to remap arbitrary title allocations into the 32-bit address space, leaving the XMemAlloc implementation and the title unaware of the need for 32-bit addresses. The Microsoft Game Development Kit (GDK) graphics driver has abandoned this complex system in favor of a much simpler, faster approach that clearly communicates the desire for a 32-bit allocation to the title and the XMemAlloc implementation.

## Direct3D 12.X descriptor heap memory changes

The Direct3D 12.X graphics driver on Xbox One ERA created a CPU cached and read only second memory alias for all GPU-visible descriptor heaps. Code that read from descriptors on the CPU used this cached read-only alias to improve CPU read performance.  This second memory alias is no longer present on the Microsoft Game Development Kit (GDK), so any CPU reads from GPU-visible descriptor heaps are uncached CPU reads from write-combined memory. Note that render target and depth stencil descriptor heaps (**D3D12_DESCRIPTOR_HEAP_TYPE_RTV** and **D3D12_DESCRIPTOR_HEAP_TYPE_DSV**) are always created as CPU cached memory, regardless of whether they're created as GPU-visible.

## Support for "Cached Garlic" memory on Xbox One and Xbox Series X&#124;S

On Xbox One, the Microsoft Game Development Kit (GDK) no longer supports the creation of memory mappings that are CPU cached and read-only, and GPU noncoherent and read-write. 
The Microsoft Game Development Kit (GDK) page protection flags used for this disallowed combination is **`PAGE_READONLY | PAGE_GRAPHICS_READWRITE`**.

On Xbox Series X&#124;S, the Microsoft Game Development Kit (GDK) supports the creation of all 3 types of cached, noncoherent memory mappings.
These 3 types are CPU read-write and GPU read-only, CPU read-only and GPU read-write, and CPU read-write and GPU read-write.
When using these types of graphics memory, special care must be taken to avoid memory corruption due to noncoherent caching by the CPU and the GPU.

Please keep the following rules in mind when using cached garlic memory:

1. Before reading or writing cached garlic memory, on the CPU or the GPU, flush the caches.
1. After the completion of writes to cached garlic memory, on the CPU or the GPU, flush the caches.
1. Use synchronization primitives to control exclusive write access to cached garlic memory.  Avoid simultaneous writes from more than one client.
1. When considering read/write access patterns, look at entire 64 byte cache lines at a time, as that size will be the unit of memory that is loaded into CPU and GPU caches, and written back out. It is not always possible to ensure partial cache line writes are generated by the CPU or the GPU, especially for cached memory.

Cached garlic memory, and all other CPU cached graphics memory, is created in the Microsoft Game Development Kit (GDK) memory manager as encrypted memory. 
The Xbox Series X&#124;S GPU is capable of writing to this type of memory but due to partial write inefficiencies with memory encryption, the peak noncoherent bandwidth may not always be achieved.

If you decide to use cached garlic memory in your title, ensure that you have an effective way to completely disable cached garlic for testing, replacing it with cached coherent graphics memory.
This capability will allow you to quickly determine if misuse of cached garlic is responsible for data corruption or GPU hangs.

## See also

[Graphics](gc-graphics-toc.md)
