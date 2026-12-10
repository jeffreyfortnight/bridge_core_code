---
author: sdgmiller
title: "D3D12_VIEW_INSTANCING_FLAGS"
description: "Specifies options for view instancing."
kindex: D3D12_VIEW_INSTANCING_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_view_instancing_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_VIEW_INSTANCING_FLAGS


Specifies options for view instancing.



## Syntax

```cpp
typedef enum D3D12_VIEW_INSTANCING_FLAGS
{
    D3D12_VIEW_INSTANCING_FLAG_NONE = 0,
    D3D12_VIEW_INSTANCING_FLAG_ENABLE_VIEW_INSTANCE_MASKING = 1
} D3D12_VIEW_INSTANCING_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_VIEW_INSTANCING_FLAG_NONE | Indicates a default view instancing configuration.  |
| D3D12_VIEW_INSTANCING_FLAG_ENABLE_VIEW_INSTANCE_MASKING | Enables view instance masking.  |

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)



[D3D12_VIEW_INSTANCING_DESC](../structs/d3d12_view_instancing_desc_public.md)
