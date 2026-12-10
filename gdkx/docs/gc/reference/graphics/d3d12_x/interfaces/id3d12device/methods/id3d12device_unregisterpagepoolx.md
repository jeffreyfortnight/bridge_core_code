---
author: sdgmiller
title: "UnregisterPagePoolX (Xbox One family)"
description: "Unregisters a previously registered page pool."
kindex:
- ID3D12Device::UnregisterPagePoolX
- UnregisterPagePoolX
ms.author: mattbron
ms.topic: reference
edited: 07/13/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::UnregisterPagePoolX (Xbox One family)  

Unregisters a previously registered page pool.   

## Syntax  

```cpp
HRESULT UnregisterPagePoolX(  
         HANDLE PagePoolHandle  
)  
```  

### Parameters  

*PagePoolHandle* &nbsp;&nbsp;\_In\_  
Type: HANDLE  

The handle to the page pool to be unregistered.  

### Return value  
Type: HRESULT

One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).  

## Remarks  

When a page pool is unregistered, its physical pages are unlocked and can be freed via decommit/release, by using VirtualFree. After a page pool is unregistered, it can no longer be used as a source pool for GPU page-table mapping functions such as CopyPageMappingX and for similar functions.  

## Requirements  

**Header:** d3d12_x.h

**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also  
[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


