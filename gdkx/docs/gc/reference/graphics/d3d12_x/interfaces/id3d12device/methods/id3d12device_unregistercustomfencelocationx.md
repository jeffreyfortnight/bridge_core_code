---
author: sdgmiller
title: "UnregisterCustomFenceLocationX (Xbox One family)"
description: "Unregisters a memory location previously registered with RegisterCustomFenceLocationX."
kindex:
- ID3D12Device::UnregisterCustomFenceLocationX
- UnregisterCustomFenceLocationX
ms.author: mattbron
ms.topic: reference
edited: 07/13/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::UnregisterCustomFenceLocationX (Xbox One family)  

Unregisters a memory location previously registered with [RegisterCustomFenceLocationX](./id3d12device_registercustomfencelocationx.md).  

## Syntax  

```cpp
void UnregisterCustomFenceLocationX(  
         UINT32 Handle  
)  
```  

### Parameters  

*Handle* &nbsp;&nbsp;\_In\_  
Type: UINT32  

The handle returned by [RegisterCustomFenceLocationX](./id3d12device_registercustomfencelocationx.md).  

### Return value  
Type: void

## Requirements  

**Header:** d3d12_x.h

**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also  
[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


