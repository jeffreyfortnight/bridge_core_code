---
author: sdgmiller
title: "D3D12_TILE_MAPPING_FLAGS"
description: "Specifies how to perform a tile-mapping operation."
kindex: D3D12_TILE_MAPPING_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_tile_mapping_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TILE_MAPPING_FLAGS


Specifies how to perform a tile-mapping operation.



## Syntax

```cpp
typedef enum D3D12_TILE_MAPPING_FLAGS
{
    D3D12_TILE_MAPPING_FLAG_NONE = 0,
    D3D12_TILE_MAPPING_FLAG_NO_HAZARD = 1
} D3D12_TILE_MAPPING_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_TILE_MAPPING_FLAG_NONE | No tile-mapping flags are specified.  |
| D3D12_TILE_MAPPING_FLAG_NO_HAZARD | Unsupported, do not use.  |

## Remarks

This enum is used by the following methods:

<ul>
<li>
[CopyTileMappings](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_copytilemappings_public.md)
</li>
<li>
[UpdateTileMappings](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_updatetilemappings_public.md)
</li>
</ul>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)
