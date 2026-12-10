---
author: sdgmiller
title: "CopyTiles (Xbox One family)"
description: "Copies tiles from a buffer to a tiled resource, or vice versa."
kindex:
- ID3D12XboxDmaCommandList::CopyTiles
- CopyTiles
ms.author: mattbron
ms.topic: reference
edited: 07/18/2019
quality: good
ms.date: '08/01/2022'
permissioned-type: secret
---

# ID3D12XboxDmaCommandList::CopyTiles (Xbox One family)  

Copies tiles from a buffer to a tiled resource, or vice versa.  

## Syntax  

```cpp
void CopyTiles(  
         ID3D12Resource* pTiledResource,  
         const D3D12_TILED_RESOURCE_COORDINATE* pTileRegionStartCoordinate,  
         const D3D12_TILE_REGION_SIZE* pTileRegionSize,  
         ID3D12Resource* pBuffer,  
         UINT64 BufferStartOffsetInBytes,  
         D3D12_TILE_COPY_FLAGS Flags  
)  
```  

### Parameters  

*pTiledResource* &nbsp;&nbsp;\_In\_  
Type: ID3D12Resource*  

A pointer to a tiled resource.  

*pTileRegionStartCoordinate* &nbsp;&nbsp;\_In\_  
Type: [D3D12_TILED_RESOURCE_COORDINATE*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tiled_resource_coordinate)  

A pointer to a **D3D12_TILED_RESOURCE_COORDINATE** structure that describes the starting coordinates of the tiled resource.  

*pTileRegionSize* &nbsp;&nbsp;\_In\_  
Type: [D3D12_TILE_REGION_SIZE*](https://learn.microsoft.com/windows/desktop/api/d3d12/ns-d3d12-d3d12_tile_region_size)  

A pointer to a **D3D12_TILE_REGION_SIZE** structure that describes the size of the tiled region.  

*pBuffer* &nbsp;&nbsp;\_In\_  
Type: [ID3D12Resource](../../id3d12resource/id3d12resource.md)*  

A pointer to an **ID3D12Resource** that represents a default, dynamic, or staging buffer.  

*BufferStartOffsetInBytes* &nbsp;&nbsp;  
Type: UINT64  

The offset, in bytes, into the buffer at *pBuffer* where the operation will start.  

*Flags* &nbsp;&nbsp;  
Type: [D3D12_TILE_COPY_FLAGS](https://learn.microsoft.com/windows/win32/api/d3d12/ne-d3d12-d3d12_tile_copy_flags)  

A bitwise-OR'd combination of **D3D12_TILE_COPY_FLAGS** enumeration constants that control this operation.

### Return value

Type: void

## Remarks  

**CopyTiles** drops write operations to unmapped areas and handles read operations from unmapped areas, except on Tier_1 tiled resources, where the reading and writing of unmapped areas is invalid.

If a copy operation involves writing to the same memory location multiple times because multiple locations in the destination resource are mapped to the same tile memory, the resulting write operations to multi-mapped tiles are non-deterministic and non-repeatable; that is, accesses to the tile memory happen in whatever order the hardware happens to execute the copy operation.

For more information about tiled resources, see [Tiled resources](https://msdn.microsoft.com/library/windows/desktop/dn786477(v=vs.85).aspx).

For additional information about **CopyTiles**, see [ID3D12GraphicsCommandList::CopyTiles](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-copytiles).

## Requirements  

**Header:** d3d12_x.h

**Library:** d3d12_x.lib
  
**Supported platforms:** Xbox One family  
  
## See also

[ID3D12XboxDmaCommandList](./id3d12xboxdmacommandlist_jpegdecodememoryx.md)  
[ID3D12GraphicsCommandList::CopyTiles](https://learn.microsoft.com/windows/win32/api/d3d12/nf-d3d12-id3d12graphicscommandlist-copytiles)  

