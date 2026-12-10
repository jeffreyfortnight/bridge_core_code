---
author: sdgmiller
title: "D3D12_SHADER_VISIBILITY"
description: "Specifies the shaders that can access the contents of a given root signature slot."
kindex: D3D12_SHADER_VISIBILITY
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_shader_visibility.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SHADER_VISIBILITY


Specifies the shaders that can access the contents of a given root signature slot.



## Syntax

```cpp
typedef enum D3D12_SHADER_VISIBILITY
{
    D3D12_SHADER_VISIBILITY_ALL = 0,
    D3D12_SHADER_VISIBILITY_VERTEX = 1,
    D3D12_SHADER_VISIBILITY_HULL = 2,
    D3D12_SHADER_VISIBILITY_DOMAIN = 3,
    D3D12_SHADER_VISIBILITY_GEOMETRY = 4,
    D3D12_SHADER_VISIBILITY_PIXEL = 5,
    D3D12_SHADER_VISIBILITY_AMPLIFICATION = 6,
    D3D12_SHADER_VISIBILITY_MESH = 7
} D3D12_SHADER_VISIBILITY
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_SHADER_VISIBILITY_ALL | Specifies that all shader stages can access whatever is bound at the root signature slot.  |
| D3D12_SHADER_VISIBILITY_VERTEX | Specifies that the vertex shader stage can access whatever is bound at the root signature slot.  |
| D3D12_SHADER_VISIBILITY_HULL | Specifies that the hull shader stage can access whatever is bound at the root signature slot.  |
| D3D12_SHADER_VISIBILITY_DOMAIN | Specifies that the domain shader stage can access whatever is bound at the root signature slot.  |
| D3D12_SHADER_VISIBILITY_GEOMETRY | Specifies that the geometry shader stage can access whatever is bound at the root signature slot.  |
| D3D12_SHADER_VISIBILITY_PIXEL | Specifies that the pixel shader stage can access whatever is bound at the root signature slot.  |
| D3D12_SHADER_VISIBILITY_AMPLIFICATION | Specifies that the amplification shader stage can access whatever is bound at the root signature slot.  |
| D3D12_SHADER_VISIBILITY_MESH | Specifies that the mesh shader stage can access whatever is bound at the root signature slot.  |

## Remarks

This enum is used by the [D3D12_ROOT_PARAMETER](../structs/d3d12_root_parameter_public.md) structure.

The compute queue always uses <b>D3D12_SHADER_VISIBILITY_ALL</b> because it has only one active stage. The 3D queue can choose values, but if it uses <b>D3D12_SHADER_VISIBILITY_ALL</b>, all shader stages can access whatever is bound at the root signature slot.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
