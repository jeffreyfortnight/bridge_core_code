---
author: sdgmiller
title: "D3D12XBOX_PAGE_MAPPING_BATCH (Xbox One family)"
description: "Describes one or more memory page ranges to be mapped into the GPU virtual address space."
kindex: D3D12XBOX_PAGE_MAPPING_BATCH
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PAGE_MAPPING_BATCH (Xbox One family)  

Describes one or more memory page ranges to be mapped into the GPU virtual address space.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_PAGE_MAPPING_BATCH {  
    D3D12_GPU_VIRTUAL_ADDRESS DestinationAddress;  
    UINT RangeCount;  
    const D3D12XBOX_PAGE_MAPPING_RANGE* pRanges;  
} D3D12XBOX_PAGE_MAPPING_BATCH  
```
  
### Members  
  
*DestinationAddress*  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
The base 64-bit GPU virtual address (UINT64) at which mapping of the ranges will begin.  
  
*RangeCount*  
Type: UINT  
  
The number of ranges specified in **pRanges**.  
  
*pRanges*  
Type: const [D3D12XBOX_PAGE_MAPPING_RANGE*](./d3d12xbox_page_mapping_range.md)  
  
A pointer to an array of **D3D12XBOX_PAGE_MAPPING_RANGE** structures that specify the ranges to be mapped. The length of the array is specified by **RangeCount**.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[CopyPageMappingsBatchX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_copypagemappingsbatchx.md)  
  


