---
author: sdgmiller
title: "D3D12XBOX_SHADING_RATE_SETTINGS_COMBINERS (Xbox Series consoles)"
description: "Allows taking over the VRS combiner settings.  "
kindex: D3D12XBOX_SHADING_RATE_SETTINGS_COMBINERS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_SHADING_RATE_SETTINGS_COMBINERS (Xbox Series consoles)  

Allows taking over the VRS combiner settings.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_SHADING_RATE_SETTINGS_COMBINERS {  
    D3D12_SHADING_RATE_COMBINER VertexRateCombinerMode : 3;  
    D3D12_SHADING_RATE_COMBINER PrimitiveRateCombinerMode : 3;  
    D3D12_SHADING_RATE_COMBINER HTileRateCombinerMode : 3;  
    D3D12_SHADING_RATE_COMBINER SampleIterCombinerMode : 3;  
    BOOL ExposeVrsPixelsMask : 1;  
    BOOL CMaskRateHintForceZero : 1;  
    UINT StateVRSRateX : 2;  
    UINT StateVRSRateY : 2;  
} D3D12XBOX_SHADING_RATE_SETTINGS_COMBINERS  
```
  
### Members  
  
*VertexRateCombinerMode*  
Type: D3D12_SHADING_RATE_COMBINER  
  
Set the vertex combiner mode
  
*PrimitiveRateCombinerMode*  
Type: D3D12_SHADING_RATE_COMBINER  
  
Set the primitive combiner mode
  
*HTileRateCombinerMode*  
Type: D3D12_SHADING_RATE_COMBINER  
  
Set the screenspace (HTile) combiner mode
  
*SampleIterCombinerMode*  
Type: D3D12_SHADING_RATE_COMBINER  
  
Set the per sample combiner mode (also known as hybrid-MSAA or VRS supersampling)
  
*ExposeVrsPixelsMask*  
Type: BOOL  
  
Whether to let the Pixel Shaders know the extended VRS coverage (recommended 1)
  
*CMaskRateHintForceZero*  
Type: BOOL  
  
Optionally forces VRS-Hint to zero for cases with blending where CMask VRS-Hint 
is not really known anymore because of multiple layers.
  
*StateVRSRateX*  
Type: UINT  
  
Per-draw VRS rate X.
  
*StateVRSRateY*  
Type: UINT  
  
Per-draw VRS rate Y.
  
## Remarks  
  
This structure is used with the [RSSetShadingRateX](../interfaces/ID3D12GraphicsCommandList5/methods/id3d12graphicscommandlist5_rssetshadingratex.md) 
function to set the PA_CL_VRS_CNTL and GE_VRS_RATE registers directly.
  
The settings are reset at command list boundaries or if the user calls 
[RSSetShadingRate](../../d3d12/interfaces/id3d12graphicscommandlist5/methods/id3d12graphicscommandlist5_rssetshadingrate_public.md).

## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

