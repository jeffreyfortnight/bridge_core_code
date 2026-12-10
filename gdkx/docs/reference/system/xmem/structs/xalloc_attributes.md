---
author: M-Stahl
title: "XALLOC_ATTRIBUTES"
description: "Contains values that describe the attributes of a memory allocation."
kindex: XALLOC_ATTRIBUTES
ms.author: dannych
ms.topic: reference
edited: 05/15/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XALLOC_ATTRIBUTES
  
Contains values that describe the attributes of a memory allocation.  
  
<a id="syntaxSection"></a>
  
## Syntax
  
```cpp
typedef union _XALLOC_ATTRIBUTES {  
    ULONGLONG Attributes;  
    struct {  
        ULONGLONG ObjectType : 14;  
        ULONGLONG PageSize : 2;  
        ULONGLONG AllocatorId : 8;  
        ULONGLONG Alignment : 5;  
        ULONGLONG MemoryType : 4;  
        ULONGLONG Address32BitMapping : 1;  
        ULONGLONG reserved : 30;  
    } s;  
} XALLOC_ATTRIBUTES, *PXALLOC_ATTRIBUTES;  
```  
  
<a id="membersSection"></a>
  
### Members
  
*Attributes*  
Type: ULONGLONG  
  
The attributes of the memory allocation.  
  
*ObjectType*  
Type: ULONGLONG  
  
The allocation type, as defined by the subsystem performing the memory allocation. For more information, see [ObjectType](#objecttypeSection).  
  
*PageSize*  
Type: ULONGLONG  
  
The allocated page size. For more information about allowed values, see [PageSize](#pagesizeSection).  
  
*AllocatorId*  
Type: ULONGLONG  
  
The allocator ID of the subsystem that performs the allocation. Each allocation is associated with an allocator ID, which identifies the subsystem that is requesting the allocation (or freeing) of memory. There are three potential sources of allocations: title, platform, and middleware components. For more information about allocator IDs, see [XALLOC_ALLOCATOR_IDS](../enums/xalloc_allocator_ids.md).  
  
*Alignment*  
Type: ULONGLONG  
  
The type of alignment required for the allocation. For more information about allowed values, see [Alignment](#alignmentSection).  
  
*MemoryType*  
Type: ULONGLONG  
  
The type of memory that is desired for the allocation. You can choose one of several GPU-visible page types and caching behaviors, versus values that are useful for CPU-only memory allocations. For more information about allowed values, see [MemoryType](#memorytypeSection).  
  
*Address32BitMapping*  
Type: ULONGLONG  
  
If set to 1, forces allocation to get an address that's below 4GB (required by the GPU, for example).  
  
*reserved*  
Type: ULONGLONG  
  
Reserved for internal use.  
  
<a id="remarksSection"></a>
  
## Remarks
  
This structure is used by the [XMEMALLOC_ROUTINE](../functions/xmemalloc_routine.md) and [XMEMFREE_ROUTINE](../functions/xmemfree_routine.md) syntax definitions for, respectively, memory allocation and de-allocation.  
  
> [!NOTE]
> Source code for the default implementation of [XMemAlloc](../functions/xmemalloc.md) and [XMemFree](../functions/xmemfree.md) is installed as part of the Microsoft Game Development Kit (GDK). For more information, see the `XMemAllocDefault` and `XMemFreeDefault` functions in `\GXDK\gameKit\Source\amd64\heap.c`.  
  
The following sections provide more information about allowed values and allocation details.

<a id="objecttypeSection"></a>
  
### ObjectType
  
The values of *ObjectType* are defined by the allocator that performs the allocation, and your title can use these values to either track different object types as they are allocated, or to vary the behavior of your allocator, depending on the type.  
  
For example, if you defined an allocator for your particle system, you might define your own allocator ID for your title as `TitleAllocatorID_ParticleSystem` and set it equal to 4, as well as a pool to contain particles that only collide with the ground-plane in your engine. This pool might have the *ObjectType* ID 2, because you already used 0 for emitters, and 1 for particles that do collide. It all depends on what precisely you want to track, and how your engine is structured.  
  
Alternatively, you may not define IDs with such coarse granularity; you could instead pivot on the allocator ID for different allocation behaviors, and use the *ObjectType* ID purely for tracking purposes, with each object type in your game having its own value, regardless of subsystem.  
  
The value for *ObjectType* must be an integer between 0 and 16383.  
  
<a id="memorytypeSection"></a>
  
### MemoryType
  
You can specify the type of memory to be allocated by setting the value of *MemoryType*. The *MemoryType* parameter must be set to one of the following values.  
  
| XALLOC_MEMTYPE | Value | Description |  
| :--- | :---: | :--- |  
| XALLOC_MEMTYPE_HEAP_CACHEABLE | 0x0 | Indicates that the memory block does not need to be GPU visible, and should be cached. |  
| XALLOC_MEMTYPE_GRAPHICS_WRITECOMBINE | 0x1 | Indicates that the memory block is mapped in the GPU page tables, and should act as write-combined memory. |  
| XALLOC_MEMTYPE_GRAPHICS_WRITECOMBINE_GPU_READONLY | 0x2 | Indicates that the memory block is read only, is mapped in the GPU page tables, and should act as write-combined memory. This memory is not GPU cache coherent. |  
| XALLOC_MEMTYPE_GRAPHICS_CACHEABLE | 0x3 | Indicates that the memory block is mapped in the GPU page tables, and should be cached and GPU cache coherent. |  
| XALLOC_MEMTYPE_GRAPHICS_CACHEABLE_NONCOHERENT_GPU_READONLY | 0x4 | Indicates that the memory block is mapped in the GPU page tables, and while CPU cached, this memory is not GPU cache coherent. Extra caution must be used with this memory type to avoid seeing stale cache lines on either the CPU or GPU. |  
| XALLOC_MEMTYPE_GRAPHICS_COMMAND_BUFFER_WRITECOMBINE | 0x5 | Indicates that the memory block is intended to be used as a GPU or DMA engine command-buffer, and should be write-combined. This memory is not GPU cache coherent. |  
| XALLOC_MEMTYPE_GRAPHICS_COMMAND_BUFFER_CACHEABLE | 0x6 | Indicates that the memory block is intended to be used as a GPU or DMA engine command-buffer, and should be cached and GPU cache coherent. |  
| XALLOC_MEMTYPE_PHYSICAL_CACHEABLE | 0x7 | Indicates that the memory block is physical and cacheable. |  
| XALLOC_MEMTYPE_PHYSICAL_WRITECOMBINE | 0x8 | Indicates that the memory block is physical and should act as write-combined memory. |  
| XALLOC_MEMTYPE_PHYSICAL_UNCACHED | 0x9 | Indicates that the memory block is physical and uncached. |  
| XALLOC_MEMTYPE_GRAPHICS_GPU_UNCACHED | 0xA | Indicates that the memory block is mapped in the GPU pages tables. The memory is accessed uncached by the GPU. |  
| XALLOC_MEMTYPE_GRAPHICS_SHADER_CACHEABLE_NONCOHERENT | 0xB | Indicates that the memory block is mapped in the GPU page tables for shader execution (read-only). The memory is not GPU cache coherent. |
| XALLOC_MEMTYPE_GRAPHICS_EXECUTABLE_WRITECOMBINE | 0xC | Indicates that the memory block is mapped in the GPU page tables for indirect arguments. The memory is CPU write combined, GPU exectuable and not GPU cache coherent. |  
  
<a id="pagesizeSection"></a>
  
### PageSize
  
You can specify the size of the pages used in the memory allocation by setting the value of *PageSize*. This parameter can have one of the values shown in the following table.  
  
| XALLOC_PAGESIZE | Value | Description |  
| :--- | :---: | :--- |  
| XALLOC_PAGESIZE_4KB | 0 | Allocate using 4 KB pages. |  
| XALLOC_PAGESIZE_64KB | 1 | Allocate using 64 KB pages. |  
| XALLOC_PAGESIZE_2MB | 2 | Allocate using 2 MB pages. |  
  
<a id="alignmentSection"></a>
  
### Alignment
  
By setting the value of *Alignment*, your code requests a specific alignment for the returned block of memory. You can also view this parameter as a value of 2*n*, where *n* is the desired alignment. It can have the values shown in the following table.  
  
> [!NOTE]
> The default allocator always returns a minimum of 16-byte alignment.
  
| XALLOC_ALIGNMENT |  
| :--- |  
| XALLOC_ALIGNMENT_ANY |  
| XALLOC_ALIGNMENT_4 |  
| XALLOC_ALIGNMENT_16 |  
| XALLOC_ALIGNMENT_32 |  
| XALLOC_ALIGNMENT_64 |  
| XALLOC_ALIGNMENT_128 |  
| XALLOC_ALIGNMENT_256 |  
| XALLOC_ALIGNMENT_512 |  
| XALLOC_ALIGNMENT_1K |  
| XALLOC_ALIGNMENT_2K |  
| XALLOC_ALIGNMENT_4K |  
| XALLOC_ALIGNMENT_8K |  
| XALLOC_ALIGNMENT_16K |  
| XALLOC_ALIGNMENT_32K |  
| XALLOC_ALIGNMENT_64K |  
| XALLOC_ALIGNMENT_128K |  
  
<a id="suballocationSection"></a>
  
### Non-Graphics Memory Sub-allocation
  
Non-graphics memory (memory allocated using XALLOC_MEMTYPE_HEAP_CACHEABLE) is sub-allocated based on the page size and alignment of the allocation.  
  
* 4 KB page size and 16-byte alignment:  
  * Allocations less than 4 KB are tightly packed  
  * Allocations greater than or equal to 4 KB are aligned to a multiple of 4 KB  
* 64 KB or 2 MB page size or an alignment other than 16-bytes:  
  * Allocations <= 4 KB are rounded up to a multiple of 256 bytes  
  * Allocations <= 64 KB are rounded up to a multiple of 2 KB  
  * Allocations <= 128 KB are rounded up to 128 KB  
  * All other allocations are rounded up to a boundary of 2 MB  
  
<a id="requirementsSection"></a>
  
## Requirements
  
**Header:** xmem.h  
  
**Supported platforms:** Xbox One family consoles and Xbox Series consoles  
  
<a id="seealsoSection"></a>
  
## See also
  
[Graphics memory overview for the GDK](../features\graphics/graphics-memory-overview.md)  
[XALLOC_ALLOCATOR_IDS](../enums/xalloc_allocator_ids.md)  
[XMEMALLOC_ROUTINE](../functions/xmemalloc_routine.md)  
[XMEMFREE_ROUTINE](../functions/xmemfree_routine.md)  
[XMem](../reference\system\xmem/xmem_members.md)  
  


