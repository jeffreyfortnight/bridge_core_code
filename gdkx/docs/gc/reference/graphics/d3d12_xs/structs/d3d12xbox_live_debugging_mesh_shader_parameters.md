---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_MESH_SHADER_PARAMETERS (Xbox Series consoles)"
description: "Parameters used to specify which mesh shader to debug live"
kindex: D3D12XBOX_LIVE_DEBUGGING_MESH_SHADER_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_MESH_SHADER_PARAMETERS (Xbox Series consoles)  

Parameters used to specify which mesh shader to debug live if *Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_MESH. First mesh shader found is presented for debugging if nothing is specified.

## Syntax  

```cpp
struct D3D12XBOX_LIVE_DEBUGGING_MESH_SHADER_PARAMETERS {
  D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS Flags;
  UINT ThreadID_X;
  UINT ThreadID_Y;
  UINT ThreadID_Z;
}
```

## Members  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS](../enums/d3d12xbox_live_debugging_shader_flags.md)

Allows specifying any or a particular mesh shader  

*ThreadID_X* &nbsp;&nbsp;\_In\_  
Type: UINT  

X dimension of the dispatch thread ID the mesh shader is going to execute  

*ThreadID_Y* &nbsp;&nbsp;\_In\_  
Type: UINT  

Must be 0 as Xbox Series consoles support only single dimension threads in mesh shaders

*ThreadID_Z*  \_In\_
Type: UINT  

Must be 0 as Xbox Series consoles support only single dimension threads in mesh shaders

## Remarks
Example 1 - Enable live debugging of any mesh shader on a subsequent dispatch

```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_MESH;
    liveDebugParams.MS.Flags = D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_ANY;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DispatchMesh(1, 1, 1);
```

Example 2- Enable live debugging of a particular mesh shader on a subsequent dispatch

```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_MESH;
    liveDebugParams.MS.ThreadID_X = 8;
    liveDebugParams.MS.ThreadID_Y = 0;
    liveDebugParams.MS.ThreadID_Z = 0;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DispatchMesh(1, 1, 1);
```

## Requirements  
*Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) should be set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_MESH.

**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


