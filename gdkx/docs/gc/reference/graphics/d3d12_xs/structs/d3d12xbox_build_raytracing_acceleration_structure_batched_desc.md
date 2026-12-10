---
author: sdgmiller
title: "D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC (Xbox Series consoles)"
description: "A descriptor for batched BVH builds. Wraps a single set of parameters to the regular build call.  "
kindex: D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.date: '08/01/2022'
permissioned-type: secret
---

# D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC (Xbox Series consoles)  

A descriptor for batched BVH builds. Wraps a single set of parameters to the regular build call.

## Syntax  
  
```cpp
typedef struct D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC {  
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC Desc;  
    UINT NumPostbuildInfoDescs;  
    const D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC* pPostbuildInfoDescs;  
} D3D12XBOX_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_BATCHED_DESC  
```
  
### Members  
  
*Desc*  
Type: D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC  
  
  
*NumPostbuildInfoDescs*  
Type: UINT  
  
*pPostbuildInfoDescs*  
Type: const D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC*  
  
  
## Remarks  
  
What otherwise would be supplied as arguments to BuildAccelerationStructure is wrapped in the batched structure.
  
## Requirements  
  
**Header:** d3d12_xs.h  
**Supported Platforms**: Xbox Series consoles  
  
## See also  
[d3d12_xs](../gc\reference\graphics\d3d12_xs/d3d12_xs_members.md)  

  
  

