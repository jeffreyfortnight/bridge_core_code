---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS10 (Xbox Series consoles)"
description: "Indicates the level of support that the adapter provides for variable rate shading sum combiner, and mesh shader per primitive shading rate."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS10
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS10 (Xbox Series consoles)  

Indicates the level of support that the adapter provides for variable rate shading sum combiner, and mesh shader per primitive shading rate.    

## Syntax  

```cpp
struct D3D12_FEATURE_DATA_D3D12_OPTIONS10 {
  _Out_ BOOL VariableRateShadingSumCombinerSupported;
  _Out_ BOOL MeshShaderPerPrimitiveShadingRateSupported;
}
```

## Members  

`VariableRateShadingSumCombinerSupported`  
Type: _Out_ BOOL  

Indicates whether or not the SUM combiner can be used (this relates to [variable-rate shading](https://learn.microsoft.com/windows/win32/direct3d12/vrs) Tier 2). **true** if it can, otherwise **false**.  

`MeshShaderPerPrimitiveShadingRateSupported`  
Type: _Out_ BOOL  

Indicates whether or not *SV_ShadingRate* can be set from a mesh shader (this relates to [variable-rate shading](https://learn.microsoft.com/windows/win32/direct3d12/vrs) Tier 2). **true** if it can, otherwise **false**.  
## Requirements  

Header: d3d12_xs.h  

## See also  

[d3d12_xs members](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

