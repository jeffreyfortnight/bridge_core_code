---
author: sdgmiller
title: "SetDebugCallbackX (Xbox One family)"
description: "Sets the callback function to be invoked during debugging."
kindex:
- ID3D12Device::SetDebugCallbackX
- SetDebugCallbackX
ms.author: mattbron
ms.topic: reference
edited: 07/13/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::SetDebugCallbackX (Xbox One family)  

Sets the callback function to invoke during debugging.

## Syntax  
  
```cpp
void SetDebugCallbackX(  
         D3D12XBOX_DEBUG_CALLBACK pCallback  
)  
```  
  
### Parameters  
  
*pCallback* &nbsp;&nbsp;\_In\_opt\_  
Type: D3D12XBOX_DEBUG_CALLBACK  
  
Pointer to the callback function to be invoked during debugging.  
  
### Return value

Type: void
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  
[GetDebugFlagsX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)
  


