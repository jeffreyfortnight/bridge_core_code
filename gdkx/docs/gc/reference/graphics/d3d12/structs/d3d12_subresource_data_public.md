---
author: sdgmiller
title: "D3D12_SUBRESOURCE_DATA"
description: "Describes subresource data. (D3D12_SUBRESOURCE_DATA)"
kindex: D3D12_SUBRESOURCE_DATA
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_subresource_data.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_SUBRESOURCE_DATA


Describes subresource data.



## Syntax

```cpp
typedef struct D3D12_SUBRESOURCE_DATA
{
    const void  pData;
    LONG_PTR RowPitch;
    LONG_PTR SlicePitch;
} D3D12_SUBRESOURCE_DATA
```

### Members
*pData*  
Type: const void *

A pointer to a memory block that contains the subresource data.


*RowPitch*  
Type: LONG_PTR

The row pitch, or width, or physical size, in bytes, of the subresource data.


*SlicePitch*  
Type: LONG_PTR

The depth pitch, or width, or physical size, in bytes, of the subresource data.


## Remarks

This structure is used by a number of the helper functions, refer to [Helper Structures and Functions for D3D12](https://learn.microsoft.com/windows/desktop/direct3d12/helper-structures-and-functions-for-d3d12).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)