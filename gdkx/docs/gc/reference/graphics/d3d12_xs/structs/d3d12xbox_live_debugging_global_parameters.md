---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_GLOBAL_PARAMETERS (Xbox Series consoles)"
description: "Allows setting the type of live debugging and parameters specific to that debug type."
kindex: D3D12XBOX_LIVE_DEBUGGING_GLOBAL_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: 02/07/2023
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_GLOBAL_PARAMETERS (Xbox Series consoles)  

Allows setting the type of live debugging and flags corresponding to the conditions when live debugging should be enabled. 

Live debugging is limited to shader debugging currently. There are plans to extend it beyond shaders and provide live command buffer debugging as well in the near future.

## Syntax  

```cpp
struct D3D12XBOX_LIVE_DEBUGGING_GLOBAL_PARAMETERS {
  D3D12XBOX_LIVE_DEBUGGING_TYPE Type;
  D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS Flags;  
}
```

## Members  

*Type* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_TYPE](../enums/d3d12xbox_live_debugging_type.md)

Desired type of live debugging. Live debugging of shaders is supported currently.

*Flags*  &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_SHADER_GLOBAL_FLAGS](../enums/d3d12xbox_live_debugging_shader_global_flags.md)

Flags used to live debug a shader. Flags corresponding to numeric and memory exceptions are provided currently.


## Remarks


## Requirements
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)

[EnableLiveDebuggingX](../interfaces/ID3D12Device11/methods/id3d12device11_enablelivedebuggingx.md)

