---
author: sdgmiller
title: "D3D12XBOX_TESSELLATION_PARAMETERS_DESC (Xbox One family)"
description: "Describes tessellation parameters."
kindex: D3D12XBOX_TESSELLATION_PARAMETERS_DESC
ms.author: mattbron
ms.topic: reference
edited: 07/03/2019
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_TESSELLATION_PARAMETERS_DESC (Xbox One family)  

Describes tessellation parameters.  

## Syntax  
  
```cpp
typedef struct D3D12XBOX_TESSELLATION_PARAMETERS_DESC {  
    UINT PatchesPerThreadgroup;  
    FLOAT TessellationFactorThreshold;  
    UINT DsWaveThreshold;  
} D3D12XBOX_TESSELLATION_PARAMETERS_DESC  
```
  
### Members  
  
*PatchesPerThreadgroup*  
Type: UINT  
  
The number of patches per thread group.  
  
*TessellationFactorThreshold*  
Type: FLOAT  
  
The tessellation factor at which tessellation switches to off-chip mode.  
  
*DsWaveThreshold*  
Type: UINT  
  
The number of DS waves that can be sent to the same SIMD before spilling to other SIMDs to use the off-chip LDS data.  
  
## Remarks  
  
Use the inline helper function [D3D12XboxInitializeDefaultTessellationParameters](../functions/d3d12xboxinitializedefaulttessellationparameters.md) to initialize a **D3D12XBOX_TESSELLATION_PARAMETERS_DESC** structure with defaults.  
  
## Requirements  
  
**Header:** d3d12_x.h
  
**Supported platforms:** Xbox One family  
  
## See also  
[d3d12_x](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)

