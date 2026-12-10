---
author: sdgmiller
title: "CopyPageMappingsX (Xbox One family)"
description: "Manipulates the GPU page tables on the GPU timeline. It can be called on graphics and DMA command queues, but not on compute queues."
kindex: ID3D12CommandQueue::CopyPageMappingsX
ms.author: mattbron
ms.topic: reference
edited: 07/30/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::CopyPageMappingsX (Xbox One family)  

Manipulates the GPU page tables on the GPU timeline. You can call **CopyPageMappingsX** on graphics and DMA command queues but not on compute queues.

## Syntax  

```cpp
HRESULT CopyPageMappingsX(  
         D3D12_GPU_VIRTUAL_ADDRESS DestinationAddress,  
         UINT RangeCount,  
         const D3D12XBOX_PAGE_MAPPING_RANGE* pRanges,  
         D3D12_GPU_VIRTUAL_ADDRESS SourcePagePoolAddress,  
         UINT SourcePagePoolPageCount,  
         D3D12XBOX_PAGE_MAPPING_FLAGS Flags  
)  
```  

### Parameters  

*DestinationAddress* &nbsp;&nbsp;\_In\_  
Type: D3D12_GPU_VIRTUAL_ADDRESS  

The destination address as a **D3D12_GPU_VIRTUAL_ADDRESS** (UINT64).  

*RangeCount* &nbsp;&nbsp;\_In\_  
Type: UINT  

The number of mapping ranges.  

*pRanges* &nbsp;&nbsp;\_In\_reads\_(RangeCount)  
Type: [D3D12XBOX_PAGE_MAPPING_RANGE*](../../../structs/d3d12xbox_page_mapping_range.md)  

A pointer to an array of **D3D12XBOX_PAGE_MAPPING_RANGE** structures, of length *RangeCount*. The *RangeType* member of the structure specifies how the ranges are to be interpreted. For more information, see [D3D12XBOX_PAGE_MAPPING_RANGE_TYPE](../../../enums/d3d12xbox_page_mapping_range_type.md).  

*SourcePagePoolAddress* &nbsp;&nbsp;\_In\_  
Type: D3D12_GPU_VIRTUAL_ADDRESS  

The source address as a **D3D12_GPU_VIRTUAL_ADDRESS** (UINT64).  

If no mapping ranges with range types **D3D12XBOX_PAGE_MAPPING_RANGE_TYPE_INCREMENTING_PAGE_INDICES** or **D3D12XBOX_PAGE_MAPPING_RANGE_TYPE_CONSTANT_PAGE_INDEX** are set, then the **SourcePagePoolAddress** and **SourcePagePoolPageCount** parameters can both be 0. Otherwise, both **SourcePagePoolAddress** and **SourcePagePoolPageCount** must be nonzero, and **SourcePagePoolPageAddress** must be 64KB aligned  

*SourcePagePoolPageCount* &nbsp;&nbsp;\_In\_  
Type: UINT  

The source page count.  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_PAGE_MAPPING_FLAGS](../../../enums/d3d12xbox_page_mapping_flags.md)  

Flags that specify additional details about how pages are mapped.  

### Return value

Type: HRESULT

One of the [Direct3D 12 return codes](https://msdn.microsoft.com/library/windows/desktop/dn706075(v=vs.85).aspx).    

## Remarks  

This method is analogous to usage of **MapTitlePhysicalPages** and **D3DMapEsramMemory**, except the source pages are taken from an existing mapping instead of page number lists. The API copies 64KB page mappings from a source location to a destination location within the GPU page tables. CPU page tables are unmodified by this API. During each call to **CopyPageMappingsX**, the GPU pipeline is flushed before page table updates are performed, and the GPU TLB caches are flushed following the page table updates.  

The intended usage scenario for **CopyPageMappingsX** is as follows:  

1. At initialization time, prepare a "source page pool", which serves as the source of the page mapping copies.
   * Reserve a virtual memory range for the source page pool using [XMemVirtualAlloc](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xmem/functions/xmemvirtualalloc) with **MEM_64K_PAGES** | **MEM_RESERVE** for the **AllocationType** parameter, along with **XMEM_GRAPHICS** | **XMEM_MAPPABLE** for the **XMemFlags**.
   * If using system memory pages, allocate system memory pages using [XMemAllocatePhysicalPages](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xmem/functions/xmemallocatephysicalpages).
   * Map the system memory pages to the reserved address range using [XMemMapPhysicalPages](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xmem/functions/xmemmapphysicalpages), and/or map ESRAM pages to the reserved address range using D3DMapEsramMemory.
2. For each resource whose mappings need to be updated at runtime:
   1. Use the XG library to compute the size of the resource in 64KB pages.
   2. Reserve a virtual memory range for the resource using [XMemVirtualAlloc](https://learn.microsoft.com/gaming/gdk/_content/gc/reference/system/xmem/functions/xmemvirtualalloc) with **MEM_64K_PAGES** | **MEM_RESERVE** for the **AllocationType** parameter, along with **XMEM_GRAPHICS** | **XMEM_MAPPABLE** for the **XMemFlags**.
   3. Create a placement resource API object by passing the resource's reserved virtual address to [CreatePlacedResourceX](../../id3d12device/methods/id3d12device_createplacedresourcex.md).
3. At runtime, when mappings need to be updated, call **CopyPageMappingsX** on the command queue, copying mappings from the source page pool to the reserved address range of the resource.  

Each copy operation can be a combination of multiple contiguous mapping ranges performed across the destination address range. Each mapping range, described with a [D3D12XBOX_PAGE_MAPPING_RANGE](../../../structs/d3d12xbox_page_mapping_range.md) struct, specifies by type a page range within the source page pool, null mappings, or an instruction to skip the range.  

It wouldn't be a valid action to unmap the source page pool after creating GPU page mappings with **CopyPageMappingsX**. The title must ensure that as long as copied mappings are in use, the source page pool pages get mapped and not freed for reuse elsewhere. **CopyPageMappingsX** takes no type of a reference count or lock on the source pages.  

The benefits of using **CopyPageMappingsX** are its performance, and it allows for a mix of system, ESRAM, and null mappings in a single call (provided that the source page pool has a combination of established system and ESRAM mappings). Also, usage of a predefined source page pool helps ensure that the physical pages aren't accidentally released before the GPU does the mappings.  

The cost of using this API is that the source page pool needs to be established ahead of time.

## Requirements  

**Header:** d3d12_x.h

**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12CommandQueue](./id3d12commandqueue_beginevent_public.md)  
[ClearPageMappingsX](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md)  


