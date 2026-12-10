---
author: mattbron
title: "D3D12XBOX_PAGE_MAPPING_FLAGS (Xbox Series consoles)"
description: "Flags that specify additional details about how pages are to be mapped by methods such as ID3D12CommandQueue::CopyPageMappingsX."
kindex: D3D12XBOX_PAGE_MAPPING_FLAGS
ms.author: mattbron
ms.topic: reference
edited: '08/08/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_PAGE_MAPPING_FLAGS (Xbox Series consoles)  

Flags that specify additional details about how pages are to be mapped by methods such as [ID3D12CommandQueue::CopyPageMappingsX](../../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_copypagemappingsx.md).  

## Syntax  
  
```cpp
typedef enum D3D12XBOX_PAGE_MAPPING_FLAGS
{  
    D3D12XBOX_PAGE_MAPPING_FLAG_NONE = 0,  
    D3D12XBOX_PAGE_MAPPING_FLAG_NO_HAZARD = 1,  
    D3D12XBOX_PAGE_MAPPING_FLAG_2MB_PAGES = 2,
} D3D12XBOX_PAGE_MAPPING_FLAGS  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12XBOX_PAGE_MAPPING_FLAG_NONE | No flags. |  
| D3D12XBOX_PAGE_MAPPING_FLAG_NO_HAZARD | Don't issue a GPU idle before updating the page mappings |  
| D3D12XBOX_PAGE_MAPPING_FLAG_2MB_PAGES | Use a page size of 2MB in the GPU page tables |  

  
## Remarks  
  
Currently, no flags are defined. In a function signature,  parameters of this type reserve an argument for future use.

The following methods use this enumeration:

* [ID3D12CommandQueue::CopyPageMappingsX](../../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_copypagemappingsx.md)
* [ID3D12CommandQueue::ClearPageMappingsX](../../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_clearpagemappingsx.md)  
* [ID3D12CommandQueue::CopyPageMappingsBatchX](../../d3d12_x/interfaces/id3d12commandqueue/methods/id3d12commandqueue_copypagemappingsbatchx.md)  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../../d3d12_x/d3d12_x_members.md)
  
