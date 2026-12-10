---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_VERTEX_SHADER_PARAMETERS (Xbox Series consoles)"
description: "Parameters used to specify which vertex shader to debug live"
kindex: D3D12XBOX_LIVE_DEBUGGING_VERTEX_SHADER_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_VERTEX_SHADER_PARAMETERS (Xbox Series consoles)  

Parameters used to specify which vertex shader to debug live if *Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_VERTEX. First vertex shader found is presented for debugging if nothing is specified. 

## Syntax  

```cpp
struct D3D12XBOX_LIVE_DEBUGGING_VERTEX_SHADER_PARAMETERS {
  D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS Flags;
  UINT VertexID;
  UINT InstanceID;
}
```

## Members  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS](../enums/d3d12xbox_live_debugging_shader_flags.md)

Allows specifying any or a particular vertex shader  

*VertexID* &nbsp;&nbsp;\_In\_  
Type: UINT  

Vertex ID the vertex shader is going to execute

*InstanceID* &nbsp;&nbsp;\_In\_  
Type: UINT  

Instance ID the vertex shader is going to execute

## Remarks
Note that *InstanceID* can be used to search a particular vertex shader only if SPI_SHADER_PGM_RSRC1_VS.VGPR_COMP_CNT = 3. Only *VertexID* is used otherwise.

Also note that vertex shaders are launched as a combined ES+GS wave of type GS for the VS-GS-PS configuration. The shader is initialized as a GS wave type, with the PC pointing to the ES part. This shader starting with the ES part is presented for live debugging the vertex shader.

Vertex shaders can also be launched as a combined LS+HS wave of type HS for the VS-HS-DS-PS configuration. The shader is initialized as a HS wave type, with the PC pointing to the LS part. This shader starting with the LS part is presented for live debugging the vertex shader.

Example 1 - Enable live debugging of any vertex shader on a subsequent draw

```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_VERTEX;
    liveDebugParams.VS.Flags = D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_ANY;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DrawIndexedInstanced(3, 1, 0, 0, 0);
```

Example 2- Enable live debugging of a particular vertex shader on a subsequent draw

```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_VERTEX;
    liveDebugParams.VS.VertexID = 2;
    liveDebugParams.VS.InstanceID = 0;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DrawIndexedInstanced(3, 1, 0, 0, 0);
```

## Requirements  
*Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) should be set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_VERTEX.

**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


