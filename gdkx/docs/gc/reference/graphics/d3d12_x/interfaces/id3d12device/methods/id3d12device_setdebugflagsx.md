---
author: sdgmiller
title: "SetDebugFlagsX (Xbox One family)"
description: "Sets the debugging options."
kindex:
- ID3D12Device::SetDebugFlagsX
- SetDebugFlagsX
ms.author: mattbron
ms.topic: reference
edited: 07/13/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::SetDebugFlagsX (Xbox One family)  

Sets the debugging options.  

## Syntax  
  
```cpp
void SetDebugFlagsX(  
         D3D12XBOX_DEBUG_FLAGS Flags  
)  
```  
  
### Parameters  
  
*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_DEBUG_FLAGS](../../../enums/d3d12xbox_debug_flags.md)  
  
Flags that specify the debugging options to set, as a bitwise-OR'd combination of **D3D12XBOX_DEBUG_FLAGS** enumeration constants.  
  
### Return value

Type: void

## Remarks
  
To set the options to use to debug a process, call [SetProcessDebugFlags](../../id3d12debug/methods/id3d12debug_setprocessdebugflags.md).

To enable the debug layer, call [EnableDebugLayer](https://learn.microsoft.com/windows/win32/api/d3d12sdklayers/nf-d3d12sdklayers-id3d12debug-enabledebuglayer).

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)


