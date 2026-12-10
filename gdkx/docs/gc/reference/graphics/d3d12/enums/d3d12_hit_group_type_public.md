---
author: sdgmiller
title: "D3D12_HIT_GROUP_TYPE (Xbox Series consoles)"
description: "Specifies the type of a raytracing hit group state subobject. Use a value from this enumeration with the D3D12_HIT_GROUP_DESC structure."
kindex: D3D12_HIT_GROUP_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_hit_group_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_HIT_GROUP_TYPE (Xbox Series consoles)  


Specifies the type of a raytracing hit group state subobject. Use a value from this enumeration with the [D3D12_HIT_GROUP_DESC](../structs/d3d12_hit_group_desc_public.md) structure.



## Syntax

```cpp
typedef enum D3D12_HIT_GROUP_TYPE
{
    D3D12_HIT_GROUP_TYPE_TRIANGLES = 0,
    D3D12_HIT_GROUP_TYPE_PROCEDURAL_PRIMITIVE = 1
} D3D12_HIT_GROUP_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_HIT_GROUP_TYPE_TRIANGLES | The hit group uses a list of triangles to calculate ray hits. Hit groups that use triangles can't contain an intersection shader.  |
| D3D12_HIT_GROUP_TYPE_PROCEDURAL_PRIMITIVE | The hit group uses a procedural primitive within a bounding box to calculate ray hits. Hit groups that use procedural primitives must contain an intersection shader. |

## Requirements

**Header:** d3d12_xs.h  
**Library:** d3d12_xs.lib  
**Supported Platforms**: Xbox Series consoles
