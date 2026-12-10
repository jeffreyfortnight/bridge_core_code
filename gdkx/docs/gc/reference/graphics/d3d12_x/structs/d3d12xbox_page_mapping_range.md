---
author: sdgmiller
title: "D3D12XBOX_PAGE_MAPPING_RANGE (Xbox One family)"
description: "Describes a page-mapping range."
kindex: D3D12XBOX_PAGE_MAPPING_RANGE
ms.author: mattbron
ms.topic: reference
edited: 07/04/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PAGE_MAPPING_RANGE (Xbox One family)  

Describes a page-mapping range.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_PAGE_MAPPING_RANGE {  
    D3D12XBOX_PAGE_MAPPING_RANGE_TYPE RangeType;  
    UINT StartPageIndexInPool;  
    UINT PageCount;  
} D3D12XBOX_PAGE_MAPPING_RANGE  
```
  
### Members  
  
*RangeType*  
Type: [D3D12XBOX_PAGE_MAPPING_RANGE_TYPE](../enums/d3d12xbox_page_mapping_range_type.md)  
  
Range type specified by **D3D12XBOX_PAGE_MAPPING_RANGE_TYPE**.  
  
*StartPageIndexInPool*  
Type: UINT  
  
The index of the first page in the pool for the range.  
  
*PageCount*  
Type: UINT  
  
The number of pages in the range.  
  
## Remarks  
  
This structure is used by the [CopyPageMappingsX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_copypagemappingsx.md) method.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)
  
  

