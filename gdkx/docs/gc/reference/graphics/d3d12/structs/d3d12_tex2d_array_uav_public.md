---
author: sdgmiller
title: "D3D12_TEX2D_ARRAY_UAV"
description: "Describes an array of unordered-access 2D texture resources. (D3D12_TEX2D_ARRAY_UAV)"
kindex: D3D12_TEX2D_ARRAY_UAV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: 12ea658d1d81468de8b2c521ed1e667942767c51
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tex2d_array_uav.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEX2D_ARRAY_UAV


Describes an array of unordered-access 2D texture resources.



## Syntax

```cpp
typedef struct D3D12_TEX2D_ARRAY_UAV
{
    UINT MipSlice;
    UINT FirstArraySlice;
    UINT ArraySize;
    UINT PlaneSlice;
} D3D12_TEX2D_ARRAY_UAV
```

### Members
*MipSlice*  
Type: UINT

The mipmap slice index.


*FirstArraySlice*  
Type: UINT

The zero-based index of the first array slice to be accessed.


*ArraySize*  
Type: UINT

The number of slices in the array.


*PlaneSlice*  
Type: UINT

The index (plane slice number) of the plane to use in an array of textures.


## Remarks

Use this structure with a [D3D12_UNORDERED_ACCESS_VIEW_DESC](./d3d12_unordered_access_view_desc_public.md) structure to view the resource as an array of 2D textures.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

