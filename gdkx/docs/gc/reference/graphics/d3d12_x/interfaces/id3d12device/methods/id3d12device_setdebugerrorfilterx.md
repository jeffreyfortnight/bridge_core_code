---
author: sdgmiller
title: "SetDebugErrorFilterX (Xbox One family)"
description: "Applies validation error filtering targeted at the granularity of a DEBUG output message."
kindex:
- ID3D12Device::SetDebugErrorFilterX
- SetDebugErrorFilterX
ms.author: mattbron
ms.topic: reference
edited: '08/05/2019'
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::SetDebugErrorFilterX (Xbox One family)  

Sets validation error filtering for DEBUG output messages.

## Syntax  
  
```cpp
HRESULT SetDebugErrorFilterX(  
         UINT ErrorIdentifier,  
         D3D12XBOX_DEBUG_FILTER_FLAGS FilterFlags  
)  
```  
  
### Parameters  
  
*ErrorIdentifier* &nbsp;&nbsp;\_In\_  
Type: UINT  
  
Identifier of the error to filter.  

*FilterFlags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_DEBUG_FILTER_FLAGS](../../../enums/d3d12xbox_debug_filter_flags.md)  
  
Flags that specify the debugging options to set, as a bitwise-OR'd combination of **D3D12XBOX_DEBUG_FILTER_FLAGS**.  
  
### Return value

Type: HRESULT
  
One of the [Direct3D 12 return codes](https://learn.microsoft.com/windows/desktop/direct3d12/d3d12-graphics-reference-returnvalues).  
  
## Remarks  
  
In their output messages, errors produced by the DEBUG graphics driver include a bracketed 32-bit hexadecimal value used to identify individual failures and to apply targeted filtering to them.

A union of **D3D12XBOX_DEBUG_FILTER_FLAGS** allows control over whether:

* The debugger output is to be produced for an error
* The user-supplied DEBUG_CALLBACK is to be called
* The debugger is to be broken into
* A potential command list recording the failure is to be invalidated
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  
[SetDebugFlagsX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)  
[SetDebugCallbackX](./id3d12device_setdebugcallbackx.md)


