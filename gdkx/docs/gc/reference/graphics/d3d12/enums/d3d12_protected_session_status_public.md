---
author: sdgmiller
title: "D3D12_PROTECTED_SESSION_STATUS"
description: "Defines constants that specify protected session status."
kindex: D3D12_PROTECTED_SESSION_STATUS
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_protected_session_status.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_PROTECTED_SESSION_STATUS


Defines constants that specify protected session status.



## Syntax

```cpp
typedef enum D3D12_PROTECTED_SESSION_STATUS
{
    D3D12_PROTECTED_SESSION_STATUS_OK = 0,
    D3D12_PROTECTED_SESSION_STATUS_INVALID = 1
} D3D12_PROTECTED_SESSION_STATUS
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_PROTECTED_SESSION_STATUS_OK | Indicates that the protected session is in a valid state.  |
| D3D12_PROTECTED_SESSION_STATUS_INVALID | Indicates that the protected session is not in a valid state.  |

## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also