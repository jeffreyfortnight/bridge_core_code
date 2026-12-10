---
author: sdgmiller
title: "D3D12_STATE_OBJECT_TYPE"
description: "Specifies the type of a state object. Use with D3D12_STATE_OBJECT_DESC."
kindex: D3D12_STATE_OBJECT_TYPE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_state_object_type.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_STATE_OBJECT_TYPE


Specifies the type of a state object. Use with [D3D12_STATE_OBJECT_DESC](../structs/d3d12_state_object_desc_public.md).



## Syntax

```cpp
typedef enum D3D12_STATE_OBJECT_TYPE
{
    D3D12_STATE_OBJECT_TYPE_COLLECTION = 0,
    D3D12_STATE_OBJECT_TYPE_RAYTRACING_PIPELINE = 3
} D3D12_STATE_OBJECT_TYPE
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_STATE_OBJECT_TYPE_COLLECTION | Collection state object.  |
| D3D12_STATE_OBJECT_TYPE_RAYTRACING_PIPELINE | Raytracing pipeline state object. |

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family
