---
author: sdgmiller
title: "D3D12_SUBRESOURCE_INFO"
description: "Describes subresource data. (D3D12_SUBRESOURCE_INFO)"
kindex: D3D12_SUBRESOURCE_INFO
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_subresource_info.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SUBRESOURCE_INFO


Describes subresource data.



## Syntax

```cpp
typedef struct D3D12_SUBRESOURCE_INFO
{
    UINT64 Offset;
    UINT RowPitch;
    UINT DepthPitch;
} D3D12_SUBRESOURCE_INFO
```

### Members
*Offset*  
Type: UINT64

Offset, in bytes, between the start of the parent resource and this subresource.


*RowPitch*  
Type: UINT

The row pitch, or width, or physical size, in bytes, of the subresource data.


*DepthPitch*  
Type: UINT

The depth pitch, or width, or physical size, in bytes, of the subresource data.


## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)