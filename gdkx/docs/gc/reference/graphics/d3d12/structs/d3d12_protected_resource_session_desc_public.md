---
author: sdgmiller
title: "D3D12_PROTECTED_RESOURCE_SESSION_DESC"
description: "Describes flags for a protected resource session, per adapter."
kindex: D3D12_PROTECTED_RESOURCE_SESSION_DESC
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 8f2547f96c61b4c1950a8bcfe2bc98739dc6f3b3
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_protected_resource_session_desc.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_PROTECTED_RESOURCE_SESSION_DESC


Describes flags for a protected resource session, per adapter.



## Syntax

```cpp
typedef struct D3D12_PROTECTED_RESOURCE_SESSION_DESC
{
    UINT NodeMask;
    D3D12_PROTECTED_RESOURCE_SESSION_FLAGS Flags;
} D3D12_PROTECTED_RESOURCE_SESSION_DESC
```

### Members
*NodeMask*  
Type: UINT

The node mask. For single GPU operation, set this to zero. If there are multiple GPU nodes, then set a bit to identify the node (the device's physical adapter) to which the protected session applies. Each bit in the mask corresponds to a single node. Only 1 bit may be set.


*Flags*  
Type: D3D12_PROTECTED_RESOURCE_SESSION_FLAGS

Specifies the supported crypto sessions options.


## Remarks

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also