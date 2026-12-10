---
author: sdgmiller
title: "D3D12_TILED_RESOURCES_TIER"
description: "Identifies the tier level at which tiled resources are supported."
kindex: D3D12_TILED_RESOURCES_TIER
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: d3f9c3c32d73331b5f1479977942140bf8f5dafc
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ne-d3d12-d3d12_tiled_resources_tier.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_TILED_RESOURCES_TIER


Identifies the tier level at which tiled resources are supported.



## Syntax

```cpp
typedef enum D3D12_TILED_RESOURCES_TIER
{
    D3D12_TILED_RESOURCES_TIER_NOT_SUPPORTED = 0,
    D3D12_TILED_RESOURCES_TIER_1 = 1,
    D3D12_TILED_RESOURCES_TIER_2 = 2,
    D3D12_TILED_RESOURCES_TIER_3 = 3,
    D3D12_TILED_RESOURCES_TIER_4 = 4
} D3D12_TILED_RESOURCES_TIER
```

## Constants

| Constant | Description |
| --- | --- |
| D3D12_TILED_RESOURCES_TIER_NOT_SUPPORTED | Indicates that textures cannot be created with the [D3D12_TEXTURE_LAYOUT_64KB_UNDEFINED_SWIZZLE](../../d3d12_x/enums/d3d12_texture_layout.md) layout.    [ID3D12Device::CreateReservedResource](../interfaces/id3d12device/methods/id3d12device_createreservedresource_public.md) cannot be used, not even for buffers.  |
| D3D12_TILED_RESOURCES_TIER_1 | Indicates that 2D textures can be created with the D3D12_TEXTURE_LAYOUT_64KB_UNDEFINED_SWIZZLE layout. Limitations exist for certain resource formats and properties. For more details, see [D3D12_TEXTURE_LAYOUT_64KB_UNDEFINED_SWIZZLE](../../d3d12_x/enums/d3d12_texture_layout.md).    [ID3D12Device::CreateReservedResource](../interfaces/id3d12device/methods/id3d12device_createreservedresource_public.md) can be used.   GPU reads or writes to NULL mappings are undefined. Applications are encouraged to workaround this limitation by repeatedly mapping the same page to everywhere a NULL mapping would've been used.   When the size of a texture mipmap level is an integer multiple of the standard tile shape for its format, it is guaranteed to be nonpacked.  |
| D3D12_TILED_RESOURCES_TIER_2 | Indicates that a superset of Tier_1 functionality is supported, including this additional support:   <ul> <li>When the size of a texture mipmap level is at least one standard tile shape for its format, the mipmap level is guaranteed to be nonpacked. For more info, see [D3D12_PACKED_MIP_INFO](../structs/d3d12_packed_mip_info_public.md). </li> <li>Shader instructions are available for clamping level-of-detail (LOD) and for obtaining status about the shader operation. For info about one of these shader instructions, see Sample(S,float,int,float,uint). [Sample(S,float,int,float,uint)](https://learn.microsoft.com/windows/desktop/direct3dhlsl/sample-s-float--int-uint-). </li> <li>Reading from <b>NULL</b>-mapped tiles treat that sampled value as zero. Writes to <b>NULL</b>-mapped tiles are discarded. </li> </ul> Adapters that support feature level 12_0 all support TIER_2 or greater.  |
| D3D12_TILED_RESOURCES_TIER_3 | Indicates that a superset of Tier 2 is supported, with the addition that 3D textures ([Volume Tiled Resources](https://learn.microsoft.com/windows/desktop/direct3d12/volume-tiled-resources)) are supported.  |
| D3D12_TILED_RESOURCES_TIER_4 |  |

## Remarks

This enum is used by the [D3D12_FEATURE_DATA_D3D12_OPTIONS](../structs/d3d12_feature_data_d3d12_options_public.md) structure.


There are three discrete pieces of functionality bundled together for tiled resource functionality:


<ul>
<li>A tile-based texture layout option where nearby texel addresses contain nearby data coordinates.
A tile of texels contains nearly the same amount of texels in each cardinal dimension of the resource.
This layout is represented in D3D12 by [D3D12_TEXTURE_LAYOUT_64KB_UNDEFINED_SWIZZLE](../../d3d12_x/enums/d3d12_texture_layout.md).
</li>
<li>Reserve a region of virtual address space for a resource, where each page is initially NULL-mapped.
In D3D12, this is operation is encapsulated within [ID3D12Device::CreateReservedResource](../interfaces/id3d12device/methods/id3d12device_createreservedresource_public.md),
which only works with textures that have the D3D12_TEXTURE_LAYOUT_64KB_UNDEFINED_SWIZZLE layout.
</li>
<li>The ability to change page mappings and manipulate texture data on tile granularities.
In D3D12, these operations are
[ID3D12CommandQueue::UpdateTileMappings](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_updatetilemappings_public.md),
[ID3D12CommandQueue::CopyTileMappings](../interfaces/id3d12commandqueue/methods/id3d12commandqueue_copytilemappings_public.md), and
[ID3D12GraphicsCommandList::CopyTiles](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_copytiles_public.md).
</li>
</ul>
Three significant changes over D3D11 are:


<ul>
<li>Tile pools are replaced by heaps.
Heaps provide a superset of capabilities than D3D11 tile pools do.
</li>
<li>Reserved resources may be mapped to pages from multiple heaps at the same time.
The D3D11 restriction that all non-NULL mapped pages must come from the same heap does not exist.
</li>
<li>Applications should be aware of GPU virtual address capabilities, which enable litmus tests for particular usage scenarios.
See [D3D12_FEATURE_GPU_VIRTUAL_ADDRESS_SUPPORT](./d3d12_feature_public.md).
</li>
</ul>

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Enumerations](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-enumerations)

