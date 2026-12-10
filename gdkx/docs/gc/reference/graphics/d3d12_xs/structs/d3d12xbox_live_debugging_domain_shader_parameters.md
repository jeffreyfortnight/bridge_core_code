---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_DOMAIN_SHADER_PARAMETERS (Xbox Series consoles)"
description: "Parameters used to specify which domain shader to debug live"
kindex: D3D12XBOX_LIVE_DEBUGGING_DOMAIN_SHADER_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_DOMAIN_SHADER_PARAMETERS (Xbox Series consoles)  

Parameters used to specify which domain shader to debug live if *Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_DOMAIN. First domain shader found is presented for debugging if nothing is specified.

## Syntax  

```cpp
struct D3D12XBOX_LIVE_DEBUGGING_DOMAIN_SHADER_PARAMETERS {
  D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS Flags;
  UINT PrimitiveID;
}
```

## Members  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS](../enums/d3d12xbox_live_debugging_shader_flags.md)

Allows specifying any or a particular domain shader  

*PrimitiveID* &nbsp;&nbsp;\_In\_  
Type: UINT  

Primitive ID the domain shader is going to execute  

## Remarks
Example 1 - Enable live debugging of any domain shader on a subsequent draw

```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_DOMAIN;
    liveDebugParams.DS.Flags = D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_ANY;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DrawIndexedInstanced(3, 1, 0, 0, 0);
```

Example 2- Enable live debugging of a particular domain shader on a subsequent draw

```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_DOMAIN;
    liveDebugParams.DS.PrimitiveID = 1;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DrawIndexedInstanced(3, 1, 0, 0, 0);
```

## Requirements  
*Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) should be set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_DOMAIN.

**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


