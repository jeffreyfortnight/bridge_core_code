---
author: sdgmiller
title: "D3D12_PLACED_SUBRESOURCE_FOOTPRINT"
description: "Describes the footprint of a placed subresource, including the offset and the D3D12_SUBRESOURCE_FOOTPRINT."
kindex: D3D12_PLACED_SUBRESOURCE_FOOTPRINT
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_placed_subresource_footprint.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_PLACED_SUBRESOURCE_FOOTPRINT


Describes the footprint of a placed subresource, including the offset and the D3D12_SUBRESOURCE_FOOTPRINT.



## Syntax

```cpp
typedef struct D3D12_PLACED_SUBRESOURCE_FOOTPRINT
{
    UINT64 Offset;
    D3D12_SUBRESOURCE_FOOTPRINT Footprint;
} D3D12_PLACED_SUBRESOURCE_FOOTPRINT
```

### Members
*Offset*  
Type: UINT64

The offset of the subresource within the parent resource, in bytes.
The offset between the start of the parent resource and this subresource.


*Footprint*  
Type: D3D12_SUBRESOURCE_FOOTPRINT

The format, width, height, depth, and row-pitch of the subresource,
as a [D3D12_SUBRESOURCE_FOOTPRINT](./d3d12_subresource_footprint_public.md) structure.


## Remarks

This structure is used in the [D3D12_TEXTURE_COPY_LOCATION](./d3d12_texture_copy_location_public.md) structure,
and by [ID3D12Device::GetCopyableFootprints](../interfaces/id3d12device/methods/id3d12device_getcopyablefootprints_public.md).


All the data referenced by the footprint structure must fit within the bounds of the parent resource. If you use [GetCopyableFootprints](../interfaces/id3d12device/methods/id3d12device_getcopyablefootprints_public.md) to fill out the structure, the <i>pTotalBytes</i> output field indicates the required size of the resource.

This structure is also used a number of helper functions (refer to [Helper Structures and Functions for D3D12](https://learn.microsoft.com/windows/desktop/direct3d12/helper-structures-and-functions-for-d3d12)).

When copying textures, use this structure along with [D3D12_TEXTURE_COPY_LOCATION](./d3d12_texture_copy_location_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)

