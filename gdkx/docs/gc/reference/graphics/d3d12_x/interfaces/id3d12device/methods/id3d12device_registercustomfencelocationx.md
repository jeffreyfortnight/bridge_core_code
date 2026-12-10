---
author: sdgmiller
title: "RegisterCustomFenceLocationX (Xbox One family)"
description: "Registers a memory location used for custom fence synchronization with the GPU hang reporting infrastructure."
kindex:
- ID3D12Device::RegisterCustomFenceLocationX
- RegisterCustomFenceLocationX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::RegisterCustomFenceLocationX (Xbox One family)  

Registers a memory location used for custom synchronization of fences with the infrastructure used to report GPU hangs.

## Syntax  
  
```cpp
UINT32 RegisterCustomFenceLocationX(  
         D3D12_GPU_VIRTUAL_ADDRESS FenceGpuAddress,  
         LPCWSTR pName  
)  
```  
  
### Parameters  
  
*FenceGpuAddress* &nbsp;&nbsp;\_In\_  
Type: D3D12_GPU_VIRTUAL_ADDRESS  
  
The address of the fence.  

*pName* &nbsp;&nbsp;\_In\_z\_  
Type: LPCWSTR  
  
When the name is stored in the driver's custom fence location table, the name's length, including the terminating null character, is clamped at 24 characters.  
  
### Return value

Type: UINT32
  
The return value is a handle that can be used to unregister the memory location by using [UnregisterCustomFenceLocationX](./id3d12device_unregistercustomfencelocationx.md). If a value of -1 (0xFFFFFFFF) is returned, the registration was unsuccessful.  
  
## Remarks  
  
If a GPU hang on a fence wait is detected, the address being waited upon is checked against the list of registered custom fence locations, to annotate the hang report with the memory location names.  

Registration of custom fences is functional only in debug and instrumented builds of the graphics driver. Up to 256 locations can be registered at a time. Setting the name of an [ID3D12Fence](https://learn.microsoft.com/windows/desktop/api/d3d12/nn-d3d12-id3d12fence) API object by using [ID3D12Object::SetName](https://learn.microsoft.com/windows/desktop/api/d3d12/nf-d3d12-id3d12object-setname) will use one of these 256 entries.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


