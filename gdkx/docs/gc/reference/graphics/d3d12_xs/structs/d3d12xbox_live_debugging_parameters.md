---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_PARAMETERS (Xbox Series consoles)"
description: "Allows setting the type of live debugging and parameters specific to that debug type."
kindex: D3D12XBOX_LIVE_DEBUGGING_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_PARAMETERS (Xbox Series consoles)  

Allows setting the type of live debugging and parameters specific to that debug type. 

Live debugging is limited to shader debugging currently. There are plans to extend it beyond shaders and provide live command buffer debugging as well in the near future.

## Syntax  

```cpp
struct D3D12XBOX_LIVE_DEBUGGING_PARAMETERS {
  D3D12XBOX_LIVE_DEBUGGING_TYPE Type;

  union  {
    D3D12XBOX_LIVE_DEBUGGING_ANY_SHADER_PARAMETERS ANY;
    D3D12XBOX_LIVE_DEBUGGING_COMPUTE_SHADER_PARAMETERS CS;
    D3D12XBOX_LIVE_DEBUGGING_PIXEL_SHADER_PARAMETERS PS;
    D3D12XBOX_LIVE_DEBUGGING_VERTEX_SHADER_PARAMETERS VS;
    D3D12XBOX_LIVE_DEBUGGING_GEOMETRY_SHADER_PARAMETERS GS;
    D3D12XBOX_LIVE_DEBUGGING_HULL_SHADER_PARAMETERS HS;
    D3D12XBOX_LIVE_DEBUGGING_DOMAIN_SHADER_PARAMETERS DS;
    D3D12XBOX_LIVE_DEBUGGING_AMPLIFICATION_SHADER_PARAMETERS AS;
    D3D12XBOX_LIVE_DEBUGGING_MESH_SHADER_PARAMETERS MS;
  }
}
```

## Members  

*Type* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_TYPE](../enums/d3d12xbox_live_debugging_type.md)

Desired type of live debugging. Live debugging of shaders is supported currently.

*ANY*  &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_ANY_SHADER_PARAMETERS](./d3d12xbox_live_debugging_any_shader_parameters.md)

Parameters used to live debug any shader if *Type* is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_ANY. The parameters consist of only flags.

*CS* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_COMPUTE_SHADER_PARAMETERS](./d3d12xbox_live_debugging_compute_shader_parameters.md)

Parameters used to specify which compute shader to debug live if *Type* is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_COMPUTE.

*PS* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_PIXEL_SHADER_PARAMETERS](../tools\tools-console\pix/pix.md)

Parameters used to specify which pixel shader to debug live if *Type* is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_PIXEL.

*VS* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_VERTEX_SHADER_PARAMETERS](./d3d12xbox_live_debugging_vertex_shader_parameters.md)

Parameters used to specify which vertex shader to debug live if *Type* is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_VERTEX.

*GS* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_GEOMETRY_SHADER_PARAMETERS](./d3d12xbox_live_debugging_geometry_shader_parameters.md)

Parameters used to specify which geometry shader to debug live if *Type* is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_GEOMETRY.

*HS* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_HULL_SHADER_PARAMETERS](./d3d12xbox_live_debugging_hull_shader_parameters.md)

Parameters used to specify which hull shader to debug live if *Type* is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_HULL.

*DS* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_DOMAIN_SHADER_PARAMETERS](./d3d12xbox_live_debugging_domain_shader_parameters.md)

Parameters used to specify which domain shader to debug live if *Type* is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_DOMAIN.

*AS* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_AMPLIFICATION_SHADER_PARAMETERS](./d3d12xbox_live_debugging_amplification_shader_parameters.md)

Parameters used to specify which amplification shader to debug live if *Type* is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_AMPLIFICATION.

*MS*  \_In\_
Type: [D3D12XBOX_LIVE_DEBUGGING_MESH_SHADER_PARAMETERS](./d3d12xbox_live_debugging_mesh_shader_parameters.md)

Parameters used to specify which mesh shader to debug live if *Type* is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_MESH.

## Remarks
*Type* has to be either D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_ANY or D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_COMPUTE if [EnableLiveDebuggingX](../interfaces/ID3D12CommandQueue/methods/id3d12commandqueue_enablelivedebuggingx.md) is called on an async compute command list.

## Requirements
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


