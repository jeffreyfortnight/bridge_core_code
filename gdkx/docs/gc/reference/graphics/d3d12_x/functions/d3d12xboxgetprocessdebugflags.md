---
author: sdgmiller
title: "D3D12XboxGetProcessDebugFlags (Xbox One family)"
description: "Gets the current process debug flags."
kindex: D3D12XboxGetProcessDebugFlags
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XboxGetProcessDebugFlags (Xbox One family)  

Gets the current process debug flags.  

## Syntax  
  
```cpp
D3D12XBOX_PROCESS_DEBUG_FLAGS D3D12XboxGetProcessDebugFlags(  
)  
```  
  
### Parameters  
  
### Return value

Type: [D3D12XBOX_PROCESS_DEBUG_FLAGS](../enums/d3d12xbox_process_debug_flags.md)
  
The process debug flags that are currently set.  
  
## Remarks  
  
The current flags were established either as part of the device creation structure passed to [D3D12XboxCreateDevice](./d3d12xboxcreatedevice.md) or by subsequently calling [D3D12XboxSetProcessDebugFlags](./d3d12xboxsetprocessdebugflags.md).  
  
## Requirements  
  
**Header:** d3d12_x.h  
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)


