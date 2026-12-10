---
author: sdgmiller
title: "D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAGS"
description: "Defines constants that specify protected resource session support."
kindex: D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAGS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_protected_resource_session_support_flags.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAGS


Defines constants that specify protected resource session support.



## Syntax

```cpp
typedef enum D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAGS
{
    D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAG_NONE (0x0) = 0,
    D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAG_SUPPORTED (0x1) = 0
} D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAGS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAG_NONE (0x0) | Indicates that protected resource sessions are not supported.  |
| D3D12_PROTECTED_RESOURCE_SESSION_SUPPORT_FLAG_SUPPORTED (0x1) | Indicates that protected resource sessions are supported.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also