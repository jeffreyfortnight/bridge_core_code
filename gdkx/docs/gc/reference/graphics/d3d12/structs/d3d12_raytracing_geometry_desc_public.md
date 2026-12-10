---
author: sdgmiller
title: "D3D12_RAYTRACING_GEOMETRY_DESC (Xbox Series consoles)"
description: "Describes a set of geometry that is used in the D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS structure to provide input data to a raytracing acceleration structure build operation."
kindex: D3D12_RAYTRACING_GEOMETRY_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_raytracing_geometry_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_GEOMETRY_DESC (Xbox Series consoles)  


Describes a set of geometry that is used in the [D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS](./d3d12_build_raytracing_acceleration_structure_inputs_public.md) structure to provide input data to a raytracing acceleration structure build operation.



## Syntax

```cpp
typedef struct D3D12_RAYTRACING_GEOMETRY_DESC
{
    D3D12_RAYTRACING_GEOMETRY_TYPE Type;
    D3D12_RAYTRACING_GEOMETRY_FLAGS Flags;
    D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC Triangles;
    D3D12_RAYTRACING_GEOMETRY_AABBS_DESC AABBs;
} D3D12_RAYTRACING_GEOMETRY_DESC
```

### Members
*Type*  
Type: D3D12_RAYTRACING_GEOMETRY_TYPE

The type of geometry.


*Flags*  
Type: D3D12_RAYTRACING_GEOMETRY_FLAGS

The geometry flags


*Triangles*  
Type: D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC

A [D3D12_RAYTRACING_GEOMETRY_TRIANGLES_DESC](./d3d12_raytracing_geometry_triangles_desc_public.md) describing triangle geometry, if <i>Type</i> is  [D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES](../enums/d3d12_raytracing_geometry_type_public.md).  Otherwise this parameter is unused.


*AABBs*  
Type: D3D12_RAYTRACING_GEOMETRY_AABBS_DESC

A [D3D12_RAYTRACING_GEOMETRY_AABBS_DESC](./d3d12_raytracing_geometry_aabbs_desc_public.md) describing triangle geometry, if <i>Type</i> is  [D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS](../enums/d3d12_raytracing_geometry_type_public.md).  Otherwise this parameter is unused.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles

