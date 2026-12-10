---
author: sdgmiller
title: "D3D12XBOX_PAGE_MAPPING_RANGE_TYPE (Xbox One family)"
description: "Specifies the purpose of a page mapping range."
kindex: D3D12XBOX_PAGE_MAPPING_RANGE_TYPE
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PAGE_MAPPING_RANGE_TYPE (Xbox One family)  
  
Specifies the purpose of a page mapping range.  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PAGE_MAPPING_RANGE_TYPE
{  
    D3D12XBOX_PAGE_MAPPING_RANGE_TYPE_INCREMENTING_PAGE_INDICES = 0,  
    D3D12XBOX_PAGE_MAPPING_RANGE_TYPE_CONSTANT_PAGE_INDEX = 1,  
    D3D12XBOX_PAGE_MAPPING_RANGE_TYPE_NULL_PAGES = 2,  
    D3D12XBOX_PAGE_MAPPING_RANGE_TYPE_SKIP_RANGE = 3  
} D3D12XBOX_PAGE_MAPPING_RANGE_TYPE  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PAGE_MAPPING_RANGE_TYPE_INCREMENTING_PAGE_INDICES | The source page indices are computed from the start page index and are incremented upwards. For example, if *StartPageIndexInPool* is 5 and *PageCount* is 3, then the source pages copied from the source page pool are pages 5, 6, and 7. |  
| D3D12XBOX_PAGE_MAPPING_RANGE_TYPE_CONSTANT_PAGE_INDEX | The source page indices are a repetition of the start page index. |  
| D3D12XBOX_PAGE_MAPPING_RANGE_TYPE_NULL_PAGES | The destination page mappings in this range are set to null, for invalid page mapping. No reference to the source page pool is made. |  
| D3D12XBOX_PAGE_MAPPING_RANGE_TYPE_SKIP_RANGE | Skip this range when constructing the copies of the source-to-destination page mappings, and do not increment the destination of the copies. |  
  
## Remarks  
  
`D3D12XBOX_PAGE_MAPPING_RANGE_TYPE` specifies the purpose of a page mapping range. 
[D3D12XBOX_PAGE_MAPPING_RANGE](../structs/d3d12xbox_page_mapping_range.md) uses this enumeration. 
For more information about page mappings, see [CopyPageMappingsX](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_copypagemappingsx.md).
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Supported platforms:** Xbox One family  
  
## See also  
  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  

