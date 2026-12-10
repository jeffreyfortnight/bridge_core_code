---
author: sdgmiller
title: "D3D12_FEATURE_DATA_D3D12_OPTIONS7 (Xbox Series consoles)"
description: "Indicates the level of support that the adapter provides for mesh shader and sampler feedback."
kindex: D3D12_FEATURE_DATA_D3D12_OPTIONS7
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_FEATURE_DATA_D3D12_OPTIONS7 (Xbox Series consoles)  

Indicates the level of support that the adapter provides for mesh shader and sampler feedback.      

## Syntax  
  
```cpp
typedef struct D3D12_FEATURE_DATA_D3D12_OPTIONS7 {  
    D3D12_MESH_SHADER_TIER MeshShaderTier;  
    D3D12_SAMPLER_FEEDBACK_TIER SamplerFeedbackTier;  
} D3D12_FEATURE_DATA_D3D12_OPTIONS7  
```
  
### Members  
  
*MeshShaderTier*  
Type: [D3D12_MESH_SHADER_TIER](../../d3d12_x/enums/d3d12_mesh_shader_tier.md)  
  
Indicates the level of support for mesh and amplification shaders.  
  
*SamplerFeedbackTier*  
Type: [D3D12_SAMPLER_FEEDBACK_TIER](../../d3d12_x/enums/d3d12_sampler_feedback_tier.md)  
  
Indicates the level of support for sampler feedback.  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

