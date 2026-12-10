---
author: sdgmiller
title: "D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE (Xbox Series consoles)"
description: "Specifies the type of a raytracing acceleration structure."
kindex: D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_raytracing_acceleration_structure_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE (Xbox Series consoles)  


Specifies the type of a raytracing acceleration structure.



## Syntax

```cpp
typedef enum D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE
{
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL = 0,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL = 1
} D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL | Top-level acceleration structure.  |
| D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL | Bottom-level acceleration structure.  |

## Remarks

Bottom-level acceleration structures each consist of a set of geometries that are building blocks for a scene. A top-level acceleration structure represents a set of instances of bottom-level acceleration structures.

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles