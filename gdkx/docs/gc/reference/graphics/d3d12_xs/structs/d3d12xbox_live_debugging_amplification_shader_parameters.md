---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_AMPLIFICATION_SHADER_PARAMETERS (Xbox Series consoles)"
description: "Parameters used to specify which amplification shader to debug live"
kindex: D3D12XBOX_LIVE_DEBUGGING_AMPLIFICATION_SHADER_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_AMPLIFICATION_SHADER_PARAMETERS (Xbox Series consoles)  

Parameters used to specify which amplification shader to debug live if *Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_AMPLIFICATION. First amplification shader found is presented for debugging if nothing is specified.

Note that support to live debug amplification shaders is not complete yet.

## Syntax  

```cpp
struct D3D12XBOX_LIVE_DEBUGGING_AMPLIFICATION_SHADER_PARAMETERS {
  D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS Flags;
  UINT ThreadID_X;
  UINT ThreadID_Y;
  UINT ThreadID_Z;
}
```

## Members  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS](../enums/d3d12xbox_live_debugging_shader_flags.md)

To be supported

*ThreadID_X* &nbsp;&nbsp;\_In\_  
Type: UINT  

To be supported  

*ThreadID_Y* &nbsp;&nbsp;\_In\_  
Type: UINT  

To be supported  

*ThreadID_Z* &nbsp;&nbsp;\_In\_  
Type: UINT  

To be supported  

## Requirements  
*Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) should be set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_AMPLIFICATION.

**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


