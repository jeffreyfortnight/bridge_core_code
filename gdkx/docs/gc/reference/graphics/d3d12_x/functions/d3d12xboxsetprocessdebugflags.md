---
author: sdgmiller
title: "D3D12XboxSetProcessDebugFlags (Xbox One family)"
description: "Sets the options that will be used to debug a process."
kindex: D3D12XboxSetProcessDebugFlags
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XboxSetProcessDebugFlags (Xbox One family)  

Sets the options that are used to debug a process.  

## Syntax  
  
```cpp
HRESULT D3D12XboxSetProcessDebugFlags(  
         D3D12XBOX_PROCESS_DEBUG_FLAGS Flags  
)  
```  
  
### Parameters  
  
*Flags* &nbsp;&nbsp;  
Type: [D3D12XBOX_PROCESS_DEBUG_FLAGS](../enums/d3d12xbox_process_debug_flags.md)  

Bitwise-OR combination of [D3D12XBOX_PROCESS_DEBUG_FLAGS](../enums/d3d12xbox_process_debug_flags.md) values that specify the options to use to debug a process.  
  
### Return value

Type: HRESULT

Returns S_OK.

## Remarks

The flags are applied when the device is created. To retrieve the flags that are currently set, call [D3D12XboxGetProcessDebugFlags](./d3d12xboxgetprocessdebugflags.md).

## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  
  


