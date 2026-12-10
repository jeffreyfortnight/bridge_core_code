---
author: jackell
title: "RegisterPagePool2X (Xbox One family)"
description: "Extension to RegisterPagePoolX"
kindex: RegisterPagePool2X
ms.author: jackell
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# RegisterPagePool2X (Xbox One family)  

Extension to [RegisterPagePoolX](../../id3d12device/methods/id3d12device_registerpagepoolx.md)

## Syntax  

```cpp
HRESULT RegisterPagePool2X(
  _In_ D3D12_GPU_VIRTUAL_ADDRESS PagePoolAddress,
  _In_ UINT PagePoolPageCount,
  _In_ D3D12XBOX_REGISTER_PAGE_POOL_FLAGS Flags,
  _Out_ HANDLE * pPagePoolHandle
)
```

### Parameters  

`PagePoolAddress`  
Type: _In_ D3D12_GPU_VIRTUAL_ADDRESS  

The base address of the page pool. The address must be 64KB page&ndash;aligned and in graphics memory, MEM_GRAPHICS.    

`PagePoolPageCount`  
Type: _In_ UINT  

The number of pages to be allocated in the page pool. The count must be non-zero, and the range must specify fully mapped memory.    

`Flags`  
Type: _In_ D3D12XBOX_REGISTER_PAGE_POOL_FLAGS  

Flags used to specify pool behavior [D3D12XBOX_REGISTER_PAGE_POOL_FLAGS](../../../enums/d3d12xbox_register_page_pool_flags.md)

`pPagePoolHandle`  
Type: _Out_ HANDLE *  

The address of a memory block that receives the handle to the page pool on successful registration. The handle can be used to later unregister the page pool by using [UnregisterPagePoolX](../../id3d12device/methods/id3d12device_unregisterpagepoolx.md).    

## Requirements  

**Header:** d3d12_x.h  
**Library:** d3d12_xs.lib  
**Supported platforms:** Xbox One family  

## See also  

[d3d12_x members](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
[ID3D12Device3](./id3d12device3_openexistingheapfromaddress_public.md)  


