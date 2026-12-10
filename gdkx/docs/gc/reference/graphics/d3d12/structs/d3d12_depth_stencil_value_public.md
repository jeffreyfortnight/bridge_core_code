---
author: sdgmiller
title: "D3D12_DEPTH_STENCIL_VALUE"
description: "Specifies a depth and stencil value."
kindex: D3D12_DEPTH_STENCIL_VALUE
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_depth_stencil_value.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_DEPTH_STENCIL_VALUE


Specifies a depth and stencil value.



## Syntax

```cpp
typedef struct D3D12_DEPTH_STENCIL_VALUE
{
    FLOAT Depth;
    UINT8 Stencil;
} D3D12_DEPTH_STENCIL_VALUE
```

### Members
*Depth*  
Type: FLOAT

Specifies the depth value.


*Stencil*  
Type: UINT8

Specifies the stencil value.


## Remarks

This structure is used in the [D3D12_CLEAR_VALUE](./d3d12_clear_value_public.md) structure.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

