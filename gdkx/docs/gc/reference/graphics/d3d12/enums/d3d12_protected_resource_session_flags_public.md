---
author: sdgmiller
title: "D3D12_PROTECTED_RESOURCE_SESSION_FLAGS"
description: "Defines constants that specify protected resource session flags."
kindex: D3D12_PROTECTED_RESOURCE_SESSION_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_protected_resource_session_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_PROTECTED_RESOURCE_SESSION_FLAGS


Defines constants that specify protected resource session flags. These flags can be bitwise OR'd together to specify multiple flags at once.



## Syntax

```cpp
typedef enum D3D12_PROTECTED_RESOURCE_SESSION_FLAGS
{
    D3D12_PROTECTED_RESOURCE_SESSION_FLAG_NONE = 0
} D3D12_PROTECTED_RESOURCE_SESSION_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_PROTECTED_RESOURCE_SESSION_FLAG_NONE | Specifies no flag.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also