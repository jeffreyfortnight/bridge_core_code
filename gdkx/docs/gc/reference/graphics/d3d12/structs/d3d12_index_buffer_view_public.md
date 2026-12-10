---
author: sdgmiller
title: "D3D12_INDEX_BUFFER_VIEW"
description: "Describes the index buffer to view."
kindex: D3D12_INDEX_BUFFER_VIEW
ms.author: xgdev
ms.topic: reference
edited: 00/00/0000
ms.ghast.git.hash: '0797841e74f7d55cba99a08948b601604799ef07'
ms.ghast.git.reporelativepath: sdk-api-src/content/d3d12/ns-d3d12-d3d12_index_buffer_view.md
ms.ghast.git.repourl: https://github.com/MicrosoftDocs/sdk-api.git
ms.ghast.translator.version: 1
permissioned-type: secret
---

# D3D12_INDEX_BUFFER_VIEW


Describes the index buffer to view.



## Syntax

```cpp
typedef struct D3D12_INDEX_BUFFER_VIEW
{
    D3D12_GPU_VIRTUAL_ADDRESS BufferLocation;
    UINT SizeInBytes;
    DXGI_FORMAT Format;
} D3D12_INDEX_BUFFER_VIEW
```

### Members
*BufferLocation*  
Type: D3D12_GPU_VIRTUAL_ADDRESS

The GPU virtual address of the index buffer.
D3D12_GPU_VIRTUAL_ADDRESS is a typedef'd synonym of UINT64.


*SizeInBytes*  
Type: UINT

The size in bytes of the index buffer.


*Format*  
Type: DXGI_FORMAT

A [DXGI_FORMAT](https://learn.microsoft.com/windows/desktop/api/dxgiformat/ne-dxgiformat-dxgi_format)-typed value for the index-buffer format.


## Remarks

This structure is passed into [ID3D12GraphicsCommandList::IASetIndexBuffer](../interfaces/id3d12graphicscommandlist/methods/id3d12graphicscommandlist_iasetindexbuffer_public.md).

## Requirements

**Header:** d3d12_xs.h or d3d12_x.h  
**Library:** d3d12_xs.lib or d3d12_x.lib  
**Supported Platforms**: Xbox Series consoles and Xbox One family

## See Also

[Core Structures](https://learn.microsoft.com/windows/desktop/direct3d12/direct3d-12-structures)
