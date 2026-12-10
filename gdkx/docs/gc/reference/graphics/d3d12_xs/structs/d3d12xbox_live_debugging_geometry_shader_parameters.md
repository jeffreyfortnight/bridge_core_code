---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_GEOMETRY_SHADER_PARAMETERS (Xbox Series consoles)"
description: "Parameters used to specify which geometry shader to debug live"
kindex: D3D12XBOX_LIVE_DEBUGGING_GEOMETRY_SHADER_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_GEOMETRY_SHADER_PARAMETERS (Xbox Series consoles)  

Parameters used to specify which geometry shader to debug live if *Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_GEOMETRY. First geometry shader found is presented for debugging if nothing is specified.

## Syntax  

```cpp
struct D3D12XBOX_LIVE_DEBUGGING_GEOMETRY_SHADER_PARAMETERS {
  D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS Flags;
  UINT PrimitiveID;
  UINT InstanceID;
}
```

## Members  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS](../enums/d3d12xbox_live_debugging_shader_flags.md)

Allows specifying any or a particular geometry shader  

*PrimitiveID* &nbsp;&nbsp;\_In\_  
Type: UINT  

Primitive ID the geometry shader is going to execute

*InstanceID* &nbsp;&nbsp;\_In\_  
Type: UINT  

Instance ID the geometry shader is going to execute

## Remarks
Note that *PrimitiveID* can be used to search a particular geometry shader if the value of SPI_SHADER_PGM_RSRC1_GS.GS_VGPR_COMP_CNT is 3.
Similarly, *InstanceID* can be used to search a particular geometry shader if VGT_GS_INSTANCE_CNT.ENABLE is true and VGT_GS_INSTANCE_CNT.CNT is non-zero. The behavior is similar to setting *Flags* to D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_ANY if neither can be used to search the geometry shader.

Also note that geometry shaders are launched as a combined ES+GS wave of type GS. The shader is initialized as a GS wave type, with the PC pointing to the ES part. The shader executes the ES part first, then upon completion executes the GS part. It can be useful to debug both the parts to understand the interaction and check if issues in the GS part, if any, stem from the ES part. So the complete shader starting with the ES part is presented for live debugging the geometry shader.

Example 1 - Enable live debugging of any geometry shader on a subsequent draw

```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_GEOMETRY;
    liveDebugParams.GS.Flags = D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_ANY;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DrawIndexedInstanced(3, 1, 0, 0, 0);
```

Example 2- Enable live debugging of a particular geometry shader on a subsequent draw

```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_GEOMETRY;
    liveDebugParams.GS.PrimitiveID = 1;
    liveDebugParams.GS.InstanceID = 0;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DrawIndexedInstanced(3, 1, 0, 0, 0);
```

## Requirements  
*Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) should be set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_GEOMETRY.

**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


