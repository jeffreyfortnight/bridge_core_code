---
author: sdgmiller
title: "RegisterPagePoolX (Xbox One family)"
description: "Registers a page pool so it can be used as a source for CopyPageMappingsX and similar functions."
kindex:
- ID3D12Device::RegisterPagePoolX
- RegisterPagePoolX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::RegisterPagePoolX (Xbox One family)  

Registers a page pool so it can be used as a source for **CopyPageMappingsX** and similar functions.  

## Syntax  
  
```cpp
HRESULT RegisterPagePoolX(  
         D3D12_GPU_VIRTUAL_ADDRESS PagePoolAddress,  
         UINT PagePoolPageCount,  
         HANDLE* pPagePoolHandle  
)  
```  
  
### Parameters  
  
*PagePoolAddress* &nbsp;&nbsp;\_In\_  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
The base address of the page pool. The address must be 64KB page&ndash;aligned and in graphics memory, MEM_GRAPHICS.  

*PagePoolPageCount* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
The number of pages to be allocated in the page pool. The count must be non-zero, and the range must specify fully mapped memory: either system memory or ESRAM.  

*pPagePoolHandle* &nbsp;&nbsp;\_Out\_  
Type: HANDLE*  
  
The address of a memory block that receives the handle to the page pool on successful registration. The handle can be used to later unregister the page pool by using [UnregisterPagePoolX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md).  
  
### Return value  
Type: HRESULT
  
E_OUTOFMEMORY if there's not enough memory for the page pool.

E_INVALIDARG if the arguments are invalid or if any are the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Remarks  
  
Page pool registration locks the physical pages in the pool so they can't be inadvertently freed until the page pool is unmapped. Attempts to use a page pool without previously registering it will cause errors during GPU page&ndash;mapping functions.  

Page pools need to be registered only once, to establish the pool; repeated registrations of the same page pool are not necessary.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  
[CopyPageMappingsX](../../id3d12commandqueue/methods/id3d12commandqueue_copypagemappingsx.md)  
[UnregisterPagePoolX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)


