---
author: deepabh
title: "D3D12XBOX_LIVE_DEBUGGING_PIXEL_SHADER_PARAMETERS (Xbox Series consoles)"
description: "Parameters used to specify which pixel shader to debug live"
kindex: D3D12XBOX_LIVE_DEBUGGING_PIXEL_SHADER_PARAMETERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_LIVE_DEBUGGING_PIXEL_SHADER_PARAMETERS (Xbox Series consoles)  

Parameters used to specify which pixel shader to debug live if *Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) is set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_PIXEL. First pixel shader found is presented for debugging if nothing is specified.

## Syntax  

```cpp
struct D3D12XBOX_LIVE_DEBUGGING_PIXEL_SHADER_PARAMETERS {
  D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS Flags;
  UINT X;
  UINT Y;
}
```

## Members  

*Flags* &nbsp;&nbsp;\_In\_  
Type: [D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS](../enums/d3d12xbox_live_debugging_shader_flags.md)

Allows specifying any or a particular pixel shader

*X* &nbsp;&nbsp;\_In\_  
Type: UINT  

X coordinate of the pixel in the screen space the pixel shader is going to execute

*Y* &nbsp;&nbsp;\_In\_  
Type: UINT  

Y coordinate of the pixel in the screen space the pixel shader is going to execute

## Remarks
Note that *X* and *Y* can be used to search a particular pixel shader if SPI_PS_INPUT_ENA.POS_FIXED_PT_ENA = 1. However, this is set to 0 by default resulting in *X* and *Y* not being used while searching the pixel shader. The behavior is similar to setting *Flags* to D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_ANY.

Example 1 - Enable live debugging of any pixel shader on a subsequent draw

```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_PIXEL;
    liveDebugParams.PS.Flags = D3D12XBOX_LIVE_DEBUGGING_SHADER_FLAGS_ANY;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DrawIndexedInstanced(3, 1, 0, 0, 0);
```

Example 2- Enable live debugging of a pixel shader that is going to draw pixel (241, 465)

```cpp
bool debugLive = (m_FrameIndex == 500);

if (debugLive)
{
    D3D12XBOX_LIVE_DEBUGGING_PARAMETERS liveDebugParams{ 0 };
    liveDebugParams.Type = D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_PIXEL;
    liveDebugParams.PS.X = 241;
    liveDebugParams.PS.Y = 465;
    pCmdList6->EnableLiveDebuggingX(&liveDebugParams);
}
pCmdList->DrawIndexedInstanced(3, 1, 0, 0, 0);
```

## Requirements  
*Type* in [D3D12XBOX_LIVE_DEBUGGING_PARAMETERS](./d3d12xbox_live_debugging_parameters.md) should be set to D3D12XBOX_LIVE_DEBUGGING_SHADER_STAGE_PIXEL.

**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  


