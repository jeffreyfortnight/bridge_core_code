---
author: sdgmiller
title: "D3D12_MESH_SHADER_TIER (Xbox Series consoles)"
description: "Indicates the level of mesh shader support."
kindex: D3D12_MESH_SHADER_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12_MESH_SHADER_TIER (Xbox Series consoles)  

Indicates the level of mesh shader support.

## Syntax  
  
```cpp
typedef enum D3D12_MESH_SHADER_TIER    
{  
    D3D12_MESH_SHADER_TIER_NOT_SUPPORTED = 0,  
    D3D12_MESH_SHADER_TIER_1 = 10,  
} D3D12_MESH_SHADER_TIER  
```  
  
## Constants  
  
| Constant | Description |
| --- | --- |
| D3D12_MESH_SHADER_TIER_NOT_SUPPORTED | Mesh shaders are not supported.   |  
| D3D12_MESH_SHADER_TIER_1 | Mesh shaders have tier 1 support. |  
  
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  
[https://microsoft.github.io/DirectX-Specs/d3d/MeshShader.html](https://microsoft.github.io/DirectX-Specs/d3d/MeshShader.html)  

  
  

