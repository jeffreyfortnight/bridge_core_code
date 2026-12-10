---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_COMPUTE_SHADER_PARAMETERS (Xbox Series consoles)"
description: "Parameters used to specify which compute shader to debug live"
kindex: D3D12XBOX_LIVE_DEBUGGING_COMPUTE_SHADER_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_COMPUTE_SHADER_PARAMETERS (Xbox Series consoles)  

Parameters used to specify which compute shader to debug live if *Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_COMPUTE. First compute shader found is presented for debugging if nothing is specified.

## Syntax  

```cpp
struct D3D12XBOX_LIVE_DEBUGGING_COMPUTE_SHADER_PARAMETERS {
  D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS Flags;
  UINT ThreadID_X;
  UINT ThreadID_Y;
  UINT ThreadID_Z;
}
```

## Members  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS](../enums/d3d12xbox_live_debugging_shader_flags.md)  

 Allows specifying any or a particular compute shader

*ThreadID_X* &nbsp;&nbsp;\_In\_  
Type: UINT  

X dimension of the thread ID the compute shader is going to dispatch

*ThreadID_Y* &nbsp;&nbsp;\_In\_  
Type: UINT  

Y dimension of the thread ID the compute shader is going to dispatch

*ThreadID_Z* &nbsp;&nbsp;\_In\_  
Type: UINT  

Z dimension of the thread ID the compute shader is going to dispatch

## Remarks
Note that *ThreadID_X*, *ThreadID_Y* and *ThreadID_Z* can be used to search a particular compute shader based on the value of COMPUTE_PGM_RSRC2.TIDIG_COMP_CNT

| Value | Action |
| -------- | ----------- |
| 0 | Only *ThreadID_X* can be used to search the compute shader. *ThreadID_Y* and *ThreadID_Z* are 0 in this case. |
| 1 | *ThreadID_X* and *ThreadID_Y* can be used to search the compute shader. *ThreadID_Z* is 0 in this case. |
| 2 | *ThreadID_X*, *ThreadID_Y* and *ThreadID_Z* can be used to search the compute shader |
| 3 | No thread dimension can be used to search the compute shader. Behavior is similar to setting *Flags* to D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_ANY in this case |


Example 1 - Enable live debugging of any compute shader on a subsequent dispatch. Note that this is very useful when debugging a specific compute shader thread is not required.
```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_COMPUTE;
    liveDebugParams.CS.Flags = D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_ANY;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->Dispatch(5, 3, 2);
```

Example 2- Enable live debugging of a compute shader that is going to dispatch thread (27, 13, 0)
```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_COMPUTE;
    liveDebugParams.CS.ThreadID_X = 27;
    liveDebugParams.CS.ThreadID_Y = 13;
    liveDebugParams.CS.ThreadID_Z = 0;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->Dispatch(5, 3, 2);
```

## Requirements
*Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) should be set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_COMPUTE.

**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


