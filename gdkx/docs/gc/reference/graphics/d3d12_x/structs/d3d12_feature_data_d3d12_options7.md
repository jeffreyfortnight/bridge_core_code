---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS7 (Xbox One family)"
description: "Indicates the level of support that the adapter provides for mesh shader and sampler feedback."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS7
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS7 (Xbox One family)  

Indicates the level of support that the adapter provides for mesh shader and sampler feedback.  

## Syntax  

```cpp
struct D3D12_FEATURE_DATA_D3D12_OPTIONS7 {
  _Out_ D3D12_MESH_SHADER_TIER MeshShaderTier;
  _Out_ D3D12_SAMPLER_FEEDBACK_TIER SamplerFeedbackTier;
}
```

## Members  

`MeshShaderTier`  
Type: _Out_ D3D12_MESH_SHADER_TIER  

Indicates the level of support for mesh and amplification shaders.  

`SamplerFeedbackTier`  
Type: _Out_ D3D12_SAMPLER_FEEDBACK_TIER  

Indicates the level of support for sampler feedback.  

## Requirements  

Header: d3d12_x.h  

## See also  

[d3d12_x members](../gc\reference\graphics\d3d12_x/d3d12_x_members.md)  

