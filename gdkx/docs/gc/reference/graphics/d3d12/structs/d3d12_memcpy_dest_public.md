---
author: sdgmiller
title: "D3D12_MEMCPY_DEST"
description: "Describes the destination of a memory copy operation."
kindex: D3D12_MEMCPY_DEST
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_memcpy_dest.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_MEMCPY_DEST


Describes the destination of a memory copy operation.



## Syntax

```cpp
typedef struct D3D12_MEMCPY_DEST
{
    void  pData;
    SIZE_T RowPitch;
    SIZE_T SlicePitch;
} D3D12_MEMCPY_DEST
```

### Members
*pData*  
Type: void *

A pointer to a memory block that receives the copied data.


*RowPitch*  
Type: SIZE_T

The row pitch, or width, or physical size, in bytes, of the subresource data.


*SlicePitch*  
Type: SIZE_T

The slice pitch, or width, or physical size, in bytes, of the subresource data.


## Remarks

This structure is used by a number of helper methods, refer to [Helper Structures and Functions for D3D12](https://learn.microsoft.com/windows/desktop/direct3d12/helper-structures-and-functions-for-d3d12).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)