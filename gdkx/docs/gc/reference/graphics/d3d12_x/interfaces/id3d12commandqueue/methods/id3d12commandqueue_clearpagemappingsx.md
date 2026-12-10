---
author: sdgmiller
title: "ClearPageMappingsX (Xbox One family)"
description: "Clears page mappings."
kindex: ID3D12CommandQueue::ClearPageMappingsX
ms.author: mattbron
ms.topic: reference
edited: '08/06/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12CommandQueue::ClearPageMappingsX (Xbox One family)  

Clears page mappings.

## Syntax  
  
```cpp
HRESULT ClearPageMappingsX(  
         D3D12_GPU_VIRTUAL_ADDRESS DestinationAddress,  
         UINT PageCount,  
         D3D12XBOX_PAGE_MAPPING_FLAGS Flags  
)  
```  
  
### Parameters  
  
*DestinationAddress* &nbsp;&nbsp;\_In\_  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
The destination address as a **D3D12_GPU_VIRTUAL_ADDRESS** (UINT64). The address must be 64KB aligned.  

*PageCount* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The page count. Must be a value other than zero.

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_PAGE_MAPPING_FLAGS](../../../enums/d3d12xbox_page_mapping_flags.md)  
  
Flags that specify additional details about how pages are mapped.  
  
### Return value  
Type: HRESULT
  
One of the [Direct3D 12 return codes](https://msdn.microsoft.com/library/windows/desktop/dn706075(v=vs.85).aspx).

## Remarks

This function is the equivalent of calling [CopyPageMappingsX](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md) with a single page mapping range of **D3D12XBOX_PAGE_MAPPING_RANGE_TYPE_NULL_PAGES**.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12CommandQueue](./id3d12commandqueue_beginevent_public.md)  
[D3D12XBOX_PAGE_MAPPING_RANGE_TYPE](../../../enums/d3d12xbox_page_mapping_range_type.md)
  


