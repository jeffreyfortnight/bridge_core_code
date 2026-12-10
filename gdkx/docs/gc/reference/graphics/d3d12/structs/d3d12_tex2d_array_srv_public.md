---
author: sdgmiller
title: "D3D12_TEX2D_ARRAY_SRV"
description: "Describes the subresources from an array of 2D textures to use in a shader-resource view. (D3D12_TEX2D_ARRAY_SRV)"
kindex: D3D12_TEX2D_ARRAY_SRV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '032842b678de09cf15678907e8a1703c52b46bb3'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tex2d_array_srv.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEX2D_ARRAY_SRV


Describes the subresources from an array of 2D textures to use in a shader-resource view.



## Syntax

```cpp
typedef struct D3D12_TEX2D_ARRAY_SRV
{
    UINT MostDetailedMip;
    UINT MipLevels;
    UINT FirstArraySlice;
    UINT ArraySize;
    UINT PlaneSlice;
    FLOAT ResourceMinLODClamp;
} D3D12_TEX2D_ARRAY_SRV
```

### Members
*MostDetailedMip*  
Type: UINT

Index of the most detailed mipmap level to use; this number is between 0 and <b>MipLevels</b> -1 (where <b>MipLevels</b> is from the original Texture2D for which [ID3D12Device::CreateShaderResourceView](../interfaces/id3d12device/methods/id3d12device_createshaderresourceview_public.md) creates a view).


*MipLevels*  
Type: UINT

The maximum number of mipmap levels for the view of the texture. See the remarks in [D3D12_TEX1D_SRV](./d3d12_tex1d_srv_public.md).


Set to -1 to indicate all the mipmap levels from <b>MostDetailedMip</b> on down to least detailed.


*FirstArraySlice*  
Type: UINT

The index of the first texture to use in an array of textures.


*ArraySize*  
Type: UINT

Number of textures in the array.


*PlaneSlice*  
Type: UINT

The index (plane slice number) of the plane to use in an array of textures.


*ResourceMinLODClamp*  
Type: FLOAT

Specifies the minimum mipmap level that you can access. Specifying 0.0f means that you can access all of the mipmap levels. Specifying 3.0f means that you can access mipmap levels from 3.0f to *MipCount - 1*.

We recommend that you don't set *MostDetailedMip* and *ResourceMinLODClamp* at the same time. Instead, set one of those two members to 0 (to get default behavior). That's because *MipLevels* is interpreted differently in conjunction with different fields:
* For *MostDetailedMip*, mips are in the range \[*MostDetailedMip*, *MostDetailedMip* + *MipLevels* - 1].
* For *ResourceMinLODClamp*, mips are in the range \[*ResourceMinLODClamp*, *MipLevels* - 1].


## Remarks

This structure is one member of a shader-resource-view description, [D3D12_SHADER_RESOURCE_VIEW_DESC](./d3d12_shader_resource_view_desc_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

