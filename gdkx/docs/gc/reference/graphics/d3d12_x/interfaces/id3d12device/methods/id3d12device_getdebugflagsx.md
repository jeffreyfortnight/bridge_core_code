---
author: sdgmiller
title: "GetDebugFlagsX (Xbox One family)"
description: "Gets the debugging options that are currently active."
kindex: ID3D12Device::GetDebugFlagsX
ms.author: mattbron
ms.topic: reference
edited: 07/20/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12Device::GetDebugFlagsX (Xbox One family)  

Gets the flags that represent the currently active debugging options.  

## Syntax  
  
```cpp
D3D12XBOX_DEBUG_FLAGS GetDebugFlagsX(  
)  
```  
  
### Parameters  

### Return value

Type: [D3D12XBOX_DEBUG_FLAGS](../../../enums/d3d12xbox_debug_flags.md)
  
Returns a bitwise-OR combination of **D3D12XBOX_DEBUG_FLAGS** values that indicate which debugging options are currently active.

## Remarks

For information on setting the debug flags, see [SetProcessDebugFlags](../../id3d12debug/methods/id3d12debug_setprocessdebugflags.md).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12Device](../gc\reference\graphics\d3d12\interfaces\id3d12device10/id3d12device10_public.md)  
[SetDebugFlagsX](../gc\reference\graphics\d3d12_x\interfaces\id3d12device/id3d12device.md)
  


