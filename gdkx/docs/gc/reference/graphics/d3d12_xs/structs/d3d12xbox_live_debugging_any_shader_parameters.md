---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_ANY_SHADER_PARAMETERS (Xbox Series consoles)"
description: "Parameters used to specify any shader to debug live"
kindex: D3D12XBOX_LIVE_DEBUGGING_ANY_SHADER_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_ANY_SHADER_PARAMETERS (Xbox Series consoles)  

Parameters used to specify any shader to debug live if *Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_ANY. 
First shader found of any type is presented for debugging.

## Syntax  

```cpp
struct D3D12XBOX_LIVE_DEBUGGING_ANY_SHADER_PARAMETERS {
  D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS Flags;
}
```

## Members  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS](../enums/d3d12xbox_live_debugging_shader_flags.md)  

Allows specifying any shader


## Remarks

Example - Enable live debugging of any shader on a subsequent draw or dispatch. This is very handy as it adds minimal code to enable live debugging and is portable for different draws and dispatches.
```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    // liveDebugParams.Type is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_ANY as it is the default value
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DrawIndexedInstanced(3, 1, 0, 0, 0);
```

## Requirements
*Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) should not be set to anything other than D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_ANY.

**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


