---
author: sdgmiller
title: "RSSetDepthBiasX (Xbox One family)"
description: "Overrides the current PSO depth bias options, and sets new values."
kindex:
- ID3D12GraphicsCommandList::RSSetDepthBiasX
- RSSetDepthBiasX
ms.author: mattbron
ms.topic: reference
edited: 07/11/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12GraphicsCommandList::RSSetDepthBiasX (Xbox One family)  

Overrides the current pipeline state object (PSO) depth bias options, and sets new values.  

## Syntax  
  
```cpp
void RSSetDepthBiasX(  
         INT DepthBias,  
         FLOAT DepthBiasClamp,  
         FLOAT SlopeScaledDepthBias,  
         BOOL DepthClipEnable  
)  
```  
  
### Parameters  
  
*DepthBias* &nbsp;&nbsp;\_In\_  
Type: INT  
  
Overrides the current PSO depth bias, and adds new depth bias to a specified pixel. 

*DepthBiasClamp* &nbsp;&nbsp;\_In\_  
Type: FLOAT  
  
Overrides the current PSO depth bias clamp, and sets a new maximum depth bias for a pixel. 

*SlopeScaledDepthBias* &nbsp;&nbsp;\_In\_  
Type: FLOAT  
  
Overrides the current PSO slope scaled depth bias, and sets a new scalar on a specified pixel's slope. 

*DepthClipEnable* &nbsp;&nbsp;\_In\_  
Type: BOOL  
  
Overrides the current PSO *depth clip enable option, and sets a new one.
  
The hardware always performs x-clipping and y-clipping of rasterized coordinates. When **DepthClipEnable** is **true** (default), the hardware also performs z-clipping. That is, the hardware performs the last step of the following algorithm:  
   
```cpp
0 < w
-1 <= x <= w (or arbitrarily wider range if implementation uses a guard band to reduce clipping burden)
-1 <= y <= w (or arbitrarily wider range if implementation uses a guard band to reduce clipping burden)
0 <= z <= w  
```

When **DepthClipEnable** is **false**, the hardware does not perform z-clipping (the last step in the preceding algorithm) but still performs the first step, `0 < w`. Incorrect depth ordering might occur at a per-pixel level when z-clipping is disabled, but certain graphic techniques (such as decals and stencil shadows) can be implemented without handling complex special cases for geometry that goes beyond the back-clipping plane. 
  
### Return value

Type: void
  
## Remarks  
  
The PSO depth bias options are established by the [D3D12_RASTERIZER_DESC](https://learn.microsoft.com/windows/win32/api/d3d12/ns-d3d12-d3d12_rasterizer_desc) structure when the PSO is set. When **RSSetDepthBiasX** is called, the PSO depth bias settings are overridden until a new PSO is set.  

For more information about dept bias settings, see [Depth Bias](https://learn.microsoft.com/windows/win32/direct3d11/d3d10-graphics-programming-guide-output-merger-stage-depth-bias).
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12GraphicsCommandList](./id3d12graphicscommandlist_dispatchx.md)

