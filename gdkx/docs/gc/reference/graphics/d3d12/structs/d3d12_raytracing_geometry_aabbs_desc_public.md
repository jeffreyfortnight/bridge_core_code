---
author: sdgmiller
title: "D3D12_RAYTRACING_GEOMETRY_AABBS_DESC (Xbox Series consoles)"
description: "Describes a set of Axis-aligned bounding boxes that are used in the D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS structure to provide input data to a raytracing acceleration structure build operation."
kindex: D3D12_RAYTRACING_GEOMETRY_AABBS_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_raytracing_geometry_aabbs_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_GEOMETRY_AABBS_DESC (Xbox Series consoles)  


Describes a set of Axis-aligned bounding boxes that are used in the [D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS](./d3d12_build_raytracing_acceleration_structure_inputs_public.md) structure to provide input data to a raytracing acceleration structure build operation.



## Syntax

```cpp
typedef struct D3D12_RAYTRACING_GEOMETRY_AABBS_DESC
{
    UINT64 AABBCount;
    D3D12_GPU_VIRTUAL_ADDRESS_AND_STRIDE AABBs;
} D3D12_RAYTRACING_GEOMETRY_AABBS_DESC
```

### Members
*AABBCount*  
Type: UINT64

The number of AABBs pointed to in the contiguous array at <i>AABBs</i>.


*AABBs*  
Type: D3D12_GPU_VIRTUAL_ADDRESS_AND_STRIDE

the GPU memory location where an array of AABB descriptions is to be found, including the data stride between AABBs.  The address and stride must each be aligned to 8 bytes, defined as The address must be aligned to 16 bytes, defined as [ D3D12_RAYTRACING_AABB_BYTE_ALIGNMENT](https://learn.microsoft.com/windows/desktop/direct3d12/constants).  The stride can be 0.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

