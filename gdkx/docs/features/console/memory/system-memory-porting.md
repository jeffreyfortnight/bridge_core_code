---
author: M-Stahl
title: "Porting your title to use the Microsoft Game Development Kit (GDK) memory manager"
description: "Describes how to port your title to use the Microsoft Game Development Kit (GDK) memory manager."
kindex: Porting your title to use the Microsoft Game Development Kit (GDK) memory manager
ms.author: mikester
ms.topic: article
edited: '08/18/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Porting your title to use the Microsoft Game Development Kit memory manager

## Comparison with and porting from Xbox One ERA 

The Microsoft Game Development Kit (GDK) memory manager shares many of the strengths of the Xbox One ERA OS memory manager while having a very different internal architecture. Tables later in this topic describe some of the differences and porting considerations.

### Memory organization

The Microsoft Game Development Kit (GDK) reorganizes how system memory use is accounted for to provide a simpler and more deterministic model for developers. In Xbox One ERA, the system shared memory usage with the game, making it difficult to evaluate the effective "title-addressable" memory size. Because of this, and because system usage wasn't predictable, games were required to leave an indeterminate amount of space for transient allocations made by the title code.

In the Microsoft Game Development Kit (GDK), platform binaries and transient allocations are charged to a system pool of memory that's separate from the title-addressable memory space.

However, the OS and platform code still make certain allocations from the title memory space, for example, graphics, audio buffers, and CPU/GPU page tables. The following diagram shows how memory is organized in Xbox One ERA and Microsoft Game Development Kit (GDK).

![Diagram of memory organization in Xbox One ERA and Microsoft Game Development Kit (GDK)](memory_organization.png)

### Memory page sizes

64 KB page sizes are supported similarly to Xbox One ERA. However, 4 MB pages are no longer available&mdash;use 2 MB pages instead.

> [!IMPORTANT]
> The Xbox One ERA OS used the `MEM_LARGE_PAGES` constant to describe 64 KB page sizes, while the Microsoft Game Development Kit (GDK) memory manager uses the same constant to describe 2 MB pages. This behavior matches that of 64-bit Windows.
> 
> To avoid the accidental use of the `MEM_LARGE_PAGES` flag in Xbox One ERA code that's ported to the Microsoft Game Development Kit (GDK), `MEM_LARGE_PAGES` is undefined by the Microsoft Game Development Kit (GDK) headers.

#### API porting

Convert the use of all `MEM_LARGE_PAGES` to `MEM_64K_PAGES`. (There's also a `#define` that you can use to restore the `MEM_LARGE_PAGES` constant if game code is already 2 MB-page&ndash;aware. See *xmem.h*.)

Convert the use of all `MEM_4MB_PAGES` to `MEM_2MB_PAGES`, taking care to update any constants you use that refer to 4 MB page sizes.  

### Tracking memory

The Microsoft Game Development Kit (GDK) has methods for tracking memory use to Xbox One ERA and enables titles to track Win32 heap allocations.

#### API porting

`TitleMemoryStatus`/`ToolingMemoryStatus` calls should be replaced with `XMemGetWorkingSetStatistics`.

`VirtualQuery` calls should be replaced with `XMemVirtualQuery`. It's very similar to `VirtualQuery`, but `XMemVirtualQuery` returns additional information that isn't available from `VirtualQuery`, including page size and ownership (system or game) of the memory. Additionally, use the `XMemFlags` field of `XMEM_BASIC_INFORMATION` instead of the `BaseAddress` to determine the nature of the memory (CPU, graphics, or tools).

### Virtual memory allocation

Xbox One ERA and the Microsoft Game Development Kit (GDK) have nearly identical support for basic allocation/free of virtual memory (similar to Windows). However, the specializations that are available on Xbox are accessed through a new API called `XMemVirtualAlloc`.  

#### API porting

`VirtualAlloc` for `MEM_TITLE`, `MEM_GRAPHICS`, replace `MEM_TOOL` with `XMemVirtualAlloc` and the appropriate `XMEM_` flag  (for example, `XMEM_CPU`, `XMEM_GRAPHICS`, and `XMEM_TOOL`).

### Physical memory allocation

Xbox One ERA and the Microsoft Game Development Kit (GDK) have similar capabilities to allocate and map physical pages. The functionality is implemented in new APIs (`XMemAllocatePhysicalPages`, `XMemMapPhysicalPages`, and `XMemFreePhysicalPages`). Like Xbox One ERA, the page numbers that are returned represent 64 KB pages. They can be mapped to 64 KB memory reservations directly, and groups of 32 consecutive pages can be mapped into 2 MB reservations. It's acceptable to inspect and sort the page numbers to obtain the groupings that you want (if necessary).

#### API porting

+ Replace `AllocateTitlePhysicalPages` calls with `XMemAllocatePhysicalPages`.
+ Replace `MapTitlePhysicalPages` calls with `XMemMapPhysicalPages`.
+ Replace `FreeTitlePhysicalPages` calls with `XMemFreePhysicalPages`.

#### Differences from Xbox One ERA

+ The handle to the current process isn't needed and has been removed as an argument.
+ The Xbox One ERA OS allowed physical pages to be mapped into any reservation, but the Microsoft Game Development Kit (GDK) OS doesn't. Virtual address reservations must use `XMemVirtualAlloc` and include the `XMEM_MAPPABLE` flag for `XMemMapPhysicalPages` to succeed.
+ `XMemMapPhysicalPages` no longer accepts page projections or cache attributes on the API call. Callers must explicitly reserve the destination address range as a separate operation.
+ To unmap physical pages, pass `NULL` as the page list to `XMemMapPhysicalPages` instead of using `VirtualFree(MEM_DECOMMIT)`.

### Graphics memory

For more information about the changes to graphics memory, see [Graphics memory overview](../features\graphics/graphics-memory-overview.md).

## Porting quick reference

### Converting VirtualAlloc to XMemVirtualAlloc

| Xbox One ERA (`VirtualAlloc`) `AllocationType` values| Microsoft Game Development Kit (GDK) (`XMemVirtualAlloc`) `XMemFlags` values |
| ------------------ | ----------------------------------- |
| `MEM_TITLE` | `XMEM_CPU` |
| `MEM_GRAPHICS` | `XMEM_GRAPHICS` |
| `MEM_TOOL` | `XMEM_TOOL` \| `XMEM_CPU` |
| `MEM_TOOL` \| `MEM_GRAPHICS` | `XMEM_TOOL` \| `XMEM_GRAPHICS` |

### Examples

| Xbox One ERA | Microsoft Game Development Kit (GDK) |
| -------------- | ------------------ |
| `VirtualAlloc(NULL, size, MEM_TITLE \| MEM_RESERVE, pageProtections);` | `XMemVirtualAlloc(NULL, size, MEM_RESERVE, XMEM_CPU, pageProtections);` |
| `VirtualAlloc(NULL, size,MEM_GRAPICS \| MEM_COMMIT, pageProtections);` | `XMemVirtualAlloc(NULL, size, MEM_COMMIT, XMEM_GRAPHICS, pageProtections);` |
| `VirtualAlloc(NULL,size, MEM_TOOL \| MEM_RESERVE, pageProtections);` | `XMemVirtualAlloc(NULL, size, MEM_RESERVE, XMEM_TOOL \| XMEM_CPU, pageProtections);` |
| `VirtualAlloc(NULL, size, MEM_TOOL \| MEM_GRAPHICS \| MEM_COMMIT, pageProtections);` | `XMemVirtualAlloc(NULL, size, MEM_COMMIT, XMEM_TOOL \| XMEM_GRAPHICS, pageProtections);` |

### Conversion of graphics allocation flags 

| Description | Xbox One ERA protection flags | Microsoft Game Development Kit (GDK) protection flags | `XMemAlloc` Type |
| ----------- | -------------------- | -------------------------------- | -------------- |
| "Garlic" memory: CPU writecombined and GPU noncoherent | `PAGE_READWRITE` \| `PAGE_WRITECOMBINE` | `PAGE_READWRITE` \| `PAGE_WRITECOMBINE` \| `PAGE_GRAPHICS_READWRITE` | `XALLOC_MEMTYPE_GRAPHICS_WRITECOMBINE` |
| "Onion" memory: CPU cached and GPU coherent| `PAGE_READWRITE` \| `PAGE_GPU_COHERENT` | `PAGE_READWRITE` \| `PAGE_GRAPHICS_COHERENT` \| `PAGE_GRAPHICS_READWRITE` | `XALLOC_MEMTYPE_GRAPHICS_CACHEABLE` |
| "Garlic" command buffer | `PAGE_READWRITE` \| `PAGE_WRITECOMBINE` \| `PAGE_GPU_EXECUTE` | `PAGE_READWRITE` \| `PAGE_WRITECOMBINE` \| `PAGE_GRAPHICS_EXECUTE_READWRITE` | `XALLOC_MEMTYPE_GRAPHICS_COMMAND_BUFFER_WRITECOMBINE` |
| "Cached Garlic" memory: CPU cached and GPU noncoherent and read-only | `PAGE_READWRITE` \| `PAGE_GPU_READONLY` | `PAGE_READWRITE` \| `PAGE_GRAPHICS_READONLY` | `XALLOC_MEMTYPE_GRAPHICS_CACHEABLE_NONCOHERENT_GPU_READONLY` |

### Converting physical page allocations 


| Xbox One ERA | Microsoft Game Development Kit (GDK) |
| -------------- | ------------------ |
| **AllocateTitlePhysicalPages**<br/><br/>`AllocateTitlePhysicalPages(GetCurrentProcess() MEM_LARGE_PAGES, count, array);` | **XMemAllocatePhysicalPages**<br/><br/>`XMemAllocatePhysicalPages(MEM_64K_PAGES, count, array);`|
| **MapTitlePhysicalPages**<br/><br/>`addr = VirtualAlloc(NULL, size, MEM_RESERVE, PAGE_READWRITE);`<br/>`MapTitlePhysicalPages(addr, count, MEM_GRAPHICS, PAGE_WRITECOMBINE \| PAGE_READWRITE, array);` | **XMemMapPhysicalPages**<br/><br/>`addr = XMemVirtualAlloc(NULL, size, MEM_RESERVE, XMEM_GRAPHICS \| XMEM_MAPPABLE, PAGE_WRITECOMBINE \| PAGE_READWRITE);`<br/>`XMemMapPhysicalPages(addr, count, array);` |
| **VirtualFree (for physical pages)**<br/><br/>`VirtualFree(addr, size, MEM_DECOMMIT);` | **XMemMapPhysicalPages (with null)**<br/><br/>`XMemMapPhysicalPages(addr, count, NULL);` |

</table>

### Converting XMemAlloc


| Xbox One ERA | Microsoft Game Development Kit (GDK) |
| -------------- | ------------------ |
| **XALLOC_PAGE_SIZE_4MB**<br/><br/>`MAKE_XALLOC_ATTRIBUTES(allocatorId, objectType, memoryType, XALLOC_PAGE_SIZE_4MB, alignment);` | **XALLOC_PAGE_SIZE_2MB**<br/><br/>`MAKE_XALLOC_ATTRIBUTES(allocatorId, objectType, memoryType, XALLOC_PAGE_SIZE_2MB, alignment, addr32bit);` |


### Address32BitMapping

The `XALLOC_ATTRIBUTES` struct has a new field called `Address32BitMapping`. Ensure that you're using `MAKE_XALLOC_ATTRIBUTES` or otherwise properly zero-initializing the entire structure. 

### Converting query APIs 

| Xbox One ERA | Microsoft Game Development Kit (GDK) |
| -------------- | ------------------ |
| **TitleMemoryStatus/ToolingMemoryStatus**<br/><br/>`TITLEMEMORYSTATUS status;`<br/>`status.dwLength = sizeof(status);`<br/><br/>`TitleMemoryStatus(&status);` | **XMemGetWorkingSetStatistics**<br/><br/>`XMEM_WORKING_SET_STATISTICS stats;`<br/>`XMemGetWorkingSetStatistics(&stats);` |
| **VirtualQuery/VirtualQueryEx**<br/><br/>`MEMORY_BASIC_INFORMATION info;`<br/>`VirtualQuery(addr, &info, sizeof(info));` | **XMemVirtualQuery**<br/><br/>`XMEM_BASIC_INFORMATION info;`<br/>`XMemVirtualQuery(GetCurrentProcess(), addr, &info);` |

