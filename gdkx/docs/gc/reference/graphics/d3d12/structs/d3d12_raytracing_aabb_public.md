---
author: sdgmiller
title: "D3D12_RAYTRACING_AABB (Xbox Series consoles)"
description: "Represents an axis-aligned bounding box (AABB) used as raytracing geometry."
kindex: D3D12_RAYTRACING_AABB
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 853cad16578c3a1fcfd7118e9bc2afe836df1a36
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_raytracing_aabb.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_RAYTRACING_AABB (Xbox Series consoles)  


Represents an axis-aligned bounding box (AABB) used as raytracing geometry.



## Syntax

```cpp
typedef struct D3D12_RAYTRACING_AABB
{
    FLOAT MinX;
    FLOAT MinY;
    FLOAT MinZ;
    FLOAT MaxX;
    FLOAT MaxY;
    FLOAT MaxZ;
} D3D12_RAYTRACING_AABB
```

### Members
*MinX*  
Type: FLOAT

The minimum X coordinate of the box.


*MinY*  
Type: FLOAT

The minimum Y coordinate of the box.


*MinZ*  
Type: FLOAT

The minimum Z coordinate of the box.


*MaxX*  
Type: FLOAT

The maximum X coordinate of the box.


*MaxY*  
Type: FLOAT

The maximum Y coordinate of the box.


*MaxZ*  
Type: FLOAT

The maximum Z coordinate of the box.


## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles