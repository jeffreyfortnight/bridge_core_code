---
author: sdgmiller
title: "D3D12_RAYTRACING_GEOMETRY_TYPE (Xbox Series consoles)"
description: "Specifies the type of geometry used for raytracing. Use a value from this enumeration to specify the geometry type in a D3D12_RAYTRACING_GEOMETRY_DESC."
kindex: D3D12_RAYTRACING_GEOMETRY_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_raytracing_geometry_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_GEOMETRY_TYPE (Xbox Series consoles)  


Specifies the type of geometry used for raytracing. Use a value from this enumeration to specify the geometry type in a [D3D12_RAYTRACING_GEOMETRY_DESC](../structs/d3d12_raytracing_geometry_desc_public.md).



## Syntax

```cpp
typedef enum D3D12_RAYTRACING_GEOMETRY_TYPE
{
    D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES = 0,
    D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS = 0
} D3D12_RAYTRACING_GEOMETRY_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES | The geometry consists of triangles.  |
| D3D12_RAYTRACING_GEOMETRY_TYPE_PROCEDURAL_PRIMITIVE_AABBS | The geometry procedurally is defined during raytracing by intersection shaders.  For the purpose of acceleration structure builds, the geometry's bounds are described with axis-aligned bounding boxes using the  [D3D12_RAYTRACING_GEOMETRY_AABBS_DESC](../structs/d3d12_raytracing_geometry_aabbs_desc_public.md) structure. |

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles
