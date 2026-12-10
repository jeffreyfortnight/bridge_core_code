---
author: sdgmiller
title: "D3D12_TEXTURE_COPY_LOCATION"
description: "Describes a portion of a texture for the purpose of texture copies."
kindex: D3D12_TEXTURE_COPY_LOCATION
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_texture_copy_location.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TEXTURE_COPY_LOCATION


Describes a portion of a texture for the purpose of texture copies.



## Syntax

```cpp
typedef struct D3D12_TEXTURE_COPY_LOCATION
{
    ID3D12Resource  pResource;
    D3D12_TEXTURE_COPY_TYPE Type;
    D3D12_PLACED_SUBRESOURCE_FOOTPRINT PlacedFootprint;
    UINT SubresourceIndex;
} D3D12_TEXTURE_COPY_LOCATION
```

### Members
*pResource*  
Type: ID3D12Resource *

Specifies the resource which will be used for the copy operation.<div> </div>When <b>Type</b> is D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT, <b>pResource</b> must point to a buffer resource.<div> </div>When <b>Type</b> is D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX, <b>pResource</b> must point to a texture resource.


*Type*  
Type: D3D12_TEXTURE_COPY_TYPE

Specifies which type of resource location this is: a subresource of a texture, or a description of a texture layout which can be applied to a buffer.
This [D3D12_TEXTURE_COPY_TYPE](../enums/d3d12_texture_copy_type_public.md) enum indicates which union member to use.


*PlacedFootprint*  
Type: D3D12_PLACED_SUBRESOURCE_FOOTPRINT

Specifies a texture layout, with offset, dimensions, and pitches, for the hardware to understand how to treat a section of a buffer resource as a multi-dimensional texture.
To fill-in the correct data for a [CopyTextureRegion](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytextureregion_public.md) call,
see [D3D12_PLACED_SUBRESOURCE_FOOTPRINT](./d3d12_placed_subresource_footprint_public.md).


*SubresourceIndex*  
Type: UINT

Specifies the index of the subresource of an arrayed, mip-mapped, or planar texture should be used for the copy operation.


## Remarks

Use this structure with [CopyTextureRegion](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytextureregion_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[CD3DX12_TEXTURE_COPY_LOCATION](https://learn.microsoft.com/windows/desktop/direct3d12/cd3dx12-texture-copy-location)



[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)



[D3D12_PLACED_SUBRESOURCE_FOOTPRINT](./d3d12_placed_subresource_footprint_public.md)

