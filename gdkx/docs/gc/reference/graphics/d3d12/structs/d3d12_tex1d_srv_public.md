---
author: sdgmiller
title: "D3D12_TEX1D_SRV"
description: "Specifies the subresource from a 1D texture to use in a shader-resource view. (D3D12_TEX1D_SRV)"
kindex: D3D12_TEX1D_SRV
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '032842b678de09cf15678907e8a1703c52b46bb3'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_tex1d_srv.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEX1D_SRV


Specifies the subresource from a 1D texture to use in a shader-resource view.



## Syntax

```cpp
typedef struct D3D12_TEX1D_SRV
{
    UINT MostDetailedMip;
    UINT MipLevels;
    FLOAT ResourceMinLODClamp;
} D3D12_TEX1D_SRV
```

### Members
*MostDetailedMip*  
Type: UINT

Index of the most detailed mipmap level to use; this number is between 0 and <b>MipLevels</b> (from the original Texture1D for which [ID3D12Device::CreateShaderResourceView](../interfaces/id3d12device/methods/id3d12device_createshaderresourceview_public.md) creates a view) -1.


*MipLevels*  
Type: UINT

The maximum number of mipmap levels for the view  of the texture. See the remarks.

Set to -1 to indicate all the mipmap levels from <b>MostDetailedMip</b> on down to least detailed.


*ResourceMinLODClamp*  
Type: FLOAT

Specifies the minimum mipmap level that you can access. Specifying 0.0f means that you can access all of the mipmap levels. Specifying 3.0f means that you can access mipmap levels from 3.0f to *MipCount - 1*.

We recommend that you don't set *MostDetailedMip* and *ResourceMinLODClamp* at the same time. Instead, set one of those two members to 0 (to get default behavior). That's because *MipLevels* is interpreted differently in conjunction with different fields:
* For *MostDetailedMip*, mips are in the range \[*MostDetailedMip*, *MostDetailedMip* + *MipLevels* - 1].
* For *ResourceMinLODClamp*, mips are in the range \[*ResourceMinLODClamp*, *MipLevels* - 1].


## Remarks

This structure is one member of a shader-resource-view description, [D3D12_SHADER_RESOURCE_VIEW_DESC](./d3d12_shader_resource_view_desc_public.md).

As an example, assuming <b>MostDetailedMip</b> = 6 and <b>MipLevels</b> = 2, the view will have access to 2 mipmap levels, 6 and 7, of the original texture for which [ID3D12Device::CreateShaderResourceView](../interfaces/id3d12device/methods/id3d12device_createshaderresourceview_public.md) creates the view. In this situation, <b>MostDetailedMip</b> is greater than the <b>MipLevels</b> in the view. However, <b>MostDetailedMip</b> is not greater than the <b>MipLevels</b> in the original resource.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

