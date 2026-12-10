---
author: sdgmiller
title: "CopyPageMappingsBatchX (Xbox One family)"
description: "Maps memory page ranges into the GPU virtual address space as one or more batches."
kindex: ID3D12CommandQueue::CopyPageMappingsBatchX
ms.author: mattbron
ms.topic: reference
edited: '08/06/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::CopyPageMappingsBatchX (Xbox One family)  

Maps memory page ranges into the GPU virtual address space as one or more batches.

## Syntax  
  
```cpp
HRESULT CopyPageMappingsBatchX(  
         UINT BatchCount,  
         const D3D12XBOX_PAGE_MAPPING_BATCH* pBatches,  
         D3D12_GPU_VIRTUAL_ADDRESS SourcePagePoolAddress,  
         UINT SourcePagePoolPageCount,  
         D3D12XBOX_PAGE_MAPPING_FLAGS Flags  
)  
```  
  
### Parameters  
  
*BatchCount* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of batches to map.  

*pBatches* &nbsp;&nbsp;\_In\_reads\_(BatchCount)  
Type: [D3D12XBOX_PAGE_MAPPING_BATCH*](../../../structs/d3d12xbox_page_mapping_batch.md)  
  
A pointer to an array of **D3D12XBOX_PAGE_MAPPING_BATCH** structures that specify the batches to map. The length of the array is specified by **BatchCount**.  

*SourcePagePoolAddress* &nbsp;&nbsp;\_In\_  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
The base 64-bit GPU virtual address (UINT64) of the page pool from which page ranges are mapped.  

*SourcePagePoolPageCount* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of pages in the source page pool.  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_PAGE_MAPPING_FLAGS](../../../enums/d3d12xbox_page_mapping_flags.md)  
  
Flags that specify additional details about how pages are mapped.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://msdn.microsoft.com/library/windows/desktop/dn706075(v=vs.85).aspx).  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12CommandQueue](./id3d12commandqueue_beginevent_public.md)  
[CopyPageMappingsX](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md)


