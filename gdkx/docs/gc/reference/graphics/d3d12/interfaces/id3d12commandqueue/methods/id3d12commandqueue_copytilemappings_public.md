---
author: sdgmiller
title: "CopyTileMappings"
description: "Copies mappings from a source reserved resource to a destination reserved resource."
kindex: ID3D12CommandQueue::CopyTileMappings
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/nf-d3d12-id3d12commandqueue-copytilemappings.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# ID3D12CommandQueue::CopyTileMappings


Copies mappings from a source reserved resource to a destination reserved resource.


## Syntax

```cpp
void CopyTileMappings(
    ID3D12Resource  pDstResource,
    const D3D12_TILED_RESOURCE_COORDINATE  pDstRegionStartCoordinate,
    ID3D12Resource  pSrcResource,
    const D3D12_TILED_RESOURCE_COORDINATE  pSrcRegionStartCoordinate,
    const D3D12_TILE_REGION_SIZE  pRegionSize,
    D3D12_TILE_MAPPING_FLAGS Flags
)
```

### Parameters
*pDstResource [in]*  
Type: ID3D12Resource *

A pointer to the destination reserved resource.


*pDstRegionStartCoordinate [in]*  
Type: const D3D12_TILED_RESOURCE_COORDINATE *

A pointer to a
[D3D12_TILED_RESOURCE_COORDINATE](../../../structs/d3d12_tiled_resource_coordinate_public.md) structure that describes the starting coordinates of the destination reserved resource.


*pSrcResource [in]*  
Type: ID3D12Resource *

A pointer to the source reserved resource.


*pSrcRegionStartCoordinate [in]*  
Type: const D3D12_TILED_RESOURCE_COORDINATE *

A pointer to a [D3D12_TILED_RESOURCE_COORDINATE](../../../structs/d3d12_tiled_resource_coordinate_public.md) structure that describes the starting coordinates of the source reserved resource.


*pRegionSize [in]*  
Type: const D3D12_TILE_REGION_SIZE *

A pointer to a [D3D12_TILE_REGION_SIZE](../../../structs/d3d12_tile_region_size_public.md) structure that describes the size of the reserved region.


*Flags*  
Type: D3D12_TILE_MAPPING_FLAGS

One member of [D3D12_TILE_MAPPING_FLAGS](../../../enums/d3d12_tile_mapping_flags_public.md).


### Return value
Type: void

None.

## Remarks

Use <b>CopyTileMappings</b> to copy the tile mappings from one reserved resource to another, either to duplicate a resource mapping, or to initialize a new mapping before modifying it using [UpdateTileMappings](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md).

<b>CopyTileMappings</b> helps with tasks such as shifting mappings around within and across reserved resources, for example, scrolling tiles.
The source and destination regions can overlap; the result of the copy in this situation is as if the source was saved to a temporary location
and from there written to the destination.


The destination and the source regions must each entirely fit in their resource or behavior is undefined and the debug layer will emit an error.

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[ID3D12CommandQueue](../gc\reference\graphics\d3d12_xs\interfaces\ID3D12CommandQueue/id3d12commandqueue_xs.md)



[UpdateTileMappings](../gc\reference\graphics\d3d12_x\interfaces\id3d12commandqueue/id3d12commandqueue.md)



[Volume Tiled Resources](https://learn.microsoft.com/windows/desktop/direct3d12/volume-tiled-resources)


